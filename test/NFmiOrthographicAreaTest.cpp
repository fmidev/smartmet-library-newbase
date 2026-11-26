// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiOrthographicArea
 */
// ======================================================================

#include "NFmiOrthographicArea.h"
#include <regression/tframe.h>
#include <cmath>
#include <iostream>
#include <string>

using namespace std;

//! Protection against conflicts with global functions
namespace NFmiOrthographicAreaTest
{
std::string str(const NFmiPoint &p)
{
  return to_string(p.X()) + "," + to_string(p.Y());
}

// ----------------------------------------------------------------------
/*!
 * \brief WorldXYToLatLon inverts LatLonToWorldXY also behind the pole
 */
// ----------------------------------------------------------------------

void worldxytolatlon()
{
  NFmiOrthographicArea area(NFmiPoint(0, 60));
  const NFmiPoint points[] = {NFmiPoint(10, 50), NFmiPoint(-30, 70), NFmiPoint(170, 80),
                              NFmiPoint(-120, 75)};
  for (const auto &p : points)
  {
    NFmiPoint xy = area.LatLonToWorldXY(p);
    NFmiPoint latlon = area.WorldXYToLatLon(xy);
    if (std::abs(latlon.X() - p.X()) > 1e-6 || std::abs(latlon.Y() - p.Y()) > 1e-6)
      TEST_FAILED("Point " + str(p) + " came back as " + str(latlon));
  }

  NFmiOrthographicArea area2(NFmiPoint(100, 60));
  NFmiPoint p(-120, 75);
  NFmiPoint latlon = area2.WorldXYToLatLon(area2.LatLonToWorldXY(p));
  if (std::abs(latlon.X() - p.X()) > 1e-6 || std::abs(latlon.Y() - p.Y()) > 1e-6)
    TEST_FAILED("Point " + str(p) + " came back as " + str(latlon) + " for centre 100,60");
  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief An assigned area projects like the area assigned from
 */
// ----------------------------------------------------------------------

void assignment()
{
  NFmiOrthographicArea a(NFmiPoint(0, 60));
  NFmiOrthographicArea b(NFmiPoint(100, 50));
  a = b;
  NFmiPoint p(110, 55);
  NFmiPoint xya = a.LatLonToWorldXY(p);
  NFmiPoint xyb = b.LatLonToWorldXY(p);
  if (std::abs(xya.X() - xyb.X()) > 1e-6 || std::abs(xya.Y() - xyb.Y()) > 1e-6)
    TEST_FAILED("Assigned area gives " + str(xya) + " instead of " + str(xyb));
  NFmiPoint latlon = a.WorldXYToLatLon(xyb);
  if (std::abs(latlon.X() - p.X()) > 1e-6 || std::abs(latlon.Y() - p.Y()) > 1e-6)
    TEST_FAILED("Assigned area inverts to " + str(latlon) + " instead of " + str(p));
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char *error_message_prefix() const { return "\n\t"; }
  void test(void)
  {
    TEST(worldxytolatlon);
    TEST(assignment);
  }
};

}  // namespace NFmiOrthographicAreaTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiOrthographicArea tester" << endl << "===========================" << endl;
  NFmiOrthographicAreaTest::tests t;
  return t.run();
}

// ======================================================================
