// ======================================================================
/*!
 * \file
 * \brief Regression tests for classes NFmiLocationBag and NFmiStationBag
 */
// ======================================================================

#include "NFmiLocationBag.h"
#include "NFmiStation.h"
#include "NFmiStationBag.h"
#include <regression/tframe.h>
#include <iostream>
#include <string>

using namespace std;

//! Protection against conflicts with global functions
namespace NFmiLocationBagTest
{
// ----------------------------------------------------------------------
/*!
 * \brief An assigned station bag does not find the stations of the old bag
 */
// ----------------------------------------------------------------------

void stationbagassignment()
{
  NFmiStationBag a;
  a.AddLocation(NFmiStation(1, "one", 25, 60));
  a.AddLocation(NFmiStation(2, "two", 26, 61));
  NFmiStationBag b;
  b.AddLocation(NFmiStation(3, "three", 27, 62));

  a = b;
  if (a.GetSize() != 1)
    TEST_FAILED("The assigned bag should have 1 station, got " + to_string(a.GetSize()));
  if (a.Location(NFmiLocation(26, 61)))
    TEST_FAILED("The assigned bag should not find station two of the old bag, index " +
                to_string(a.CurrentIndex()));
  if (!a.Location(NFmiLocation(27, 62)) || a.CurrentIndex() != 0)
    TEST_FAILED("The assigned bag should find station three at index 0");
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char *error_message_prefix() const { return "\n\t"; }
  void test(void) { TEST(stationbagassignment); }
};

}  // namespace NFmiLocationBagTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiLocationBag tester" << endl << "======================" << endl;
  NFmiLocationBagTest::tests t;
  return t.run();
}

// ======================================================================
