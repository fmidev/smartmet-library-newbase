// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiHPlaceDescriptor
 */
// ======================================================================

#include "NFmiArea.h"
#include "NFmiAreaFactory.h"
#include "NFmiGrid.h"
#include "NFmiPoint.h"
#include "NFmiFileSystem.h"
#include <cstdio>
#include <regression/tframe.h>
#include <cmath>
#include <iostream>
#include <string>

using namespace std;

//! Protection against conflicts with global functions
namespace NFmiGridTest
{
// ----------------------------------------------------------------------

void gridtolatlon()
{
  auto area = NFmiAreaFactory::Create("latlon:20,60,40,70:50x50km");
  auto width = round(area->Width());
  auto height = round(area->Height());
  NFmiGrid grid(area.get(), width, height);

  {
    auto expected = NFmiPoint(20, 60);
    auto latlon = grid.GridToLatLon(NFmiPoint(0, 0));
    if (latlon.Distance(expected) > 1000)
      TEST_FAILED("Failed to get correct bottom left corner coordinate");
  }
  {
    auto expected = NFmiPoint(40, 70);
    auto latlon = grid.GridToLatLon(NFmiPoint(width - 1, height - 1));
    if (latlon.Distance(expected) > 1000)
      TEST_FAILED("Failed to get correct top right corner coordinate");
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * The actual test suite
 */
// ----------------------------------------------------------------------
/*!
 * \brief Data written by NFmiDataPool::WriteTextData can be read back
 */
// ----------------------------------------------------------------------

void datapooltextdata()
{
  std::vector<float> values{1.5, 2, 30, 4.25};
  NFmiDataPool pool;
  pool.Init(4, values.data());
  std::string tmpfile = NFmiFileSystem::TemporaryFile("/tmp");
  bool ok = pool.WriteTextData(4, tmpfile.c_str());
  NFmiDataPool pool2;
  ok = ok && pool2.ReadTextData(4, tmpfile.c_str());
  std::remove(tmpfile.c_str());
  if (!ok)
    TEST_FAILED("Writing or reading the text data failed");
  for (unsigned long i = 0; i < 4; i++)
    if (pool2.IndexFloatValue(i) != values[i])
      TEST_FAILED("Value " + std::to_string(i) + " should be " + std::to_string(values[i]) +
                  ", not " + std::to_string(pool2.IndexFloatValue(i)));
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char* error_message_prefix() const { return "\n\t"; }
  void test(void) { TEST(gridtolatlon); }
    TEST(datapooltextdata);
};

}  // namespace NFmiGridTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiGrid tester" << endl << "===========================" << endl;
  NFmiGridTest::tests t;
  return t.run();
}

// ======================================================================
