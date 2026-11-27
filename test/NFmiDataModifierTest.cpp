// ======================================================================
/*!
 * \file
 * \brief Regression tests for the NFmiDataModifier statistics classes
 */
// ======================================================================

#include "NFmiDataModifier.h"
#include "NFmiDataModifierAllValidAvg.h"
#include "NFmiDataModifierAllValidSum.h"
#include "NFmiDataModifierAvg.h"
#include "NFmiDataModifierAvgAbs.h"
#include "NFmiDataModifierChange.h"
#include "NFmiDataModifierCombi.h"
#include "NFmiDataModifierMax.h"
#include "NFmiDataModifierMaxMean.h"
#include "NFmiDataModifierMaxPlace.h"
#include "NFmiDataModifierMedian.h"
#include "NFmiDataModifierMin.h"
#include "NFmiDataModifierMinPlace.h"
#include "NFmiDataModifierMode.h"
#include "NFmiDataModifierStandardDeviation.h"
#include "NFmiDataModifierSum.h"
#include "NFmiGlobals.h"
#include "NFmiIntegrationSelector.h"
#include <regression/tframe.h>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace NFmiDataModifierTest
{
const std::vector<float> values{1, 2, 3, 4, 10};
const std::vector<float> values_with_missing{1, kFloatMissing, 2, 3, 4, 10};

float feed(NFmiDataModifier& modifier, const std::vector<float>& theValues)
{
  modifier.Clear();
  for (float value : theValues)
    modifier.Calculate(value);
  return modifier.CalculationResult();
}

std::string str(float value)
{
  return value == kFloatMissing ? "missing" : std::to_string(value);
}

void check(const std::string& name, float result, float expected)
{
  bool ok = (expected == kFloatMissing ? result == kFloatMissing
                                       : std::abs(result - expected) < 1e-4);
  if (!ok)
    TEST_FAILED(name + ": expected " + str(expected) + ", got " + str(result));
}

// ----------------------------------------------------------------------

void basic_statistics()
{
  NFmiDataModifierMin min;
  check("min", feed(min, values), 1);
  check("min with missing", feed(min, values_with_missing), 1);

  NFmiDataModifierMax max;
  check("max", feed(max, values), 10);
  check("max with missing", feed(max, values_with_missing), 10);

  NFmiDataModifierAvg avg;
  check("avg", feed(avg, values), 4);
  check("avg with missing", feed(avg, values_with_missing), 4);

  NFmiDataModifierSum sum;
  check("sum", feed(sum, values), 20);
  check("sum with missing", feed(sum, values_with_missing), 20);

  // Clear resets the state
  check("avg after clear", feed(avg, {5}), 5);

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void no_values()
{
  NFmiDataModifierMin min;
  check("min of nothing", feed(min, {}), kFloatMissing);
  NFmiDataModifierMax max;
  check("max of nothing", feed(max, {}), kFloatMissing);
  NFmiDataModifierAvg avg;
  check("avg of nothing", feed(avg, {}), kFloatMissing);
  check("avg of missing", feed(avg, {kFloatMissing, kFloatMissing}), kFloatMissing);
  TEST_PASSED();
}

// ----------------------------------------------------------------------

void median()
{
  NFmiDataModifierMedian median;
  check("median", feed(median, values), 3);
  check("median with missing", feed(median, values_with_missing), 3);

  NFmiDataModifierMedian low(0);
  check("0% fractile", feed(low, values), 1);

  // The 100% fractile used to read past the end of the array
  NFmiDataModifierMedian high(100);
  check("100% fractile", feed(high, values), 10);

  NFmiDataModifierMedian quartile(25);
  check("25% fractile", feed(quartile, values), 2);

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void standard_deviation()
{
  NFmiDataModifierStandardDeviation sdev;
  // Deviations from the mean 4 are -3,-2,-1,0,6, the sum of squares is 50
  // The sample standard deviation divides by n-1
  check("standard deviation", feed(sdev, values), std::sqrt(50.0F / 4));
  check("standard deviation with missing", feed(sdev, values_with_missing), std::sqrt(50.0F / 4));
  check("standard deviation of one value", feed(sdev, {7}), kFloatMissing);
  check("constant standard deviation", feed(sdev, {7, 7, 7}), 0);
  // A large mean with a small deviation needs double precision sums
  check("standard deviation of 1000.1, 1000.2, 1000.3",
        feed(sdev, {1000.1F, 1000.2F, 1000.3F}),
        0.1F);
  TEST_PASSED();
}

// ----------------------------------------------------------------------

void change()
{
  NFmiDataModifierChange change;
  check("change", feed(change, values), 9);
  check("decreasing change", feed(change, {10, 4, 3}), -7);
  TEST_PASSED();
}

// ----------------------------------------------------------------------

void mode()
{
  NFmiDataModifierMode mode;
  // The most frequent value, not the largest one
  check("mode", feed(mode, {1, 2, 2, 3, 2, 1}), 2);
  check("mode with ties", feed(mode, {5, 4, 4, 5}), 5);
  check("mode with missing", feed(mode, {kFloatMissing, kFloatMissing, 3}), 3);
  TEST_PASSED();
}

// ----------------------------------------------------------------------

void all_valid()
{
  NFmiDataModifierAllValidAvg avg;
  check("all valid avg", feed(avg, values), 4);
  check("all valid avg with missing", feed(avg, values_with_missing), kFloatMissing);

  NFmiDataModifierAllValidSum sum;
  check("all valid sum", feed(sum, values), 20);
  check("all valid sum with missing", feed(sum, values_with_missing), kFloatMissing);
  TEST_PASSED();
}

// ----------------------------------------------------------------------

void maxmean()
{
  NFmiDataModifierMaxMean maxmean;
  // mean / max = 0.4 gives the mean of the mean and the maximum
  check("maxmean", feed(maxmean, values), 7);
  // mean / max = 1
  check("maxmean of equal values", feed(maxmean, {2, 2, 2}), 2);
  // 0 / 0 is not a number
  check("maxmean of zeros", feed(maxmean, {0, 0, 0}), 0);
  check("maxmean of nothing", feed(maxmean, {}), kFloatMissing);

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// The probability of an integrator without values was 0/0 = NaN

void combi_probability_without_values()
{
  NFmiDataModifierCombi modifier(11, 100.);
  NFmiIntegrationSelector selector(kFmiProb, kValueGreaterThanLimit, 5);

  float result = modifier.CalcResult(selector);
  if (result != kFloatMissing)
    TEST_FAILED("The probability without any values should be missing, not " +
                std::to_string(result));

  modifier.Calculate(kFloatMissing);
  result = modifier.CalcResult(selector);
  if (result != kFloatMissing)
    TEST_FAILED("The probability with only missing values should be missing, not " +
                std::to_string(result));

  for (float value : {2.F, 6.F, 8.F, 9.F})
    modifier.Calculate(value);
  check("combi probability", modifier.CalcResult(selector), 75);

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// A modifier which does not allow missing values must work again after Clear()

void clear_after_missing()
{
  NFmiDataModifierAllValidAvg allvalid;
  check("all valid avg with missing", feed(allvalid, values_with_missing), kFloatMissing);
  check("all valid avg reused", feed(allvalid, values), 4);

  NFmiDataModifierAvg avg;
  avg.SetMissingAllowed(false);
  check("strict avg with missing", feed(avg, values_with_missing), kFloatMissing);
  check("strict avg reused", feed(avg, values), 4);

  NFmiDataModifierAvgAbs avgabs;
  avgabs.SetMissingAllowed(false);
  check("strict avgabs with missing", feed(avgabs, values_with_missing), kFloatMissing);
  check("strict avgabs reused", feed(avgabs, values), 4);

  NFmiDataModifierMax max;
  max.SetMissingAllowed(false);
  check("strict max with missing", feed(max, values_with_missing), kFloatMissing);
  check("strict max reused", feed(max, values), 10);

  NFmiDataModifierMin min;
  min.SetMissingAllowed(false);
  check("strict min with missing", feed(min, values_with_missing), kFloatMissing);
  check("strict min reused", feed(min, values), 1);

  NFmiDataModifierMedian median;
  median.SetMissingAllowed(false);
  check("strict median with missing", feed(median, values_with_missing), kFloatMissing);
  check("strict median reused", feed(median, values), 3);

  NFmiDataModifierMaxPlace maxplace;
  maxplace.SetMissingAllowed(false);
  maxplace.Clear();
  for (float value : values_with_missing)
    maxplace.Calculate(value, nullptr);
  check("strict maxplace with missing", maxplace.CalculationResult(), kFloatMissing);
  maxplace.Clear();
  for (float value : values)
    maxplace.Calculate(value, nullptr);
  check("strict maxplace reused", maxplace.CalculationResult(), 10);

  NFmiDataModifierMinPlace minplace;
  minplace.SetMissingAllowed(false);
  minplace.Clear();
  for (float value : values_with_missing)
    minplace.Calculate(value, nullptr);
  check("strict minplace with missing", minplace.CalculationResult(), kFloatMissing);
  minplace.Clear();
  for (float value : values)
    minplace.Calculate(value, nullptr);
  check("strict minplace reused", minplace.CalculationResult(), 1);

  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  const char* error_message_prefix() const override { return "\n\t"; }
  void test() override
  {
    TEST(basic_statistics);
    TEST(no_values);
    TEST(median);
    TEST(standard_deviation);
    TEST(change);
    TEST(mode);
    TEST(all_valid);
    TEST(maxmean);
    TEST(combi_probability_without_values);
    TEST(clear_after_missing);
  }
};

}  // namespace NFmiDataModifierTest

int main()
{
  cout << endl << "NFmiDataModifier tester" << endl << "=======================" << endl;
  NFmiDataModifierTest::tests t;
  return t.run();
}
