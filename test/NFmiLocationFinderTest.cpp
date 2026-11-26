// ======================================================================
/*!
 * \file
 * \brief Regression tests for namespace NFmiLocationFinder
 */
// ======================================================================

#include "NFmiLocationFinder.h"
#include "NFmiPoint.h"
#include <regression/tframe.h>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

std::string tostr(const NFmiPoint& p)
{
  std::stringstream out;
  out << p.X() << "," << p.Y();
  return out.str();
}

//! Protection against conflicts with global functions
namespace NFmiLocationFinderTest
{
// ----------------------------------------------------------------------

void optional_windows()
{
  NFmiLocationFinder finder;

  if (!finder.AddFile("data/name2longlat.win", true, true))
    TEST_FAILED("Failed to read test data");

  NFmiPoint p;

  p = finder.Find("Helsinki");
  if (p != NFmiPoint(24.95, 60.18))
    TEST_FAILED("Found wrong coordinates for Helsinki: " + tostr(p));

  p = finder.Find("Salla");
  if (p != NFmiPoint(28.6, 66.8))
    TEST_FAILED("Found wrong coordinates for Salla: " + tostr(p));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void optional_unix()
{
  NFmiLocationFinder finder;

  if (!finder.AddFile("data/name2longlat.unix", true, true))
    TEST_FAILED("Failed to read test data");

  NFmiPoint p;

  p = finder.Find("Helsinki");
  if (p != NFmiPoint(24.95, 60.18))
    TEST_FAILED("Found wrong coordinates for Helsinki: " + tostr(p));

  p = finder.Find("Salla");
  if (p != NFmiPoint(28.6, 66.8))
    TEST_FAILED("Found wrong coordinates for Salla: " + tostr(p));

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * Lines of the press format may end in a comment after the coordinates, e.g.
 * "Inari\t27.19\t68.91 //jarven lounaiskolkka" (qdpress Name2LongLat.txt); the comment must not
 * make the coordinate invalid.
 */
// ----------------------------------------------------------------------

void optional_trailing_comments()
{
  NFmiLocationFinder finder;

  if (!finder.AddFile("data/name2longlat.unix", true, true))
    TEST_FAILED("Failed to read test data");

  NFmiPoint p = finder.Find("Inari");
  if (p != NFmiPoint(27.19, 68.91))
    TEST_FAILED("Found wrong coordinates for Inari: " + tostr(p));

  p = finder.Find("Kevo");
  if (p != NFmiPoint(27.01, 69.71))
    TEST_FAILED("Found wrong coordinates for Kevo: " + tostr(p));

  p = finder.Find("Uudenkaupungin_kulma");
  if (p != NFmiPoint(21.35, 60.68))
    TEST_FAILED("Found wrong coordinates for Uudenkaupungin_kulma: " + tostr(p));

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
  void test(void)
  {
    TEST(optional_windows);
    TEST(optional_unix);
    TEST(optional_trailing_comments);
  }
};

}  // namespace NFmiLocationFinderTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiLocationFinder tester" << endl << "=========================" << endl;
  NFmiLocationFinderTest::tests t;
  return t.run();
}

// ======================================================================
