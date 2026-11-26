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
#include <sstream>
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
/*!
 * \brief An empty bag can be written and read back
 */
// ----------------------------------------------------------------------

void writeempty()
{
  NFmiLocationBag empty;
  std::stringstream ss;
  empty.Write(ss);
  NFmiLocationBag bag;
  bag.AddLocation(NFmiLocation(25, 60));
  bag.Read(ss);
  if (bag.GetSize() != 0)
    TEST_FAILED("The bag read back should be empty, got size " + to_string(bag.GetSize()));
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char *error_message_prefix() const { return "\n\t"; }
  void test(void)
  {
    TEST(stationbagassignment);
    TEST(writeempty);
  }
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
