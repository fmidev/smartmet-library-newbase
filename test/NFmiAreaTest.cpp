// ======================================================================
/*!
 * \file
 * \brief Regression tests for the NFmiArea classes
 */
// ======================================================================

#include "NFmiArea.h"
#include "NFmiAreaFactory.h"
#include "NFmiPoint.h"
#include "NFmiRotatedLatLonArea.h"
#include "NFmiStringTools.h"
#include "NFmiEquidistArea.h"
#include "NFmiStereographicArea.h"
#include <regression/tframe.h>
#include <cmath>
#include <iostream>
#include <memory>
#include <string>

using namespace std;

//! Protection against conflicts with global functions
namespace NFmiAreaTest
{
const double degree = M_PI / 180;

// ----------------------------------------------------------------------
/*!
 * \brief Rotated coordinates for the given south pole, an independent calculation
 */
// ----------------------------------------------------------------------

NFmiPoint rotate(const NFmiPoint &theLatLon, const NFmiPoint &theSouthPole)
{
  double theta = (90 + theSouthPole.Y()) * degree;
  double lon = (theLatLon.X() - theSouthPole.X()) * degree;
  double lat = theLatLon.Y() * degree;
  double x = cos(lat) * cos(lon);
  double y = cos(lat) * sin(lon);
  double z = sin(lat);
  double x2 = cos(theta) * x + sin(theta) * z;
  double z2 = -sin(theta) * x + cos(theta) * z;
  return NFmiPoint(atan2(y, x2) / degree, asin(z2) / degree);
}

// ----------------------------------------------------------------------
/*!
 * \brief True north azimuth of a rotated latlon area
 *
 * The expected values have been verified also with PROJ:
 * Fmi::OGR::gridNorth from +proj=longlat +R=6371220 to the spatial reference of the area.
 */
// ----------------------------------------------------------------------

void rotlatlon_truenorthazimuth()
{
  using NFmiStringTools::Convert;

  const NFmiPoint pole(0, -30);
  NFmiRotatedLatLonArea area(
      NFmiPoint(-10, -10), NFmiPoint(10, 10), pole, NFmiPoint(0, 0), NFmiPoint(1, 1), true);

  for (const auto &p :
       {NFmiPoint(40, 65), NFmiPoint(0, 60), NFmiPoint(-30, 70), NFmiPoint(25, 50)})
  {
    // The direction of the regular meridian in the rotated coordinates
    NFmiPoint p1 = rotate(p, pole);
    NFmiPoint p2 = rotate(p + NFmiPoint(0, 0.001), pole);

    if (area.ToRotLatLon(p).Distance(p1) > 1)
      TEST_FAILED("ToRotLatLon differs from the test calculation at " + Convert(p.X()) + "," +
                  Convert(p.Y()));

    double expected = atan2(p2.X() - p1.X(), p2.Y() - p1.Y()) / degree;
    if (expected < 0)
      expected += 360;

    double azimuth = area.TrueNorthAzimuth(p).Value();
    double diff = std::abs(azimuth - expected);
    if (diff > 180)
      diff = 360 - diff;
    if (diff > 0.01)
      TEST_FAILED("TrueNorthAzimuth at " + Convert(p.X()) + "," + Convert(p.Y()) + " should be " +
                  Convert(expected) + ", not " + Convert(azimuth));
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief The world coordinate origin of an azimuthal area is the projection centre
 */
// ----------------------------------------------------------------------

void azimuthal_centre()
{
  using NFmiStringTools::Convert;

  {
    NFmiStereographicArea area(NFmiPoint(6, 51.3), NFmiPoint(49, 70.2), 20);
    NFmiPoint centre = area.WorldXYToLatLon(NFmiPoint(0, 0));
    if (std::abs(centre.Y() - 90) > 1e-9)
      TEST_FAILED("The latitude of the origin of a polar stereographic area should be 90, not " +
                  Convert(centre.Y()));
    // One meter towards the central meridian is about 1/111000 degrees
    NFmiPoint near = area.WorldXYToLatLon(NFmiPoint(0, -1));
    if (std::abs(near.Y() - 90) > 2e-5 || std::abs(near.X() - 20) > 1e-6)
      TEST_FAILED("The point one meter from the pole should be at 20,89.99999, not " +
                  Convert(near.X()) + "," + Convert(near.Y()));
    // And the pole maps to the origin
    NFmiPoint xy = area.LatLonToWorldXY(NFmiPoint(20, 90));
    if (std::abs(xy.X()) > 1e-3 || std::abs(xy.Y()) > 1e-3)
      TEST_FAILED("The pole should be at the world coordinate origin of a polar stereographic area");
  }

  {
    NFmiEquidistArea area(
        NFmiPoint(15, 55), NFmiPoint(35, 65), 25, NFmiPoint(0, 0), NFmiPoint(1, 1), 60);
    NFmiPoint xy = area.LatLonToWorldXY(NFmiPoint(25, 60));
    if (std::abs(xy.X()) > 1e-3 || std::abs(xy.Y()) > 1e-3)
      TEST_FAILED("25,60 should be at the world coordinate origin of the equidistant area");
    NFmiPoint centre = area.WorldXYToLatLon(NFmiPoint(0, 0));
    if (std::abs(centre.X() - 25) > 1e-9 || std::abs(centre.Y() - 60) > 1e-9)
      TEST_FAILED("The origin of the equidistant area should be 25,60, not " +
                  Convert(centre.X()) + "," + Convert(centre.Y()));
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief The distance from the centre of an equidistant area is the distance on the sphere
 */
// ----------------------------------------------------------------------

void equidist_distance()
{
  using NFmiStringTools::Convert;

  // Polar area: the distance from the pole is R * colatitude
  NFmiEquidistArea area(
      NFmiPoint(-10, 10), NFmiPoint(10, 80), 0, NFmiPoint(0, 0), NFmiPoint(1, 1), 90);

  for (double lat : {80.0, 45.0, 1.0, 0.001, 0.0, -0.001, -1.0, -45.0})
    for (double lon : {0.0, 30.0, -120.0})
    {
      NFmiPoint xy = area.LatLonToWorldXY(NFmiPoint(lon, lat));
      double distance = sqrt(xy.X() * xy.X() + xy.Y() * xy.Y());
      double expected = kRearth * (90 - lat) * degree;
      if (std::abs(distance - expected) > 1)
        TEST_FAILED("The distance of " + Convert(lon) + "," + Convert(lat) +
                    " from the pole should be " + Convert(expected) + " m, not " +
                    Convert(distance));
    }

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
    TEST(rotlatlon_truenorthazimuth);
    TEST(azimuthal_centre);
    TEST(equidist_distance);
  }
};

}  // namespace NFmiAreaTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiArea tester" << endl << "===============" << endl;
  NFmiAreaTest::tests t;
  return t.run();
}

// ======================================================================
