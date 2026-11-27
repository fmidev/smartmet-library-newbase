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
#include "NFmiGrid.h"
#include "NFmiHPlaceDescriptor.h"
#include "NFmiLambertConformalConicArea.h"
#include "NFmiWebMercatorArea.h"
#include <gis/CoordinateMatrix.h>
#include <gis/SpatialReference.h>
#include "NFmiLambertEqualArea.h"
#include "NFmiRect.h"
#include <regression/tframe.h>
#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>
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
      TEST_FAILED("The pole should be at the world coordinate origin of a stereographic area");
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
 * \brief The hash value of an area or a grid through a base class must depend on the projection
 */
// ----------------------------------------------------------------------

void hashvalues()
{
  {
    NFmiLambertConformalConicArea a(NFmiPoint(5, 50), NFmiPoint(40, 70), 15, 63, 63, 63);
    NFmiLambertConformalConicArea b(NFmiPoint(5, 50), NFmiPoint(40, 70), 20, 63, 63, 63);
    NFmiLambertConformalConicArea c(NFmiPoint(0, 40), NFmiPoint(30, 60), 15, 63, 63, 63);
    const NFmiArea *base = &a;
    if (a.HashValue() == b.HashValue() || a.HashValue() == c.HashValue())
      TEST_FAILED("Different LCC areas have the same hash value");
    if (base->HashValueKludge() != a.HashValue())
      TEST_FAILED("HashValueKludge does not dispatch to NFmiLambertConformalConicArea");

    NFmiGrid ga(&a, 10, 10);
    NFmiGrid gb(&b, 10, 10);
    NFmiGrid gc(&c, 10, 10);
    if (ga.HashValue() == gb.HashValue() || ga.HashValue() == gc.HashValue())
      TEST_FAILED("Grids of different LCC areas have the same hash value");
    if (ga.HashValue() != NFmiGrid(&a, 10, 10).HashValue())
      TEST_FAILED("Equal grids of the same LCC area have different hash values");
    if (ga.HashValue() == NFmiGrid(&a, 10, 11).HashValue())
      TEST_FAILED("Grids of different sizes have the same hash value");

    NFmiHPlaceDescriptor ha(ga);
    NFmiHPlaceDescriptor hb(gb);
    if (ha.HashValue() == hb.HashValue())
      TEST_FAILED("Descriptors of grids of different LCC areas have the same hash value");
  }

  {
    NFmiWebMercatorArea a(NFmiPoint(5, 50), NFmiPoint(40, 70));
    NFmiWebMercatorArea b(NFmiPoint(0, 40), NFmiPoint(30, 60));
    const NFmiArea *base = &a;
    if (a.HashValue() == b.HashValue())
      TEST_FAILED("Different web mercator areas have the same hash value");
    if (base->HashValueKludge() != a.HashValue())
      TEST_FAILED("HashValueKludge does not dispatch to NFmiWebMercatorArea");
    if (NFmiGrid(&a, 10, 10).HashValue() == NFmiGrid(&b, 10, 10).HashValue())
      TEST_FAILED("Grids of different web mercator areas have the same hash value");
  }

  // The grid hash was independent of the projection for all areas
  {
    auto a = NFmiAreaFactory::Create("stereographic,20,90,60:6,51.3,49,70.2");
    auto b = NFmiAreaFactory::Create("stereographic,25,90,60:6,51.3,49,70.2");
    if (NFmiGrid(a.get(), 10, 10).HashValue() == NFmiGrid(b.get(), 10, 10).HashValue())
      TEST_FAILED("Grids of different stereographic areas have the same hash value");
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief A rotated latlon area over the date line is created from regular corners
 */
// ----------------------------------------------------------------------

void rotlatlon_pacific()
{
  using NFmiStringTools::Convert;

  const NFmiPoint pole(180, -30);
  const NFmiPoint bl(170, 50);
  const NFmiPoint tr(-170, 70);
  const NFmiPoint mid(180, 60);

  // The expected relative position of 180,60 from the rotated coordinates of the corners
  NFmiPoint r1 = rotate(bl, pole);
  NFmiPoint r2 = rotate(tr, pole);
  NFmiPoint r3 = rotate(mid, pole);
  NFmiPoint expected((r3.X() - r1.X()) / (r2.X() - r1.X()), (r2.Y() - r3.Y()) / (r2.Y() - r1.Y()));

  auto check = [&](const NFmiArea &area, const std::string &name)
  {
    if (area.BottomLeftLatLon().Distance(bl) > 1)
      TEST_FAILED("Bottom left corner of " + name + " should be 170,50, not " +
                  Convert(area.BottomLeftLatLon().X()) + "," +
                  Convert(area.BottomLeftLatLon().Y()));
    NFmiPoint xy = area.ToXY(tr);
    if (std::abs(xy.X() - 1) > 1e-6 || std::abs(xy.Y()) > 1e-6)
      TEST_FAILED("Top right corner of " + name + " should be at 1,0, not at " + Convert(xy.X()) +
                  "," + Convert(xy.Y()));
    // Pacific view of a rotated area is defined in rotated space: points whose rotated
    // longitude is negative must not be shifted by 360 degrees
    xy = area.ToXY(bl);
    if (std::abs(xy.X()) > 1e-6 || std::abs(xy.Y() - 1) > 1e-6)
      TEST_FAILED("Bottom left corner of " + name + " should be at 0,1, not at " + Convert(xy.X()) +
                  "," + Convert(xy.Y()));
    NFmiPoint ll = area.ToLatLon(NFmiPoint(0, 1));
    if (ll.Distance(bl) > 1e-4)
      TEST_FAILED("XY 0,1 of " + name + " should be 170,50, not " + Convert(ll.X()) + "," +
                  Convert(ll.Y()));
    xy = area.ToXY(mid);
    if (std::abs(xy.X() - expected.X()) > 1e-6 || std::abs(xy.Y() - expected.Y()) > 1e-6)
      TEST_FAILED("180,60 should be at " + Convert(expected.X()) + "," + Convert(expected.Y()) +
                  " in " + name + ", not at " + Convert(xy.X()) + "," + Convert(xy.Y()));
  };

  auto area = NFmiAreaFactory::Create("rotlatlon,-30,180:170,50,-170,70");
  check(*area, "the area from the factory");

  auto inverted = NFmiAreaFactory::Create("invrotlatlon,-30,180:" + Convert(r1.X()) + "," +
                                          Convert(r1.Y()) + "," + Convert(r2.X()) + "," +
                                          Convert(r2.Y()));
  check(*inverted, "the area from rotated corners");

  std::unique_ptr<NFmiArea> area2(area->NewArea(bl, tr));
  check(*area2, "the area from NewArea");

  std::unique_ptr<NFmiArea> area3(area->NewArea(bl, tr, false));
  check(*area3, "the area from NewArea without the Pacific fix");

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief An area created from a world coordinate bounding box must not be upside down
 */
// ----------------------------------------------------------------------

void createfrombbox()
{
  using NFmiStringTools::Convert;

  auto str = [](const NFmiPoint &p) { return Convert(p.X()) + "," + Convert(p.Y()); };

  // Equidistant cylindrical: x = R*lon, y = R*lat
  {
    Fmi::SpatialReference crs("+proj=eqc +R=6371220 +units=m +no_defs");
    std::unique_ptr<NFmiArea> area(
        NFmiArea::CreateFromBBox(crs,
                                 NFmiPoint(kRearth * 20 * degree, kRearth * 60 * degree),
                                 NFmiPoint(kRearth * 30 * degree, kRearth * 70 * degree)));
    if (area->BottomLeftLatLon().Distance(NFmiPoint(20, 60)) > 1)
      TEST_FAILED("eqc: bottom left corner should be 20,60, not " + str(area->BottomLeftLatLon()));
    if (area->TopRightLatLon().Distance(NFmiPoint(30, 70)) > 1)
      TEST_FAILED("eqc: top right corner should be 30,70, not " + str(area->TopRightLatLon()));
    if (area->ToLatLon(area->BottomLeft()).Distance(NFmiPoint(20, 60)) > 1)
      TEST_FAILED("eqc: the bottom left XY corner should be 20,60, not " +
                  str(area->ToLatLon(area->BottomLeft())));
    if (area->WorldXYHeight() <= 0)
      TEST_FAILED("eqc: the height of the area should be positive");

    // The first row of a grid is the first row of the coordinate matrix
    NFmiGrid grid(area.get(), 3, 3);
    auto coords = area->CoordinateMatrix(3, 3, false);
    NFmiPoint xy = grid.GridToWorldXY(NFmiPoint(0, 0));
    if (std::abs(xy.X() - coords.x(0, 0)) > 1 || std::abs(xy.Y() - coords.y(0, 0)) > 1)
      TEST_FAILED("eqc: grid point 0,0 is at " + str(xy) + " but the coordinate matrix has " +
                  Convert(coords.x(0, 0)) + "," + Convert(coords.y(0, 0)));
  }

  // Rotated latlon: the world coordinates are R * the rotated coordinates
  {
    const NFmiPoint pole(0, -30);
    Fmi::SpatialReference crs(
        "+proj=ob_tran +o_proj=eqc +o_lon_p=0 +o_lat_p=30 +lon_0=0 +R=6371220 +units=m +no_defs");
    std::unique_ptr<NFmiArea> area(
        NFmiArea::CreateFromBBox(crs,
                                 NFmiPoint(kRearth * -5 * degree, kRearth * -4 * degree),
                                 NFmiPoint(kRearth * 6 * degree, kRearth * 7 * degree)));
    NFmiPoint bl = rotate(area->BottomLeftLatLon(), pole);
    NFmiPoint tr = rotate(area->TopRightLatLon(), pole);
    if (std::abs(bl.X() + 5) > 1e-4 || std::abs(bl.Y() + 4) > 1e-4)
      TEST_FAILED("rotated latlon: bottom left corner should be -5,-4 in rotated coordinates, not " +
                  str(bl));
    if (std::abs(tr.X() - 6) > 1e-4 || std::abs(tr.Y() - 7) > 1e-4)
      TEST_FAILED("rotated latlon: top right corner should be 6,7 in rotated coordinates, not " +
                  str(tr));
    bl = rotate(area->ToLatLon(area->BottomLeft()), pole);
    if (std::abs(bl.X() + 5) > 1e-4 || std::abs(bl.Y() + 4) > 1e-4)
      TEST_FAILED("rotated latlon: the bottom left XY corner should be -5,-4 in rotated "
                  "coordinates, not " +
                  str(bl));
  }

  // Geographic coordinates
  {
    std::unique_ptr<NFmiArea> area(NFmiArea::CreateFromBBox(
        Fmi::SpatialReference("EPSG:4326"), NFmiPoint(20, 60), NFmiPoint(30, 70)));
    if (area->BottomLeftLatLon().Distance(NFmiPoint(20, 60)) > 1)
      TEST_FAILED("EPSG:4326: bottom left corner should be 20,60, not " +
                  str(area->BottomLeftLatLon()));
    if (area->WorldXYHeight() <= 0)
      TEST_FAILED("EPSG:4326: the height of the area should be positive, not " +
                  Convert(area->WorldXYHeight()));
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief A sub area created from an XY rectangle keeps the projection parameters
 */
// ----------------------------------------------------------------------

void createnewarea_rect()
{
  using NFmiStringTools::Convert;

  const NFmiRect rect(0.25, 0.25, 0.75, 0.75);
  const NFmiPoint centre(0.5, 0.5);

  {
    NFmiStereographicArea area(
        NFmiPoint(6, 51.3), NFmiPoint(49, 70.2), 20, NFmiPoint(0, 0), NFmiPoint(1, 1), 90, 90);
    std::unique_ptr<NFmiArea> sub(area.CreateNewArea(rect));
    const auto &stereo = dynamic_cast<const NFmiStereographicArea &>(*sub);
    if (stereo.TrueLatitude() != 90)
      TEST_FAILED("The true latitude of a stereographic sub area should be 90, not " +
                  Convert(stereo.TrueLatitude()));
    if (stereo.CentralLatitude() != 90 || stereo.CentralLongitude() != 20)
      TEST_FAILED("The centre of a stereographic sub area should be 20,90");
    // The world coordinates of the sub area are those of the original area
    NFmiPoint expected = area.XYToWorldXY(rect.BottomLeft());
    NFmiPoint xy = sub->XYToWorldXY(sub->BottomLeft());
    if (expected.Distance(xy) > 1)
      TEST_FAILED("The bottom left world coordinate of a stereographic sub area should be " +
                  Convert(expected.X()) + "," + Convert(expected.Y()) + ", not " +
                  Convert(xy.X()) + "," + Convert(xy.Y()));
  }

  {
    NFmiLambertEqualArea area(
        NFmiPoint(6, 51.3), NFmiPoint(49, 70.2), 20, NFmiPoint(0, 0), NFmiPoint(1, 1), 90, 90);
    std::unique_ptr<NFmiArea> sub(area.CreateNewArea(rect));
    const auto &lambert = dynamic_cast<const NFmiLambertEqualArea &>(*sub);
    if (lambert.CentralLatitude() != 90)
      TEST_FAILED("The central latitude of a lambert equal area sub area should be 90, not " +
                  Convert(lambert.CentralLatitude()));
    // The same projection means the same place for the centre of both areas
    NFmiPoint expected = area.ToLatLon(centre);
    NFmiPoint latlon = sub->ToLatLon(centre);
    if (std::abs(expected.X() - latlon.X()) > 1e-6 || std::abs(expected.Y() - latlon.Y()) > 1e-6)
      TEST_FAILED("The centre of a lambert equal area sub area should be " +
                  Convert(expected.X()) + "," + Convert(expected.Y()) + ", not " +
                  Convert(latlon.X()) + "," + Convert(latlon.Y()));
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// A stereographic projection which is not centred at the north pole used to get an area
// whose every coordinate is 32700. The expected corners are from PROJ:
// echo -500000 -500000 | proj -I -f %.5f +proj=stere ...

void createfrombbox_stereographic()
{
  using NFmiStringTools::Convert;

  struct Case
  {
    const char *proj;
    double lon1, lat1, lon2, lat2;  // bottom left and top right corners
  };

  const Case cases[] = {
      // oblique: PROJ ignores lat_ts, the scale is true at the centre
      {"+proj=stere +lat_0=60 +lon_0=25 +R=6371220 +units=m +no_defs",
       17.11190, 55.24424, 35.33136, 64.13528},
      {"+proj=stere +lat_0=60 +lat_ts=60 +lon_0=25 +R=6371220 +units=m +no_defs",
       17.11190, 55.24424, 35.33136, 64.13528},
      // south pole
      {"+proj=stere +lat_0=-90 +lat_ts=-71 +lon_0=0 +R=6371220 +units=m +no_defs",
       -135, -83.47006, 45, -83.47006},
      {"+proj=stere +lat_0=-90 +lon_0=0 +R=6371220 +units=m +no_defs",
       -135, -83.64757, 45, -83.64757},
      // north pole, as before
      {"+proj=stere +lat_0=90 +lat_ts=60 +lon_0=20 +R=6371220 +units=m +no_defs",
       -25, 83.19252, 155, 83.19252},
      // laea without lat_0 is centred at the equator as in PROJ
      {"+proj=laea +lon_0=20 +R=6371220 +units=m +no_defs", 15.49198, -4.49413, 24.50802, 4.49413},
      // an ellipsoid given with a and rf is not the legacy sphere
      {"+proj=laea +lat_0=60 +lon_0=20 +a=6378137 +rf=298.257223563 +units=m +no_defs",
       12.12542, 55.24539, 30.30651, 64.13402},
      // gnomonic areas are built from the bbox directly
      {"+proj=gnom +lat_0=90 +lon_0=20 +R=6371220 +units=m +no_defs",
       -25, 83.66697, 155, 83.66697},
      {"+proj=gnom +lat_0=60 +lon_0=25 +R=6371220 +units=m +no_defs",
       17.13302, 55.25946, 35.29533, 64.12391}};

  for (const auto &c : cases)
  {
    std::unique_ptr<NFmiArea> area(NFmiArea::CreateFromBBox(
        Fmi::SpatialReference(c.proj), NFmiPoint(-500000, -500000), NFmiPoint(500000, 500000)));

    NFmiPoint bl = area->WorldXYToLatLon(NFmiPoint(-500000, -500000));
    NFmiPoint tr = area->WorldXYToLatLon(NFmiPoint(500000, 500000));
    if (std::abs(bl.X() - c.lon1) > 1e-4 || std::abs(bl.Y() - c.lat1) > 1e-4 ||
        std::abs(tr.X() - c.lon2) > 1e-4 || std::abs(tr.Y() - c.lat2) > 1e-4)
      TEST_FAILED(std::string(c.proj) + ": the corners should be " + Convert(c.lon1) + "," +
                  Convert(c.lat1) + " and " + Convert(c.lon2) + "," + Convert(c.lat2) + ", not " +
                  Convert(bl.X()) + "," + Convert(bl.Y()) + " and " + Convert(tr.X()) + "," +
                  Convert(tr.Y()));

    // and back
    NFmiPoint xy = area->LatLonToWorldXY(NFmiPoint(c.lon1, c.lat1));
    if (std::abs(xy.X() + 500000) > 10 || std::abs(xy.Y() + 500000) > 10)
      TEST_FAILED(std::string(c.proj) + ": the bottom left corner should be at -500000,-500000," +
                  " not " + Convert(xy.X()) + "," + Convert(xy.Y()));
    NFmiPoint centre = area->ToXY(area->WorldXYToLatLon(NFmiPoint(0, 0)));
    if (std::abs(centre.X() - 0.5) > 1e-6 || std::abs(centre.Y() - 0.5) > 1e-6)
      TEST_FAILED(std::string(c.proj) + ": the centre should be at 0.5,0.5, not " +
                  Convert(centre.X()) + "," + Convert(centre.Y()));
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// The cone angle is not periodic, so the longitude difference from the central meridian
// must be taken the short way around

void lcc_dateline()
{
  using NFmiStringTools::Convert;

  // Alaska: central meridian 150W, the area continues west of the date line
  NFmiLambertConformalConicArea area(NFmiPoint(-170, 50), NFmiPoint(-130, 70), -150, 60, 60, 60);

  NFmiPoint xy1 = area.LatLonToWorldXY(NFmiPoint(-190, 60));
  NFmiPoint xy2 = area.LatLonToWorldXY(NFmiPoint(170, 60));
  if (std::abs(xy1.X() - xy2.X()) > 1e-3 || std::abs(xy1.Y() - xy2.Y()) > 1e-3)
    TEST_FAILED("170E and 190W are the same point, got world coordinates " + Convert(xy2.X()) +
                "," + Convert(xy2.Y()) + " and " + Convert(xy1.X()) + "," + Convert(xy1.Y()));

  // 170E is 40 degrees west of the central meridian just as 110W is 40 degrees east of it
  NFmiPoint xy3 = area.LatLonToWorldXY(NFmiPoint(-110, 60));
  if (std::abs(xy2.X() + xy3.X()) > 1e-3 || std::abs(xy2.Y() - xy3.Y()) > 1e-3)
    TEST_FAILED("170E and 110W should be mirror images, got world coordinates " +
                Convert(xy2.X()) + "," + Convert(xy2.Y()) + " and " + Convert(xy3.X()) + "," +
                Convert(xy3.Y()));

  // The same with a central meridian east of the date line
  NFmiLambertConformalConicArea area2(NFmiPoint(150, 50), NFmiPoint(190, 70), 170, 60, 60, 60);
  xy1 = area2.LatLonToWorldXY(NFmiPoint(190, 60));
  xy2 = area2.LatLonToWorldXY(NFmiPoint(-170, 60));
  if (std::abs(xy1.X() - xy2.X()) > 1e-3 || std::abs(xy1.Y() - xy2.Y()) > 1e-3)
    TEST_FAILED("170W and 190E are the same point, got world coordinates " + Convert(xy2.X()) +
                "," + Convert(xy2.Y()) + " and " + Convert(xy1.X()) + "," + Convert(xy1.Y()));

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Projected areas created from a bounding box must be stored as they have always been
 *
 * The expected values have been produced with the code preceding the upside down fix for
 * latlon areas. Querydata converted from GRIB is compared with older querydata, hence the
 * corners written to the file and the area read back from them must not change.
 */
// ----------------------------------------------------------------------

void createfrombbox_stored_corners()
{
  using NFmiStringTools::Convert;

  struct Case
  {
    const char *name;
    const char *proj;
    double x, y, width, height;  // the bounding box in world coordinates
    const char *classname;
    const char *corner1;  // the corners as written to querydata
    const char *corner2;
    double left, top, right, bottom;  // the world rectangle of the area read from querydata
  };

  // clang-format off
  const Case cases[] = {
      // gribtoqd: lambert, CAPE-JKG_height_0_lcc_889_949_0_000.grib2
      {"lcc",
       "+type=crs +proj=lcc +lon_0=15 +lat_0=0 +lat_1=63 +lat_2=63 +R=6371220 +units=m +no_defs",
       -1021894.9635632159, 7194435.9362338055, 2220000, 2370000,
       "kNFmiLambertConformalConicArea", "-15.2465 71.8774", "32.1701 51.4312",
       -1021894.9801, 7194435.9663, 1198105.0547, 9564438.7158},
      // gribtoqd: polar_stereographic
      {"stere",
       "+proj=stere +lat_0=90 +lat_ts=60 +lon_0=20 +R=6371220 +units=m +no_defs",
       -1389917.1951263982, -3873490.7759337248, 2220000, 2370000,
       "kNFmiStereographicArea", "0.260589 51.8135", "48.9033 73.5603",
       -1389918.8432, -3873495.3688, 830083.1421, -1503488.3425},
      {"aeqd",
       "+proj=aeqd +lat_0=60 +lon_0=20 +R=6371220 +units=m +no_defs",
       -1000000, -1000000, 2000000, 2500000,
       "NFmiEquiDistArea", "5.96087 50.0802", "49.0398 71.3948",
       -999999.5533, -999997.2600, 1000001.8143, 1499997.3322},
      // gribtoqd: lambert_azimuthal_equal_area
      {"laea",
       "+proj=laea +lat_0=60 +lon_0=20 +R=6371220 +units=m +no_defs",
       -1000000, -1000000, 2000000, 2500000,
       "kNFmiLambertEqualArea", "5.93834 50.0583", "49.1887 71.4217",
       -999999.2200, -999995.9031, 1000002.1751, 1499995.4298},
      // gribtoqd: mercator
      {"merc",
       "+proj=merc +R=6371220 +units=m +no_defs",
       1000000, 6000000, 2000000, 2500000,
       "NFmiMercatorArea", "8.99291 60.4881", "26.9787 47.3933",
       1000000.4981, 5999994.6236, 2999998.1582, 8499990.8897},
      {"ykj",
       "+proj=tmerc +lat_0=0 +lon_0=27 +k=1 +x_0=3500000 +y_0=0 +ellps=intl "
       "+towgs84=-96.0617,-82.4278,-121.7535,4.80107,0.34543,-1.37646,1.4964 +units=m +no_defs",
       3100000, 6600000, 600000, 1100000,
       "NFmiYKJArea", "19.9664 59.3234", "32.0739 69.3055",
       3100000.0000, 6600000.0000, 3700000.0000, 7700000.0000},
      // gribtoqd: albers
      {"aea",
       "+proj=aea +lat_1=50 +lat_2=70 +lat_0=60 +lon_0=20 +R=6371220 +units=m +no_defs",
       -1000000, -1000000, 2000000, 2500000,
       "kNFmiGdalArea", "-8.89574 71.4152", "34.1428 50.1479",
       -1000001.3075, -1000005.1456, 999999.8373, 1499997.1346},
      {"lcc wgs84",
       "+proj=lcc +lat_1=63 +lat_2=63 +lat_0=63 +lon_0=15 +ellps=WGS84 +units=m +no_defs",
       -1000000, -1000000, 2000000, 2500000,
       "kNFmiGdalArea", "-18.2495 74.0005", "29.8316 53.0284",
       -999998.1704, -999997.3642, 1000000.3919, 1500002.6290},
      {"stere wgs84",
       "+proj=stere +lat_0=90 +lat_ts=60 +lon_0=20 +ellps=WGS84 +units=m +no_defs",
       -1389917.1951263982, -3873490.7759337248, 2220000, 2370000,
       "kNFmiGdalArea", "-22.7521 70.5353", "32.0955 53.2519",
       -1389916.8694, -3873495.2711, 830087.2329, -1503493.0419}};
  // clang-format on

  for (const auto &c : cases)
  {
    const std::string name = c.name;
    std::unique_ptr<NFmiArea> area(
        NFmiArea::CreateFromBBox(Fmi::SpatialReference(c.proj),
                                 NFmiPoint(c.x, c.y),
                                 NFmiPoint(c.x + c.width, c.y + c.height)));

    if (area->ClassName() != std::string(c.classname))
      TEST_FAILED(name + ": expected class " + c.classname + ", not " + area->ClassName());

    // The area itself is not upside down
    if (area->BottomLeftLatLon().Y() >= area->TopLeftLatLon().Y())
      TEST_FAILED(name + ": the bottom left corner is north of the top left corner");
    NFmiRect rect = area->WorldRect();
    if (std::abs(rect.Left() - c.x) > 1e-3 || std::abs(rect.Top() - c.y) > 1e-3 ||
        std::abs(rect.Width() - c.width) > 1e-3 || std::abs(rect.Height() - c.height) > 1e-3)
      TEST_FAILED(name + ": the world rectangle is not the given bounding box");

    // The corners written to querydata are on the third and fourth lines
    std::stringstream file;
    area->Write(file);
    std::istringstream input(file.str());
    std::string line, corner1, corner2;
    std::getline(input, line);
    std::getline(input, line);
    std::getline(input, corner1);
    std::getline(input, corner2);
    if (corner1 != c.corner1 || corner2 != c.corner2)
      TEST_FAILED(name + ": the stored corners should be '" + c.corner1 + "' and '" + c.corner2 +
                  "', not '" + corner1 + "' and '" + corner2 + "'");

    // The area read from querydata is calculated from the rounded corners
    std::unique_ptr<NFmiArea> area2(area->Clone());
    area2->Read(file);
    rect = area2->WorldRect();
    if (std::abs(rect.Left() - c.left) > 0.01 || std::abs(rect.Top() - c.top) > 0.01 ||
        std::abs(rect.Right() - c.right) > 0.01 || std::abs(rect.Bottom() - c.bottom) > 0.01)
      TEST_FAILED(name + ": the world rectangle read back should be " + Convert(c.left) + "," +
                  Convert(c.top) + "," + Convert(c.right) + "," + Convert(c.bottom) + ", not " +
                  Convert(rect.Left()) + "," + Convert(rect.Top()) + "," + Convert(rect.Right()) +
                  "," + Convert(rect.Bottom()));
  }

  // A transverse mercator area prints its corners as they were given
  {
    std::unique_ptr<NFmiArea> area(NFmiArea::CreateFromBBox(Fmi::SpatialReference("EPSG:3067"),
                                                            NFmiPoint(100000, 6600000),
                                                            NFmiPoint(700000, 7700000)));
    const std::string expected = "tmerc,27,0.9996,500000,0,6378137,298.257223563:19.95804559822";
    if (area->AreaStr().compare(0, expected.size(), expected) != 0)
      TEST_FAILED("tmerc: AreaStr should begin with " + expected + ", not be " + area->AreaStr());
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
    TEST(hashvalues);
    TEST(rotlatlon_pacific);
    TEST(createfrombbox);
    TEST(createfrombbox_stored_corners);
    TEST(createnewarea_rect);
    TEST(createfrombbox_stereographic);
    TEST(lcc_dateline);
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
