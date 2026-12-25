// Arithmetic of a scale under a container: from the load cells' counts to grams, what is left,
// how long it lasts and when to refill. Nothing in it is about water, so a pantry scale or a pet
// bowl can use it as it is. It uses no Arduino code, so it can also be tested on a computer.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>

namespace container {

// ---------- From counts to grams ----------

// The converter gives 24-bit numbers. At either end the wires are loose or a cell is broken.
constexpr int32_t kLowestCount = -8388608, kHighestCount = 8388607;
// Four 50 kg half-bridge cells on an HX711 at gain 128 give 10 to 22 counts for a gram: this is for
// 1 mV/V. It only has to be right within a factor of 3, because the calibration finds the real one.
constexpr float kUsualCountsPerGram = 10.7f;
// Half of the readings may lie this far apart, about 70 to 150 g. More means that something moves.
constexpr int32_t kSteadyCounts = 1500;

struct Scale {
  bool hasZero = false, hasSpan = false;
  int32_t zero = 0;                            // counts with no container on it
  float countsPerGram = kUsualCountsPerGram;   // rough, until it is calibrated. Below 0 if two wires are swapped.

  float grams(int32_t counts) const { return (static_cast<float>(counts) - zero) / countsPerGram; }

  // Whether at least that many grams stand on it. Works before the calibration, and with swapped wires.
  bool isLoaded(int32_t counts, float leastGrams) const { return hasZero && fabsf(grams(counts)) > leastGrams; }

  // Learns the counts for a gram from a full container of known weight. After the first time only
  // a small correction is taken, so that a half-empty one is not mistaken for a full one.
  bool calibrate(int32_t counts, float knownGrams, float leastGrams) {
    if (!isLoaded(counts, leastGrams) || knownGrams < leastGrams) return false;
    const float found = (static_cast<float>(counts) - zero) / knownGrams;
    if (fabsf(found) < kUsualCountsPerGram / 3 || fabsf(found) > kUsualCountsPerGram * 3) return false;
    if (hasSpan && fabsf(found / countsPerGram - 1) > 0.10f) return false;
    countsPerGram = found;
    hasSpan = true;
    return true;
  }
};

// Average of the middle half of the readings, which it sorts in place. Returns false if they
// are too far apart or at the end of the range.
inline bool steadyValue(int32_t* values, size_t count, int32_t& out) {
  if (count < 4) return false;
  for (size_t i = 1; i < count; i++) {
    const int32_t v = values[i];
    size_t j = i;
    for (; j > 0 && values[j - 1] > v; j--) values[j] = values[j - 1];
    values[j] = v;
  }
  const size_t from = count / 4, to = count - count / 4;
  if (values[from] <= kLowestCount || values[to - 1] >= kHighestCount) return false;
  if (values[to - 1] - values[from] > kSteadyCounts) return false;
  int64_t sum = 0;
  for (size_t i = from; i < to; i++) sum += values[i];
  out = static_cast<int32_t>(sum / static_cast<int64_t>(to - from));
  return true;
}

// ---------- What is left, and how long it lasts ----------

constexpr uint32_t kDay = 86400;
constexpr int32_t kMostDays = 999;
constexpr float kMemoryDays = 14;     // how far back the average reaches

struct Limits {
  float emptyGrams, fullGrams;   // the container, empty and full
  float refillGrams;             // refill when less than this is left in it
  float bigStep;                 // a step that is looked at once more before it is believed
  float refillMargin;            // the warning ends this far above refillGrams

  float content() const { return fullGrams - emptyGrams > 1 ? fullGrams - emptyGrams : 1; }
};

struct Reading {
  bool present = false;   // a container stands on the scale
  float leftGrams = 0, percent = 0;
  int32_t daysLeft = 0;
  bool refill = false;
};

struct Usage {
  float gramsPerDay = 4000;
  uint16_t daysLearned = 0;
  bool hasLast = false;
  float lastGrams = 0;       // the last weight that was believed
  bool refill = false;
  uint32_t daySeconds = 0;   // the day that is being measured, and what was used in it
  float dayGrams = 0;
  bool maybe = false;        // something changed a lot, and is looked at once more
  float maybeGrams = 0;

  // After a power cut nobody knows how much time went by, so a new day begins.
  void forgetDay() {
    daySeconds = 0;
    dayGrams = 0;
    maybe = false;
  }

  // Takes the weight on the scale, seconds after the last time. worthSaving tells
  // that something was learned that should outlast a power cut.
  Reading update(float grams, uint32_t seconds, const Limits& limits, bool& worthSaving) {
    Reading r;
    worthSaving = false;
    if (grams < limits.emptyGrams / 2 - limits.refillMargin / 4) {  // taken away
      maybe = false;
      return r;
    }
    r.present = true;
    r.leftGrams = grams - limits.emptyGrams;
    if (r.leftGrams < 0) r.leftGrams = 0;
    daySeconds += seconds;

    const bool wantsRefill = r.leftGrams < limits.refillGrams + (refill ? limits.refillMargin : 0);
    const bool odd = hasLast && (fabsf(grams - lastGrams) > limits.bigStep || wantsRefill != refill);
    // Somebody may be lifting it or leaning on it just now. The next look tells.
    if (odd && !(maybe && fabsf(grams - maybeGrams) < limits.bigStep / 3)) {
      maybe = true;
      maybeGrams = grams;
    } else {
      maybe = false;
      if (!hasLast || wantsRefill != refill) worthSaving = true;
      if (hasLast) {
        // Lighter: used. Much heavier: refilled or exchanged, which says nothing about the use.
        const float used = lastGrams - grams;
        if (used > -limits.bigStep) dayGrams += used;
      }
      hasLast = true;
      lastGrams = grams;
      refill = wantsRefill;
      if (daySeconds >= kDay) {
        learn(dayGrams * kDay / daySeconds, limits.content());
        forgetDay();
        worthSaving = true;
      }
    }

    r.refill = refill;
    r.percent = 100 * r.leftGrams / limits.content();
    if (r.percent > 100) r.percent = 100;
    const float slowest = limits.content() / 100;  // so that the days left stay a sensible number
    const float days = r.leftGrams / (gramsPerDay > slowest ? gramsPerDay : slowest);
    r.daysLeft = days > kMostDays ? kMostDays : static_cast<int32_t>(days);
    return r;
  }

 private:
  void learn(float used, float content) {
    // A little below 0 is drift, and is kept so that it averages out.
    if (used < content * -0.05f || used > content * 5) return;
    // The first guess counts as one day.
    const float share = 1.0f / (daysLearned + 2 < kMemoryDays ? daysLearned + 2 : kMemoryDays);
    gramsPerDay += (used - gramsPerDay) * share;
    if (daysLearned < UINT16_MAX) daysLearned++;
  }
};

}  // namespace container
