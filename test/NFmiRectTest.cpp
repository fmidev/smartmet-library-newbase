// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiRect
 */
// ======================================================================

#include "NFmiRect.h"
#include <regression/tframe.h>
#include <iostream>
#include <string>

using namespace std;

//! Protection against conflicts with global functions
namespace NFmiRectTest
{
// ----------------------------------------------------------------------
/*!
 * \brief Test Intersection()
 */
// ----------------------------------------------------------------------

void intersection()
{
  NFmiRect overlap = NFmiRect(0, 0, 2, 2).Intersection(NFmiRect(1, 1, 3, 3));
  if (overlap.Left() != 1 || overlap.Top() != 1 || overlap.Right() != 2 || overlap.Bottom() != 2)
    TEST_FAILED("The intersection of 0,0-2,2 and 1,1-3,3 should be 1,1-2,2");

  NFmiRect disjoint = NFmiRect(0, 0, 1, 1).Intersection(NFmiRect(2, 2, 3, 3));
  if (!disjoint.IsEmpty())
    TEST_FAILED("The intersection of disjoint rectangles should be empty, got " +
                to_string(disjoint.Left()) + "," + to_string(disjoint.Top()) + "-" +
                to_string(disjoint.Right()) + "," + to_string(disjoint.Bottom()));
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char *error_message_prefix() const { return "\n\t"; }
  void test(void) { TEST(intersection); }
};

}  // namespace NFmiRectTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiRect tester" << endl << "===============" << endl;
  NFmiRectTest::tests t;
  return t.run();
}

// ======================================================================
