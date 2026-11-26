// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiTransformList
 */
// ======================================================================

#include "NFmiTransformList.h"
#include <regression/tframe.h>
#include <cmath>
#include <iostream>
#include <string>

using namespace std;

//! Protection against conflicts with global functions
namespace NFmiTransformListTest
{
// ----------------------------------------------------------------------
/*!
 * \brief Adding more mappings than the initial size keeps the earlier ones
 */
// ----------------------------------------------------------------------

void addmanymappings()
{
  NFmiTransformList list(2);
  // value = 10 * x on 0..30 in three ranges
  list.AddDataMapping(NFmiPoint(0, 0), NFmiPoint(10, 100));
  list.AddDataMapping(NFmiPoint(10, 100), NFmiPoint(20, 200));
  list.AddDataMapping(NFmiPoint(20, 200), NFmiPoint(30, 300));

  if (list.MaxRangeIndex() != 2)
    TEST_FAILED("Expected max range index 2, got " + to_string(list.MaxRangeIndex()));
  double v = list.Transform(5);
  if (std::abs(v - 50) > 1e-9)
    TEST_FAILED("Transform(5) should be 50, got " + to_string(v));
  v = list.Transform(25);
  if (std::abs(v - 250) > 1e-9)
    TEST_FAILED("Transform(25) should be 250, got " + to_string(v));
  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief An assigned list does not return the cached result of its old mappings
 */
// ----------------------------------------------------------------------

void assignment()
{
  NFmiTransformList a;
  a.AddDataMapping(NFmiPoint(0, 0), NFmiPoint(10, 100));
  NFmiTransformList b;
  b.AddDataMapping(NFmiPoint(0, 0), NFmiPoint(10, 20));

  double v = a.Transform(5);
  if (std::abs(v - 50) > 1e-9)
    TEST_FAILED("Transform(5) should be 50, got " + to_string(v));
  a = b;
  v = a.Transform(5);
  if (std::abs(v - 10) > 1e-9)
    TEST_FAILED("Transform(5) after assignment should be 10, got " + to_string(v));
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char *error_message_prefix() const { return "\n\t"; }
  void test(void)
  {
    TEST(addmanymappings);
    TEST(assignment);
  }
};

}  // namespace NFmiTransformListTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiTransformList tester" << endl << "========================" << endl;
  NFmiTransformListTest::tests t;
  return t.run();
}

// ======================================================================
