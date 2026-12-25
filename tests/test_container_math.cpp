// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include "../firmware/water_can_scale/container_math.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)
static bool near(float a, float b, float by) { return std::fabs(a - b) <= by; }

static container::Limits can() {
  container::Limits l;
  l.emptyGrams = 700;
  l.fullGrams = 20700;
  l.refillGrams = 4000;
  l.bigStep = 1500;
  l.refillMargin = 500;
  return l;
}
constexpr float kLeast = 5000;

static void testScale() {
  container::Scale s;
  CHECK(!s.isLoaded(400000, kLeast));             // no zero yet, so nothing can be said
  CHECK(!s.calibrate(400000, 20700, kLeast));
  s.zero = -120000;                               // cheap cells are far from 0 when empty
  s.hasZero = true;
  const int32_t full = -120000 + static_cast<int32_t>(20700 * 9.4f);
  CHECK(!s.isLoaded(-119000, kLeast));
  CHECK(!s.calibrate(-119000, 20700, kLeast));    // nothing on it
  CHECK(s.calibrate(full, 20700, kLeast));
  CHECK(near(s.grams(full), 20700, 1));
  CHECK(near(s.grams(-120000), 0, 1));
  const int32_t half = -120000 + static_cast<int32_t>(15700 * 9.4f);
  CHECK(!s.calibrate(half, 20700, kLeast));       // a can that was begun is not taken for a full one
  CHECK(near(s.grams(full), 20700, 1));           // and changes nothing

  container::Scale swapped;                       // two signal wires the wrong way round
  swapped.hasZero = true;
  CHECK(swapped.calibrate(-20700 * 11, 20700, kLeast));
  CHECK(near(swapped.grams(-5000 * 11), 5000, 1));

  container::Scale broken;                        // one that hardly answers, or answers too much
  broken.hasZero = true;
  CHECK(!broken.calibrate(20700 * 3, 20700, 1000));
  CHECK(!broken.calibrate(20700 * 40, 20700, kLeast));

  int32_t out = 0;
  int32_t good[] = {1000, 1010, 990, 1005, 900000, 995, 1000, -50000};  // two stray ones
  CHECK(container::steadyValue(good, 8, out) && near(out, 1000, 10));
  int32_t moving[] = {1000, 9000, 3000, 7000, 5000, 11000, 2000, 6000};
  CHECK(!container::steadyValue(moving, 8, out));
  int32_t loose[] = {8388607, 8388607, 8388607, 8388607, 8388607, 8388607, 8388607, 8388607};
  CHECK(!container::steadyValue(loose, 8, out));
  CHECK(!container::steadyValue(good, 3, out));
}

// A home that uses perDay grams between 7 and 22 h and changes the can when it is empty.
// The scale looks once an hour, with the cells' noise and drift.
static void testMonths(float perDay) {
  container::Usage u;
  const container::Limits l = can();
  float water = 20000;
  bool saving = false, warned = false;
  int cans = 1, falseAlarms = 0, late = 0, worstDays = 0;
  float leftAtWarning = 0;
  for (int hour = 0; hour < 90 * 24; hour++) {
    const int hourOfDay = hour % 24;
    if (hourOfDay >= 7 && hourOfDay < 22) water -= perDay / 15;
    if (water < 300) {
      if (!warned) late++;
      water = 20000 - std::rand() % 800;  // not every can is filled alike
      cans++;
      warned = false;
    }
    const float drift = 100 * std::sin(hour * 0.26f) + hour * 0.02f;
    float noise = (std::rand() % 41) - 20;
    container::Reading r = u.update(700 + water + drift + noise, 3600, l, saving);
    CHECK(r.present);
    if (u.maybe) {  // the second look, 2 minutes later
      noise = (std::rand() % 41) - 20;
      r = u.update(700 + water + drift + noise, 120, l, saving);
      CHECK(!u.maybe);
    }
    CHECK(near(r.percent, water / 200, 1.5f));
    if (r.refill && !warned) {
      warned = true;
      leftAtWarning = water;
    }
    if (r.refill && water > 5000) falseAlarms++;
    if (hour > 30 * 24 && hourOfDay == 0) {
      const int off = std::abs(r.daysLeft - static_cast<int>(water / perDay));
      if (off > worstDays) worstDays = off;
    }
  }
  std::printf("  %.0f g a day: %d cans, average found %.0f g, days left off by at most %d, last warning at %.0f g\n", perDay, cans, u.gramsPerDay, worstDays, leftAtWarning);
  CHECK(falseAlarms == 0 && late == 0);
  CHECK(near(u.gramsPerDay, perDay, perDay * 0.12f + 100));
  CHECK(worstDays <= 1 + 2000 / perDay);
}

