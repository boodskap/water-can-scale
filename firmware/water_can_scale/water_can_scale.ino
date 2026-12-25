// Water can scale: Seeed XIAO nRF52840 + Wio-SX1262 + HX711 + four 50 kg load cells.
// Weighs the can, and works out what is left, for how many days, and when to order the next one.
// Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
#include "sensor_node.h"
#include "container_math.h"
#include "load_cells.h"

constexpr uint8_t PIN_BUTTON = D0;       // to GND while pressed

constexpr uint32_t HOLD_SET_UP_MS = 5000;   // set the zero, or calibrate
constexpr uint32_t HOLD_FORGET_MS = 15000;  // forget both, and set the zero
constexpr uint32_t SECOND_LOOK_MS = 120000;  // when the weight has changed a lot

// ---------- What is kept when the power goes ----------

struct Kept {
  uint32_t version;
  container::Scale scale;
  container::Usage usage;
};
struct SavedKept {
  Kept kept;
  uint32_t check;
};
constexpr uint32_t KEPT_VERSION = 1;
constexpr const char* KEPT_FILE = "/scale";

Kept kept;
enum class SetUp : uint8_t { kNo, kZeroOrSpan, kForget };
SetUp setUpWanted = SetUp::kNo;
bool reportWanted = false;
uint32_t lastTicks = 0;
uint32_t lastRoundMs = 0;

uint32_t checkOf(const Kept& k) {
  const uint8_t key[16] = {};  // only finds damage, so it needs no secret
  return static_cast<uint32_t>(sensorlink::siphash24(key, reinterpret_cast<const uint8_t*>(&k), sizeof(k)));
}

void saveKept() {
  static SavedKept saved;
  memcpy(static_cast<void*>(&saved.kept), &kept, sizeof(kept));
  saved.check = checkOf(kept);
  if (!writeFile(KEPT_FILE, &saved, sizeof(saved))) LOG("Could not write to the flash\n");
}

void forgetKept() {
  memset(static_cast<void*>(&kept), 0, sizeof(kept));
  kept = Kept();
  kept.version = KEPT_VERSION;
  kept.usage.gramsPerDay = FIRST_GRAMS_PER_DAY;
}

void loadKept() {
  static SavedKept saved;
  forgetKept();
  if (!readFile(KEPT_FILE, &saved, sizeof(saved)) || saved.kept.version != KEPT_VERSION || saved.check != checkOf(saved.kept)) return;
  memcpy(static_cast<void*>(&kept), &saved.kept, sizeof(kept));
  kept.usage.forgetDay();
}

void blink(uint8_t led, int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(led, LOW);
    delay(250);
    digitalWrite(led, HIGH);
    delay(250);
  }
}

// ---------- Setting up with the button ----------

void setUpScale(bool weighed, int32_t counts) {
  if (setUpWanted == SetUp::kForget) forgetKept();
  setUpWanted = SetUp::kNo;
  bool good = weighed;
  if (weighed && !kept.scale.isLoaded(counts, LEAST_CALIBRATION_G)) {
    kept.scale.zero = counts;
    kept.scale.hasZero = true;
    LOG("Zero set at %ld\n", static_cast<long>(counts));
    blink(LED_GREEN, 2);
  } else if (weighed) {
    const bool first = !kept.scale.hasSpan;
    good = kept.scale.calibrate(counts, setting(sensorlink::kFullContainerG), LEAST_CALIBRATION_G);
    if (good && first) kept.usage.hasLast = false;  // what was seen before was in rough grams
    if (good) blink(LED_GREEN, 4);
  }
  if (good) saveKept();
  else blink(LED_RED, 5);
}

bool reportNow() {
  if (reportWanted) return true;
  if (kept.usage.maybe && millis() - lastRoundMs > SECOND_LOOK_MS) return reportWanted = true;
  if (digitalRead(PIN_BUTTON) == HIGH) return false;
  // Blue while it is held, green once it is long enough for setting up, red for forgetting all.
  const uint32_t start = millis();
  digitalWrite(LED_BLUE, LOW);
  while (digitalRead(PIN_BUTTON) == LOW && millis() - start < 30000) {
    const uint32_t held = millis() - start;
    if (held > HOLD_SET_UP_MS) {
      digitalWrite(LED_BLUE, HIGH);
      digitalWrite(LED_GREEN, held > HOLD_FORGET_MS ? HIGH : LOW);
      digitalWrite(LED_RED, held > HOLD_FORGET_MS ? LOW : HIGH);
    }
    delay(20);
  }
  const uint32_t held = millis() - start;
  digitalWrite(LED_BLUE, HIGH);
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_RED, HIGH);
  // Half a minute is a stuck button, not a wish.
  if (held < 30000 && held > HOLD_SET_UP_MS) setUpWanted = held > HOLD_FORGET_MS ? SetUp::kForget : SetUp::kZeroOrSpan;
  return reportWanted = held < 30000;
}

void beforeRestart() {
  if (kept.version == KEPT_VERSION) saveKept();
}

// ---------- One round ----------

void prepareSensor() {
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  prepareLoadCells();
}

void measure(sensorlink::Report& report, float) {
  if (kept.version != KEPT_VERSION) loadKept();  // the files are ready by now
  // Counted in ticks, because millis() does not wrap round evenly on this board.
  const uint32_t ticks = xTaskGetTickCount();
  const uint32_t seconds = (ticks - lastTicks) / configTICK_RATE_HZ;
  reportWanted = false;

  int32_t counts = 0;
  const bool weighed = weigh(counts);
  if (setUpWanted != SetUp::kNo) setUpScale(weighed, counts);
  lastRoundMs = millis();
  if (!weighed || !kept.scale.hasZero) return;
  lastTicks += seconds * configTICK_RATE_HZ;  // a round without a weight counts with the next one

  const float grams = kept.scale.grams(counts);
  if (!kept.scale.hasSpan) {
    // Only roughly right until it is calibrated, so nothing is worked out from it.
    report.values.add(sensorlink::kWeight, lroundf(grams));
    return;
  }
  container::Limits limits;
  limits.emptyGrams = setting(sensorlink::kEmptyContainerG);
  limits.fullGrams = setting(sensorlink::kFullContainerG);
  limits.refillGrams = setting(sensorlink::kRefillG);
  limits.bigStep = BIG_STEP_G;
  limits.refillMargin = REFILL_MARGIN_G;
  bool worthSaving = false;
  const container::Reading r = kept.usage.update(grams, seconds, limits, worthSaving);
  if (r.present) {
    report.values.add(sensorlink::kLevel, lroundf(r.percent * 10));
    report.values.add(sensorlink::kRefill, r.refill);
    report.values.add(sensorlink::kDaysLeft, r.daysLeft);
    report.values.add(sensorlink::kVolume, lroundf(r.leftGrams / 1000));  // a litre of water is a kilogram
  }
  report.values.add(sensorlink::kWeight, lroundf(grams));
  if (worthSaving) saveKept();
}

void setup() { beginNode(); }
void loop() { runNode(); }
