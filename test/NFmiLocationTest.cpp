// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiLocation
 */
// ======================================================================

#include "NFmiLocation.h"
#include <regression/tframe.h>
#include <cmath>
#include <iostream>
#include <string>

using namespace std;

//! Protection against conflicts with global functions
namespace NFmiLocationTest
{
// ----------------------------------------------------------------------
/*!
 * \brief Test Direction() is in the documented range [0,360]
 */
// ----------------------------------------------------------------------

void direction()
{
  NFmiLocation loc(25, 60);
  double east = loc.Direction(NFmiPoint(26, 60));
  if (std::abs(east - 89.57) > 0.01)
    TEST_FAILED("Direction to the east should be about 89.57, got " + to_string(east));
  double west = loc.Direction(NFmiPoint(24, 60));
  if (std::abs(west - 270.43) > 0.01)
    TEST_FAILED("Direction to the west should be about 270.43, got " + to_string(west));
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char *error_message_prefix() const { return "\n\t"; }
  void test(void) { TEST(direction); }
};

}  // namespace NFmiLocationTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiLocation tester" << endl << "===================" << endl;
  NFmiLocationTest::tests t;
  return t.run();
}

// ======================================================================
