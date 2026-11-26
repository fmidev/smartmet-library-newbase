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
#include "NFmiLatLonArea.h"
#include "NFmiDataMatrix.h"
#include "NFmiDataPool.h"
#include "NFmiFileSystem.h"
#include <cstdio>
#include <vector>
#include "NFmiStringTools.h"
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
 * \brief Grid coordinates when the XY rectangle of the area does not start from the origin
 */
// ----------------------------------------------------------------------

void xytogrid()
{
  using NFmiStringTools::Convert;

  // An 11x11 grid with a one degree spacing, the XY rectangle is 100,100 - 200,200
  NFmiLatLonArea area(
      NFmiPoint(20, 60), NFmiPoint(30, 70), NFmiPoint(100, 100), NFmiPoint(200, 200));
  NFmiGrid grid(&area, 11, 11);

  // XY 100,200 is the bottom left corner, and one grid step is 10 units
  NFmiPoint p = grid.XYToGrid(100, 200);
  if (p.Distance(NFmiPoint(0, 0)) > 1e-9)
    TEST_FAILED("XYToGrid(100,200) should be 0,0, not " + Convert(p.X()) + "," + Convert(p.Y()));
  p = grid.XYToGrid(130, 160);
  if (p.Distance(NFmiPoint(3, 4)) > 1e-9)
    TEST_FAILED("XYToGrid(130,160) should be 3,4, not " + Convert(p.X()) + "," + Convert(p.Y()));
  p = grid.XYToGrid(grid.GridToXY(NFmiPoint(3, 4)));
  if (p.Distance(NFmiPoint(3, 4)) > 1e-9)
    TEST_FAILED("XYToGrid(GridToXY(3,4)) should be 3,4, not " + Convert(p.X()) + "," +
                Convert(p.Y()));

  // The spacing is one degree
  p = grid.LatLonToGrid(NFmiPoint(20, 60));
  if (p.Distance(NFmiPoint(0, 0)) > 1e-6)
    TEST_FAILED("LatLonToGrid(20,60) should be 0,0, not " + Convert(p.X()) + "," +
                Convert(p.Y()));
  p = grid.LatLonToGrid(NFmiPoint(23, 61));
  if (p.Distance(NFmiPoint(3, 1)) > 1e-6)
    TEST_FAILED("LatLonToGrid(23,61) should be 3,1, not " + Convert(p.X()) + "," +
                Convert(p.Y()));
  p = grid.LatLonToGrid(NFmiPoint(30, 70));
  if (p.Distance(NFmiPoint(10, 10)) > 1e-6)
    TEST_FAILED("LatLonToGrid(30,70) should be 10,10, not " + Convert(p.X()) + "," +
                Convert(p.Y()));

  // The same with the default XY rectangle
  NFmiLatLonArea area2(NFmiPoint(20, 60), NFmiPoint(30, 70));
  NFmiGrid grid2(&area2, 11, 11);
  p = grid2.LatLonToGrid(NFmiPoint(23, 61));
  if (p.Distance(NFmiPoint(3, 1)) > 1e-6)
    TEST_FAILED("LatLonToGrid(23,61) should be 3,1 with the default XY rectangle, not " +
                Convert(p.X()) + "," + Convert(p.Y()));

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Interpolation must fail on all sides of the grid, not only in the east and north
 */
// ----------------------------------------------------------------------

void interpolateoutside()
{
  using NFmiStringTools::Convert;

  // A 10x10 grid with value = column + 10 * row
  NFmiLatLonArea area(NFmiPoint(20, 60), NFmiPoint(29, 69));
  NFmiGrid grid(&area, 10, 10);
  std::vector<float> values(100);
  for (int i = 0; i < 100; i++)
    values[i] = static_cast<float>(i);
  NFmiDataPool pool;
  pool.Init(100, values.data());
  if (!grid.Init(&pool))
    TEST_FAILED("Failed to initialize the grid values");

  double value = 0;

  // Inside
  if (!grid.InterpolateToGridPoint(2.5, 5.0, value) || std::abs(value - 52.5) > 1e-6)
    TEST_FAILED("Value at 2.5,5 should be 52.5, not " + Convert(value));
  if (!grid.InterpolateToGridPoint(0.0, 0.0, value) || std::abs(value - 0) > 1e-6)
    TEST_FAILED("Value at 0,0 should be 0, not " + Convert(value));
  if (!grid.InterpolateToGridPoint(9.0, 9.0, value) || std::abs(value - 99) > 1e-6)
    TEST_FAILED("Value at 9,9 should be 99, not " + Convert(value));
  // Rounding errors on the edge are accepted
  if (!grid.InterpolateToGridPoint(-1e-9, 5.0, value) || std::abs(value - 50) > 1e-6)
    TEST_FAILED("Value at -1e-9,5 should be 50, not " + Convert(value));

  // Outside
  if (grid.InterpolateToGridPoint(9.1, 5.0, value))
    TEST_FAILED("Interpolation to 9.1,5 should fail in a grid of 10 columns");
  if (grid.InterpolateToGridPoint(5.0, 9.1, value))
    TEST_FAILED("Interpolation to 5,9.1 should fail in a grid of 10 rows");
  if (grid.InterpolateToGridPoint(-0.9, 5.0, value))
    TEST_FAILED("Interpolation to -0.9,5 should fail, got " + Convert(value));
  if (value != kFloatMissing)
    TEST_FAILED("Value at -0.9,5 should be missing, not " + Convert(value));
  if (grid.InterpolateToGridPoint(5.0, -0.9, value))
    TEST_FAILED("Interpolation to 5,-0.9 should fail, got " + Convert(value));
  if (grid.InterpolateToLatLonPoint(NFmiPoint(19.5, 65), value))
    TEST_FAILED("Interpolation to 19.5,65 west of the grid should fail, got " + Convert(value));

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief CalcLatlonCachePoints must accept all points inside a coarse source grid
 */
// ----------------------------------------------------------------------

void calclatloncachepoints()
{
  using NFmiStringTools::Convert;

  // A 5 degree source grid (550 km between rows), a 1 degree target grid extending
  // 2 degrees east of the source grid
  NFmiLatLonArea sourceArea(NFmiPoint(0, 50), NFmiPoint(20, 70));
  NFmiGrid source(&sourceArea, 5, 5);
  NFmiLatLonArea targetArea(NFmiPoint(0, 50), NFmiPoint(22, 70));
  NFmiGrid target(&targetArea, 23, 21);

  NFmiDataMatrix<NFmiLocationCache> cache;
  source.CalcLatlonCachePoints(target, cache);

  for (unsigned long j = 0; j < 21; j++)
    for (unsigned long i = 0; i < 23; i++)
    {
      const auto& loc = cache[i][j];
      const std::string where = Convert(i) + "," + Convert(50 + j);
      if (i <= 20)
      {
        if (loc.NoValue())
          TEST_FAILED("Target point " + where + " inside the source grid was rejected");
        if (std::abs(loc.itsGridPoint.X() - i / 5.0) > 1e-6 ||
            std::abs(loc.itsGridPoint.Y() - j / 5.0) > 1e-6)
          TEST_FAILED("Target point " + where + " should be at source grid point " +
                      Convert(i / 5.0) + "," + Convert(j / 5.0) + ", not " +
                      Convert(loc.itsGridPoint.X()) + "," + Convert(loc.itsGridPoint.Y()));
      }
      else if (!loc.NoValue())
        TEST_FAILED("Target point " + where + " outside the source grid was accepted");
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
/*!
 * \brief NFmiGrid::WriteTextData writes text which ReadTextData reads back
 */
// ----------------------------------------------------------------------

void gridtextdata()
{
  NFmiLatLonArea area(NFmiPoint(20, 60), NFmiPoint(21, 61));
  NFmiGrid grid(&area, 2, 2);
  std::vector<float> values{1.5, 2, 30, 4.25};
  NFmiDataPool pool;
  pool.Init(4, values.data());
  if (!grid.Init(&pool))
    TEST_FAILED("Failed to initialize the grid values");
  std::string tmpfile = NFmiFileSystem::TemporaryFile("/tmp");
  bool ok = grid.WriteTextData(tmpfile.c_str());
  NFmiGrid grid2(&area, 2, 2);
  ok = ok && grid2.ReadTextData(tmpfile.c_str());
  std::remove(tmpfile.c_str());
  if (!ok)
    TEST_FAILED("Writing or reading the text data failed");
  for (unsigned long i = 0; i < 4; i++)
  {
    grid2.Index(i);
    if (grid2.FloatValue() != values[i])
      TEST_FAILED("Value " + std::to_string(i) + " should be " + std::to_string(values[i]) +
                  ", not " + std::to_string(grid2.FloatValue()));
  }
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char* error_message_prefix() const { return "\n\t"; }
  void test(void)
  {
    TEST(gridtolatlon);
    TEST(datapooltextdata);
    TEST(gridtextdata);
    TEST(xytogrid);
    TEST(interpolateoutside);
    TEST(calclatloncachepoints);
  }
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
