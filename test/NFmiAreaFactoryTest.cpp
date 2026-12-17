// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiAreaFactory
 */
// ======================================================================

#include "NFmiArea.h"
#include "NFmiAreaFactory.h"
#include "NFmiEquidistArea.h"
#include "NFmiGdalArea.h"
#include "NFmiGnomonicArea.h"
#include "NFmiLatLonArea.h"
#include "NFmiMercatorArea.h"
#include "NFmiOrthographicArea.h"
#include "NFmiPoint.h"
#include "NFmiRotatedLatLonArea.h"
#include "NFmiSaveBaseFactory.h"
#include "NFmiStereographicArea.h"
#include "NFmiTransverseMercatorArea.h"
#include "NFmiYKJArea.h"
#include <fmt/format.h>
#include <macgyver/Exception.h>
#include "NFmiLambertConformalConicArea.h"
#include <regression/tframe.h>
#include <cmath>
#include <initializer_list>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

//! Protection against conflicts with global functions
namespace NFmiAreaFactoryTest
{
// ----------------------------------------------------------------------
/*!
 * \brief Test NFmiAreaFactory::Create() for latlon projections
 */
// ----------------------------------------------------------------------

void create_latlon()
{
  {
    const std::string def = "latlon:10,20,30,40";
    NFmiLatLonArea expected(NFmiPoint(10, 20), NFmiPoint(30, 40));
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    const std::string def = "latlon:10,20,30,40:2,3";
    NFmiLatLonArea expected(NFmiPoint(10, 20), NFmiPoint(30, 40), NFmiPoint(0, 0), NFmiPoint(2, 3));
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    const std::string def = "latlon:10,20,30,40:0,1,2,3";
    NFmiLatLonArea expected(NFmiPoint(10, 20), NFmiPoint(30, 40), NFmiPoint(0, 1), NFmiPoint(2, 3));
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test NFmiAreaFactory::Create() for rotlatlon projections
 */
// ----------------------------------------------------------------------

void create_rotlatlon()
{
  std::shared_ptr<NFmiArea> area;

  {
    const std::string def = "rotlatlon:10,20,30,40";
    NFmiRotatedLatLonArea expected(NFmiPoint(10, 20), NFmiPoint(30, 40), NFmiPoint(0, -90));
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    const std::string def = "rotlatlon,-30:10,20,30,40";
    NFmiRotatedLatLonArea expected(NFmiPoint(10, 20), NFmiPoint(30, 40), NFmiPoint(0, -30));
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    const std::string def = "rotlatlon,-50,30:10,20,30,40";
    NFmiRotatedLatLonArea expected(NFmiPoint(10, 20), NFmiPoint(30, 40), NFmiPoint(30, -50));
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test NFmiAreaFactory::Create() for ykj projections
 */
// ----------------------------------------------------------------------

void create_ykj()
{
  std::shared_ptr<NFmiArea> area;

  {
    const std::string def = "ykj:10,20,30,40";
    NFmiYKJArea expected(NFmiPoint(10, 20), NFmiPoint(30, 40));
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test NFmiAreaFactory::Create() for mercator projections
 */
// ----------------------------------------------------------------------

void create_mercator()
{
  std::shared_ptr<NFmiArea> area;

  {
    const std::string def = "mercator:10,20,30,40";
    NFmiMercatorArea expected(NFmiPoint(10, 20), NFmiPoint(30, 40));
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test NFmiAreaFactory::Create() for stereographic projections
 */
// ----------------------------------------------------------------------

void create_stereographic()
{
  std::shared_ptr<NFmiArea> area;

  {
    const std::string def = "stereographic:10,20,30,40";
    NFmiStereographicArea expected(
        NFmiPoint(10, 20), NFmiPoint(30, 40), 0, NFmiPoint(0, 0), NFmiPoint(1, 1), 90, 60);
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    const std::string def = "stereographic,20:10,20,30,40";
    NFmiStereographicArea expected(
        NFmiPoint(10, 20), NFmiPoint(30, 40), 20, NFmiPoint(0, 0), NFmiPoint(1, 1), 90, 60);
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    const std::string def = "stereographic,20,90,50:10,20,30,40";
    NFmiStereographicArea expected(
        NFmiPoint(10, 20), NFmiPoint(30, 40), 20, NFmiPoint(0, 0), NFmiPoint(1, 1), 90, 50);
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test oblique and south polar stereographic projections against PROJ
 *
 * The expected coordinates are from cs2cs for the PROJ definition of the area. The
 * true latitude of an oblique projection does not change its scale, and the true
 * latitude of a south polar projection is measured from the south pole.
 */
// ----------------------------------------------------------------------

void oblique_stereographic()
{
  struct Case
  {
    std::string def;
    double lon;
    double lat;
    double x;
    double y;
  };

  // clang-format off
  const std::vector<Case> cases = {
      {"stereographic,-90,60,60:-9.09870633,51.3,49,72.64208408", -9.09870633, 51.3, 4559686.9981, 2249568.0293},
      {"stereographic,-90,60,60:-9.09870633,51.3,49,72.64208408", -120, 50, -2109099.0457, -650122.2037},
      {"stereographic,-90,60:-120,50,-60,70", -60, 70, 1110703.4966, 1385577.5317},
      {"stereographic,0,-90,-60:-45,-60,135,-60", 0, -60, 0, 3185610},
      {"stereographic,0,-90,-60:-45,-60,135,-60", 90, -70, 2096326.5010, 0},
      {"stereographic,0,-90,-60:-45,-60,135,-60", -135, -50, -3059785.7936, -3059785.7936},
      {"stereographic,20,90,60:10,50,40,70", 20, 60, 0, -3185610}};
  // clang-format on

  for (const auto& c : cases)
  {
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(c.def));

    const auto bl = area->BottomLeftLatLon();
    const auto tr = area->TopRightLatLon();
    if (bl.X() == kFloatMissing || bl.Y() == kFloatMissing || tr.X() == kFloatMissing ||
        tr.Y() == kFloatMissing)
      TEST_FAILED("The corners of " + c.def + " are missing");

    const auto xy = area->LatLonToWorldXY(NFmiPoint(c.lon, c.lat));
    if (std::abs(xy.X() - c.x) > 0.01 || std::abs(xy.Y() - c.y) > 0.01)
      TEST_FAILED(fmt::format("{}: {},{} should project to {},{}, not to {},{}",
                              c.def,
                              c.lon,
                              c.lat,
                              c.x,
                              c.y,
                              xy.X(),
                              xy.Y()));

    const auto latlon = area->WorldXYToLatLon(NFmiPoint(c.x, c.y));
    if (std::abs(latlon.Y() - c.lat) > 1e-7 ||
        (std::abs(c.lat) < 90 && std::abs(latlon.X() - c.lon) > 1e-7))
      TEST_FAILED(fmt::format("{}: {},{} should be at {},{}, not at {},{}",
                              c.def,
                              c.x,
                              c.y,
                              c.lon,
                              c.lat,
                              latlon.X(),
                              latlon.Y()));
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test rotated latlon conversions against PROJ
 *
 * The expected coordinates are from cs2cs for the rotation +proj=ob_tran
 * +o_proj=longlat +o_lat_p=30 +o_lon_p=0 +lon_0=0 of the southern pole 0,-30.
 */
// ----------------------------------------------------------------------

void rotated_latlon_accuracy()
{
  NFmiRotatedLatLonArea area(NFmiPoint(-30, -25),
                             NFmiPoint(40, 25),
                             NFmiPoint(0, -30),
                             NFmiPoint(0, 0),
                             NFmiPoint(1, 1),
                             true);

  struct Case
  {
    double rlon;
    double rlat;
    double lon;
    double lat;
  };

  const std::vector<Case> cases = {{-2.5, -25, -2.764425757, 34.947764979},
                                   {0, -25, 0, 35},
                                   {-2.5, 25, -24.505462512, 84.530850152},
                                   {40, 25, 91.854464133, 54.347434766},
                                   {-0.0001, 0, -0.0002, 60},
                                   {12.235746504, 2.120633306, 24.9, 59.8}};

  for (const auto& c : cases)
  {
    const auto latlon = area.ToRegLatLon(NFmiPoint(c.rlon, c.rlat));
    if (std::abs(latlon.X() - c.lon) > 1e-8 || std::abs(latlon.Y() - c.lat) > 1e-8)
      TEST_FAILED(fmt::format("Rotated {},{} should be at {},{}, not at {:.9f},{:.9f}",
                              c.rlon,
                              c.rlat,
                              c.lon,
                              c.lat,
                              latlon.X(),
                              latlon.Y()));

    const auto rotated = area.ToRotLatLon(NFmiPoint(c.lon, c.lat));
    if (std::abs(rotated.X() - c.rlon) > 1e-8 || std::abs(rotated.Y() - c.rlat) > 1e-8)
      TEST_FAILED(fmt::format("{},{} should be rotated to {},{}, not to {:.9f},{:.9f}",
                              c.lon,
                              c.lat,
                              c.rlon,
                              c.rlat,
                              rotated.X(),
                              rotated.Y()));
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test NFmiAreaFactory::Create() for gnomonic projections
 */
// ----------------------------------------------------------------------

void create_gnomonic()
{
  std::shared_ptr<NFmiArea> area;

  {
    const std::string def = "gnomonic:10,20,30,40";
    NFmiGnomonicArea expected(
        NFmiPoint(10, 20), NFmiPoint(30, 40), 0, NFmiPoint(0, 0), NFmiPoint(1, 1), 90, 60);
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    const std::string def = "gnomonic,20:10,20,30,40";
    NFmiGnomonicArea expected(
        NFmiPoint(10, 20), NFmiPoint(30, 40), 20, NFmiPoint(0, 0), NFmiPoint(1, 1), 90, 60);
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    const std::string def = "gnomonic,20,90,50:10,20,30,40";
    NFmiGnomonicArea expected(
        NFmiPoint(10, 20), NFmiPoint(30, 40), 20, NFmiPoint(0, 0), NFmiPoint(1, 1), 90, 50);
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test NFmiAreaFactory::Create() for a centred orthographic area
 */
// ----------------------------------------------------------------------

void create_orthographic_centered()
{
  const std::string def = "orthographic:25,60,1:400,400";
  std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
  if (!area)
    TEST_FAILED("Failed to create " + def + ": null area");
  NFmiPoint center = area->ToLatLon(area->XYArea().Center());
  if (std::abs(center.X() - 25) > 0.01 || std::abs(center.Y() - 60) > 0.01)
    TEST_FAILED("The centre of " + def + " should be 25,60, got " + std::to_string(center.X()) +
                "," + std::to_string(center.Y()));
  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test NFmiAreaFactory::Create() for equidist projections
 */
// ----------------------------------------------------------------------

void create_equidist()
{
  std::shared_ptr<NFmiArea> area;

  {
    const std::string def = "equidist:10,20,30,40";
    NFmiEquidistArea expected(
        NFmiPoint(10, 20), NFmiPoint(30, 40), 0, NFmiPoint(0, 0), NFmiPoint(1, 1), 90);
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    const std::string def = "equidist,20:10,20,30,40";
    NFmiEquidistArea expected(
        NFmiPoint(10, 20), NFmiPoint(30, 40), 20, NFmiPoint(0, 0), NFmiPoint(1, 1), 90);
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    const std::string def = "equidist,20,70:10,20,30,40";
    NFmiEquidistArea expected(
        NFmiPoint(10, 20), NFmiPoint(30, 40), 20, NFmiPoint(0, 0), NFmiPoint(1, 1), 70);
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test NFmiAreaFactory::Create() for Gdal projections
 */
// ----------------------------------------------------------------------
/*!
 * \brief Test NFmiAreaFactory::Create() for legacy tmerc projections
 *
 * The legacy form is what NFmiTransverseMercatorArea::AreaStr() writes, so
 * the string must round trip back to an identical area.
 */
// ----------------------------------------------------------------------

void create_tmerc()
{
  const NFmiPoint bl(21, 60), tr(30, 66);

  {
    const std::string def = "tmerc,27,0.9996,500000,0,6378137,298.257223563:21,60,30,66";
    NFmiTransverseMercatorArea expected(bl, tr, 27, 0.9996, 500000, 0, 6378137, 298.257223563);
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    // Omitted parameters default to TM35FIN / EPSG:3067
    const std::string def = "tmerc:21,60,30,66";
    NFmiTransverseMercatorArea expected(bl, tr);
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    // AreaStr() round trip, including the full precision ellipsoid parameters
    NFmiTransverseMercatorArea expected(bl, tr, 27, 0.9996, 500000, 0, 6378137, 298.257223563);
    const std::string def = expected.AreaStr();
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to round trip AreaStr " + def);
    if (area->AreaStr() != def)
      TEST_FAILED("AreaStr changed in round trip: " + def + " -> " + area->AreaStr());
  }

  // Invalid ellipsoid and scale parameters must be rejected
  for (const std::string def : {"tmerc,27,0,500000,0,6378137,298.257223563:21,60,30,66",
                                "tmerc,27,0.9996,500000,0,0,298.257223563:21,60,30,66",
                                "tmerc,27,0.9996,500000,0,6378137,0:21,60,30,66",
                                "tmerc,27,0.9996,500000,0,6378137,nan:21,60,30,66"})
  {
    bool thrown = false;
    try
    {
      std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    }
    catch (...)
    {
      thrown = true;
    }
    if (!thrown)
      TEST_FAILED("Invalid tmerc parameters were accepted: " + def);
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void create_gdal()
{
  std::shared_ptr<NFmiArea> area;

  {
    const std::string def = "EPSG:2393|10,20,30,40";
    NFmiGdalArea expected("WGS84", "EPSG:2393", NFmiPoint(10, 20), NFmiPoint(30, 40));
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    const std::string def = "WGS84:EPSG:2393|10,20,30,40";
    NFmiGdalArea expected("WGS84", "EPSG:2393", NFmiPoint(10, 20), NFmiPoint(30, 40));
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    const std::string def = "FMI:EPSG:2393|10,20,30,40";
    NFmiGdalArea expected("FMI", "EPSG:2393", NFmiPoint(10, 20), NFmiPoint(30, 40));
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void create_desired_resolution()
{
  std::shared_ptr<NFmiArea> area;

  {
    NFmiLatLonArea expected(
        NFmiPoint(10, 20), NFmiPoint(30, 40), NFmiPoint(0, 0), NFmiPoint(222, 222));

    const std::string def = "latlon:10,20,30,40:10,10km";

    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));

    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  {
    NFmiLatLonArea expected(
        NFmiPoint(10, 20), NFmiPoint(30, 40), NFmiPoint(0, 0), NFmiPoint(222, 222));

    const std::string def = "latlon:10,20,30,40:10000x10000m";

    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));

    if (!(expected == *area))
      TEST_FAILED("Failed to create " + def);
  }

  TEST_PASSED();
}

void create_latvia_stereographic_proj()
{
  const NFmiPoint BottomLeftLatLon(10, 20), TopRightLatLon(30, 40), TopLeftXY(0, 0),
      BottomRightXY(1, 1);
  // Latvia stereographic projection
  const std::string def = "+lat_0=90 +proj=stere +lat_ts=60 +ellps=bessel +lon_0=14";
  NFmiStereographicArea expected(
      BottomLeftLatLon, TopRightLatLon, 14, TopLeftXY, BottomRightXY, 90, 60);
  std::shared_ptr<NFmiArea> area =
      NFmiAreaFactory::CreateProj(def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
  if (!(expected == *area))
    TEST_FAILED("Failed to create " + def);

  TEST_PASSED();
}

void create_FMI_stereographic_proj()
{
  const NFmiPoint BottomLeftLatLon(10, 20), TopRightLatLon(30, 40), TopLeftXY(0, 0),
      BottomRightXY(1, 1);
  // Latvia stereographic projection
  const std::string def =
      "+proj=stere +lat_0=90 +lon_0=20 +lat_ts=60 +a=6371288 +x_0=124657.602609 "
      "+y_0=3252402.178534 +units=m";
  NFmiStereographicArea expected(
      BottomLeftLatLon, TopRightLatLon, 20, TopLeftXY, BottomRightXY, 90, 60);
  std::shared_ptr<NFmiArea> area =
      NFmiAreaFactory::CreateProj(def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
  if (!(expected == *area))
    TEST_FAILED("Failed to create " + def);

  TEST_PASSED();
}

void create_orthographic_proj()
{
  const NFmiPoint BottomLeftLatLon(10, 20), TopRightLatLon(30, 40), TopLeftXY(0, 0),
      BottomRightXY(1, 1);
  const std::string def = "+proj=ortho +lat_0=90N +lat_ts=60 +x_0=580886.31 +y_0=3595677.92";
  NFmiOrthographicArea expected(BottomLeftLatLon, TopRightLatLon, 0, TopLeftXY, BottomRightXY);

  std::shared_ptr<NFmiArea> area =
      NFmiAreaFactory::CreateProj(def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
  if (!(expected == *area))
    TEST_FAILED("Failed to create " + def);

  TEST_PASSED();
}

void create_gnomonic_proj()
{
  const NFmiPoint BottomLeftLatLon(10, 20), TopRightLatLon(30, 40), TopLeftXY(0, 0),
      BottomRightXY(1, 1);
  const std::string def =
      "+proj=gnom +lon_0=28E +lat_0=90N +lat_ts=60 +x_0=580886.31 +y_0=3595677.92";
  NFmiGnomonicArea expected(BottomLeftLatLon, TopRightLatLon, 28, TopLeftXY, BottomRightXY, 90, 60);

  std::shared_ptr<NFmiArea> area =
      NFmiAreaFactory::CreateProj(def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
  if (!(expected == *area))
    TEST_FAILED("Failed to create " + def);

  TEST_PASSED();
}

void create_latvia_equidist_proj()
{
  const NFmiPoint BottomLeftLatLon(10, 20), TopRightLatLon(30, 40), TopLeftXY(0, 0),
      BottomRightXY(1, 1);
  const std::string def = "+proj=aeqd +lon_0=23.9897 +lat_0=56.9143 +ellps=sphere +a=6371000";
  NFmiEquidistArea expected(
      BottomLeftLatLon, TopRightLatLon, 23.9897, TopLeftXY, BottomRightXY, 56.9143);

  std::shared_ptr<NFmiArea> area =
      NFmiAreaFactory::CreateProj(def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
  if (!(expected == *area))
    TEST_FAILED("Failed to create " + def);

  TEST_PASSED();
}

void create_latlon_proj()
{
  const NFmiPoint BottomLeftLatLon(10, 20), TopRightLatLon(30, 40), TopLeftXY(0, 0),
      BottomRightXY(1, 1);
  const std::string def = "+proj=latlon  +lon_0=22E";
  NFmiLatLonArea expected(BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);

  std::shared_ptr<NFmiArea> area =
      NFmiAreaFactory::CreateProj(def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
  if (!(expected == *area))
    TEST_FAILED("Failed to create " + def);

  TEST_PASSED();
}

void create_mercator_proj()
{
  const NFmiPoint BottomLeftLatLon(10, 20), TopRightLatLon(30, 40), TopLeftXY(0, 0),
      BottomRightXY(1, 1);
  const std::string def = "+proj=merc";
  NFmiMercatorArea expected(BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);

  std::shared_ptr<NFmiArea> area =
      NFmiAreaFactory::CreateProj(def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
  if (!(expected == *area))
    TEST_FAILED("Failed to create " + def);

  TEST_PASSED();
}

void create_ykj_proj()
{
  const NFmiPoint BottomLeftLatLon(10, 20), TopRightLatLon(30, 40), TopLeftXY(0, 0),
      BottomRightXY(1, 1);
  // YKJ / EPSG:2393 is transverse mercator on the International 1924 ellipsoid. It is now
  // detected and built as a native NFmiTransverseMercatorArea (no NFmiYKJArea/KKJ dependency,
  // no +towgs84 datum shift).
  const std::string def =
      "+proj=tmerc +lat_0=0 +lon_0=27 +k=1 +x_0=3500000 +y_0=0 +ellps=intl +units=m +no_defs";
  NFmiTransverseMercatorArea expected(BottomLeftLatLon,
                                      TopRightLatLon,
                                      27.0,
                                      1.0,
                                      3500000.0,
                                      0.0,
                                      6378388.0,
                                      297.0,
                                      TopLeftXY,
                                      BottomRightXY);

  std::shared_ptr<NFmiArea> area =
      NFmiAreaFactory::CreateProj(def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
  if (area->ClassId() != kNFmiTransverseMercatorArea)
    TEST_FAILED("YKJ tmerc string should yield a native NFmiTransverseMercatorArea");
  if (!(expected == *area))
    TEST_FAILED("Failed to create " + def);

  TEST_PASSED();
}

void create_tm35fin_proj()
{
  const NFmiPoint BottomLeftLatLon(19, 59), TopRightLatLon(32, 71), TopLeftXY(0, 0),
      BottomRightXY(1, 1);
  // ETRS-TM35FIN / EPSG:3067 as an explicit transverse mercator string.
  const std::string def =
      "+proj=tmerc +lat_0=0 +lon_0=27 +k=0.9996 +x_0=500000 +y_0=0 +ellps=GRS80 +units=m +no_defs";

  std::shared_ptr<NFmiArea> area =
      NFmiAreaFactory::CreateProj(def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
  if (area->ClassId() != kNFmiTransverseMercatorArea)
    TEST_FAILED("tmerc TM35FIN string should yield a native NFmiTransverseMercatorArea");

  // A point on the central meridian must project to easting 500000.
  NFmiPoint wxy = area->LatLonToWorldXY(NFmiPoint(27, 65));
  if (std::fabs(wxy.X() - 500000.0) > 1e-3)
    TEST_FAILED("Central meridian easting should be 500000");

  TEST_PASSED();
}

void create_utm_proj()
{
  const NFmiPoint BottomLeftLatLon(19, 59), TopRightLatLon(32, 71), TopLeftXY(0, 0),
      BottomRightXY(1, 1);
  // PROJ exports EPSG:3067 as UTM zone 35; the factory must accept that form too.
  const std::string def = "+proj=utm +zone=35 +ellps=WGS84 +units=m +no_defs";

  std::shared_ptr<NFmiArea> area =
      NFmiAreaFactory::CreateProj(def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
  if (area->ClassId() != kNFmiTransverseMercatorArea)
    TEST_FAILED("utm string should yield a native NFmiTransverseMercatorArea");

  // UTM zone 35 has central meridian 27 -> easting 500000 there.
  NFmiPoint wxy = area->LatLonToWorldXY(NFmiPoint(27, 65));
  if (std::fabs(wxy.X() - 500000.0) > 1e-3)
    TEST_FAILED("UTM zone 35 central meridian easting should be 500000");

  TEST_PASSED();
}

void test_negative_params_proj()
{
  const NFmiPoint BottomLeftLatLon(10, 20), TopRightLatLon(30, 40), TopLeftXY(0, 0),
      BottomRightXY(1, 1);
  const std::string def =
      "+proj=stere +lon_0=25w +lat_0=90 +lat_ts=10s +x_0=580886.31 +y_0=3595677.92";
  NFmiStereographicArea expected(
      BottomLeftLatLon, TopRightLatLon, -25, TopLeftXY, BottomRightXY, 90, -10);

  std::shared_ptr<NFmiArea> area =
      NFmiAreaFactory::CreateProj(def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
  if (!(expected == *area))
    TEST_FAILED("Failed to create " + def);

  TEST_PASSED();
}

void test_invalid_input_proj()
{
  const NFmiPoint BottomLeftLatLon(10, 20), TopRightLatLon(30, 40), TopLeftXY(0, 0),
      BottomRightXY(1, 1);
  {
    // Missing lon_0 parameter
    const std::string def = "+proj=stere +lat_0=90 +lat_ts=10s +x_0=580886.31 +y_0=3595677.92";
    try
    {
      std::shared_ptr<NFmiArea> area = NFmiAreaFactory::CreateProj(
          def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
      TEST_FAILED("No exception thrown for missing lon_0");
    }

    catch (Fmi::Exception& e)
    {
    }
    catch (...)
    {
      TEST_FAILED("Wrong kind of exception thrown");
    }
  }

  {
    // Missing proj definition
    const std::string def = "+lat_0=90 +lat_ts=10s +x_0=580886.31 +y_0=3595677.92";
    try
    {
      std::shared_ptr<NFmiArea> area = NFmiAreaFactory::CreateProj(
          def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
      TEST_FAILED("No exception thrown for missing proj definition");
    }

    catch (Fmi::Exception& e)
    {
    }
    catch (...)
    {
      TEST_FAILED("Wrong kind of exception thrown");
    }
  }

  {
    // Missing missing +-prefixes in parameters
    const std::string def = "+lat_0=90 lat_ts=10s x_0=580886.31 +y_0=3595677.92";
    try
    {
      std::shared_ptr<NFmiArea> area = NFmiAreaFactory::CreateProj(
          def, BottomLeftLatLon, TopRightLatLon, TopLeftXY, BottomRightXY);
      TEST_FAILED("No exception thrown for missing + prefix");
    }

    catch (Fmi::Exception& e)
    {
    }
    catch (...)
    {
      TEST_FAILED("Wrong kind of exception thrown");
    }
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test that NFmiAreaFactory::Create(AreaStr()) recreates the area
 */
// ----------------------------------------------------------------------

void areastr_roundtrip()
{
  const NFmiPoint bl(5, 50);
  const NFmiPoint tr(40, 70);

  // Two different standard parallels
  {
    NFmiLambertConformalConicArea expected(bl, tr, 15, 63, 30, 60);
    const std::string def = expected.AreaStr();
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (area->ClassId() != kNFmiLambertConformalConicArea)
      TEST_FAILED("AreaStr " + def + " does not create a NFmiLambertConformalConicArea");
    if (!(expected == *area))
      TEST_FAILED("AreaStr " + def + " does not keep the standard parallels 30 and 60");
    if (area->AreaStr() != def)
      TEST_FAILED("AreaStr changed in round trip: " + def + " -> " + area->AreaStr());
  }

  // One standard parallel keeps the short form
  {
    NFmiLambertConformalConicArea expected(bl, tr, 15, 63, 63, 63);
    const std::string def = expected.AreaStr();
    if (def != "lcc,15,63,63:5,50,40,70")
      TEST_FAILED("AreaStr of a tangent LCC area should be lcc,15,63,63:5,50,40,70, not " + def);
  }

  {
    NFmiGnomonicArea expected(bl, tr, 20, NFmiPoint(0, 0), NFmiPoint(1, 1), 90, 60);
    const std::string def = expected.AreaStr();
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(def));
    if (area->ClassId() != kNFmiGnomonicArea)
      TEST_FAILED("AreaStr " + def + " does not create a NFmiGnomonicArea");
    if (area->AreaStr() != def)
      TEST_FAILED("AreaStr changed in round trip: " + def + " -> " + area->AreaStr());
  }

  {
    NFmiOrthographicArea expected(bl, tr, 10);
    const std::string def = expected.AreaStr();
    std::shared_ptr<NFmiArea> area;
    try
    {
      area = NFmiAreaFactory::Create(def);
    }
    catch (...)
    {
      TEST_FAILED("AreaStr " + def + " of a NFmiOrthographicArea is not accepted by the factory");
    }
    if (area->ClassId() != expected.ClassId())
      TEST_FAILED("AreaStr " + def + " does not create a NFmiOrthographicArea");
    if (dynamic_cast<const NFmiOrthographicArea &>(*area).AzimuthAngle() != 10)
      TEST_FAILED("AreaStr " + def + " does not keep the azimuth angle 10");
    // Note: the corners of an orthographic area do not survive the round trip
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
    TEST(create_latlon);
    TEST(create_rotlatlon);
    TEST(create_ykj);
    TEST(create_mercator);
    TEST(create_stereographic);
    TEST(oblique_stereographic);
    TEST(rotated_latlon_accuracy);
    TEST(create_gnomonic);
    TEST(create_orthographic_centered);
    TEST(create_equidist);
    TEST(create_tmerc);
    TEST(create_latvia_stereographic_proj);
    TEST(create_FMI_stereographic_proj);
    TEST(create_orthographic_proj);
    TEST(create_gnomonic_proj);
    TEST(create_latvia_equidist_proj);
    TEST(create_latlon_proj);
    TEST(create_mercator_proj);
    TEST(create_ykj_proj);
    TEST(create_tm35fin_proj);
    TEST(create_utm_proj);
    TEST(create_desired_resolution);
    TEST(create_gdal);
    TEST(test_negative_params_proj);
    TEST(test_invalid_input_proj);
    TEST(areastr_roundtrip);
  }
};

}  // namespace NFmiAreaFactoryTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiAreaFactory tester" << endl << "======================" << endl;
  NFmiAreaFactoryTest::tests t;
  return t.run();
}

// ======================================================================