static void testOddThings() {
  container::Usage u;
  const container::Limits l = can();
  bool saving = false;
  container::Reading r = u.update(10700, 0, l, saving);
  CHECK(r.present && saving && !r.refill && r.daysLeft == 2 && near(r.leftGrams, 10000, 1) && near(r.percent, 50, 0.1f));

  // Somebody tips the can to pour: for one look it seems nearly empty. No warning, nothing learned.
  r = u.update(3000, 3600, l, saving);
  CHECK(!r.refill && u.maybe);
  r = u.update(10300, 120, l, saving);
  CHECK(!r.refill && !u.maybe && near(u.dayGrams, 400, 1));

  // Taken away, and a full one put there.
  r = u.update(20, 3600, l, saving);
  CHECK(!r.present && !u.maybe);
  r = u.update(20600, 3600, l, saving);
  CHECK(r.present && u.maybe && near(r.percent, 99.5f, 0.1f));  // shown at once
  r = u.update(20590, 120, l, saving);
  CHECK(!u.maybe && near(u.dayGrams, 400, 1));                  // and not taken for use

  // Below the mark: warned after a second look, kept while it hovers there, and ended by a new can.
  u.update(4650, 3600, l, saving);
  r = u.update(4650, 120, l, saving);
  CHECK(r.refill && saving);
  r = u.update(4900, 3600, l, saving);
  CHECK(r.refill && !u.maybe);
  u.update(20700, 3600, l, saving);
  r = u.update(20700, 120, l, saving);
  CHECK(!r.refill && saving);

  // Water left in a dispenser under a new can: not over 100%.
  r = u.update(22000, 3600, l, saving);
  CHECK(r.percent == 100);

  // Nobody at home for two months: the days left grow, but stay a sensible number.
  for (int day = 0; day < 60; day++) r = u.update(22000, 86400, l, saving);
  CHECK(r.daysLeft > 50 && r.daysLeft <= 110);

  // Empty, and lighter than the setting says: nothing left, and not less than that.
  container::Usage v;
  r = v.update(600, 0, l, saving);
  CHECK(r.present && r.leftGrams == 0 && r.daysLeft == 0 && r.refill);

  // Zero was set with the empty container on it, so its weight is 0. Full below empty is no crash.
  container::Limits odd = l;
  odd.emptyGrams = 0;
  odd.fullGrams = 0;
  container::Usage w;
  r = w.update(-50, 0, odd, saving);
  CHECK(r.present && r.leftGrams == 0 && r.percent == 0);
}

// A 200 g bowl that holds 400 g, to see that nothing depends on the size of a water can.
static void testSmall() {
  container::Limits l;
  l.emptyGrams = 200;
  l.fullGrams = 600;
  l.refillGrams = 100;
  l.bigStep = 100;
  l.refillMargin = 30;
  container::Usage u;
  u.gramsPerDay = 200;
  bool saving = false;
  container::Reading r = u.update(600, 0, l, saving);
  CHECK(r.percent == 100 && r.daysLeft == 2 && !r.refill);
  u.update(280, 3600, l, saving);
  r = u.update(280, 120, l, saving);
  CHECK(r.refill && near(r.percent, 20, 0.1f));
}

int main() {
  testScale();
  testMonths(2000);
  testMonths(5000);
  testMonths(12000);
  testOddThings();
  testSmall();
  std::printf(failures ? "%d checks failed\n" : "Scale arithmetic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
