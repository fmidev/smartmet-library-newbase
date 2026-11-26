// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiVPlaceDescriptor
 */
// ======================================================================

#include "NFmiLevel.h"
#include "NFmiLevelBag.h"
#include "NFmiVPlaceDescriptor.h"
#include <regression/tframe.h>
#include <iostream>
#include <string>

//! Protection against conflicts with global functions
namespace NFmiVPlaceDescriptorTest
{
// ----------------------------------------------------------------------

// The copy constructor must copy the level activity like operator= does

void copyactivity()
{
  NFmiLevelBag levels;
  levels.AddLevel(NFmiLevel(kFmiPressureLevel, 1000));
  levels.AddLevel(NFmiLevel(kFmiPressureLevel, 850));
  levels.AddLevel(NFmiLevel(kFmiPressureLevel, 500));
  NFmiVPlaceDescriptor v(levels);
  v.Index(1);
  v.SetActivity(false);

  NFmiVPlaceDescriptor copy(v);
  copy.Index(1);
  if (copy.IsActive())
    TEST_FAILED("Level 1 of a copy constructed descriptor should be inactive");
  copy.Index(2);
  if (!copy.IsActive())
    TEST_FAILED("Level 2 of a copy constructed descriptor should be active");

  NFmiVPlaceDescriptor assigned;
  assigned = v;
  assigned.Index(1);
  if (assigned.IsActive())
    TEST_FAILED("Level 1 of an assigned descriptor should be inactive");

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * The actual test suite
 */
// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char* error_message_prefix() const { return "\n\t"; }
  void test(void) { TEST(copyactivity); }
};

}  // namespace NFmiVPlaceDescriptorTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiVPlaceDescriptor tester" << endl << "===========================" << endl;
  NFmiVPlaceDescriptorTest::tests t;
  return t.run();
}

// ======================================================================
