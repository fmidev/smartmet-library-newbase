// ======================================================================
/*!
 * \file
 * \brief Regression tests for the NFmiInfoAreaMask function classes
 */
// ======================================================================

#include "NFmiAreaMask.h"
#include "NFmiAreaMaskHelperStructures.h"
#include "NFmiBitmapAreaMask.h"
#include "NFmiCalculationCondition.h"
#include "NFmiFastQueryInfo.h"
#include "NFmiGlobals.h"
#include "NFmiInfoAreaMask.h"
#include "NFmiInfoData.h"
#include "NFmiLatLonArea.h"
#include "NFmiMetTime.h"
#include "NFmiParameterName.h"
#include "NFmiPoint.h"
#include "NFmiQueryData.h"
#include "NFmiSimpleCondition.h"
#include "TestQueryData.h"
#include <regression/tframe.h>
#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

namespace NFmiInfoAreaMaskTest
{
std::string str(double value)
{
  return value == kFloatMissing ? "missing" : std::to_string(value);
}

// Pressure levels from the ground up and the temperature profile used at every point and time

const std::vector<float> levels{1000, 850, 700, 500, 300};
const std::vector<float> profile{5, -2, -10, -25, -45};

// Pressure level data with the same temperature profile everywhere. Optionally the lowest level
// is missing everywhere.

std::unique_ptr<NFmiQueryData> profiledata(bool lowestLevelMissing = false)
{
  auto data = TestQueryData::Create({kFmiTemperature}, 3, 3, 2, levels);
  NFmiFastQueryInfo info(data.get());
  info.First();
  info.Param(kFmiTemperature);
  unsigned long i = 0;
  for (info.ResetLevel(); info.NextLevel(); i++)
    for (info.ResetTime(); info.NextTime();)
      for (info.ResetLocation(); info.NextLocation();)
        info.FloatValue(i == 0 && lowestLevelMissing ? kFloatMissing : profile[i]);
  return data;
}

// The value of vertp_findh_xxx(T, p1, p2, limits...) at the centre of the grid

double vertp_findh(NFmiQueryData& theData,
                   NFmiAreaMask::FunctionType theFunction,
                   std::vector<float> theArguments)
{
  std::shared_ptr<NFmiFastQueryInfo> info(new NFmiFastQueryInfo(&theData));
  info->First();
  info->Param(kFmiTemperature);

  // The parameter itself is the first argument of the function
  int argumentCount = static_cast<int>(theArguments.size()) + 1;

  NFmiInfoAreaMaskVertConditionalFunc mask(NFmiCalculationCondition(),
                                           NFmiAreaMask::kInfo,
                                           NFmiInfoData::kViewable,
                                           info,
                                           theFunction,
                                           NFmiAreaMask::VertP,
                                           argumentCount,
                                           kFmiTemperature);
  mask.Initialize();
  mask.SetArguments(theArguments);

  NFmiMetTime time = TestQueryData::FirstTime();
  mask.Time(time);
  NFmiCalculationParams params(NFmiPoint(21, 61), 4, time, 0);
  return mask.Value(params, false);
}

// ----------------------------------------------------------------------

void vertical_find_height()
{
  auto data = profiledata();

  // The first level from the ground with T > -5 and T < -5
  double value = vertp_findh(*data, NFmiAreaMask::ProbOver, {1000, 300, -5});
  if (value != 1000)
    TEST_FAILED("vertp_findh_over(T,1000,300,-5) should be 1000, not " + str(value));

  value = vertp_findh(*data, NFmiAreaMask::ProbUnder, {1000, 300, -5});
  if (value != 700)
    TEST_FAILED("vertp_findh_under(T,1000,300,-5) should be 700, not " + str(value));

  value = vertp_findh(*data, NFmiAreaMask::ProbUnder, {1000, 300, -50});
  if (value != kFloatMissing)
    TEST_FAILED("vertp_findh_under(T,1000,300,-50) should be missing, not " + str(value));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void vertical_find_height_between()
{
  auto data = profiledata();

  // The upper limit must be used too: 5 and -2 are above the range, -10 is the first one inside
  double value = vertp_findh(*data, NFmiAreaMask::ProbBetween, {1000, 300, -15, -5});
  if (value != 700)
    TEST_FAILED("vertp_findh_between(T,1000,300,-15,-5) should be 700, not " + str(value));

  value = vertp_findh(*data, NFmiAreaMask::ProbBetweenEq, {1000, 300, -25, -25});
  if (value != 500)
    TEST_FAILED("vertp_findh_betweeneq(T,1000,300,-25,-25) should be 500, not " + str(value));

  value = vertp_findh(*data, NFmiAreaMask::ProbBetween, {1000, 300, -9, -3});
  if (value != kFloatMissing)
    TEST_FAILED("vertp_findh_between(T,1000,300,-9,-3) should be missing, not " + str(value));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void vertical_find_height_missing()
{
  // The lowest level is missing: a missing value does not satisfy any condition
  auto data = profiledata(true);

  double value = vertp_findh(*data, NFmiAreaMask::ProbOver, {1000, 300, -30});
  if (value != 850)
    TEST_FAILED("vertp_findh_over(T,1000,300,-30) should be 850 when 1000 is missing, not " +
                str(value));

  value = vertp_findh(*data, NFmiAreaMask::ProbOverEq, {1000, 300, -10});
  if (value != 850)
    TEST_FAILED("vertp_findh_overeq(T,1000,300,-10) should be 850 when 1000 is missing, not " +
                str(value));

  value = vertp_findh(*data, NFmiAreaMask::ProbOver, {1000, 300, 0});
  if (value != kFloatMissing)
    TEST_FAILED("vertp_findh_over(T,1000,300,0) should be missing when 1000 is missing, not " +
                str(value));

  value = vertp_findh(*data, NFmiAreaMask::ProbUnder, {1000, 300, -5});
  if (value != 700)
    TEST_FAILED("vertp_findh_under(T,1000,300,-5) should be 700 when 1000 is missing, not " +
                str(value));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// Surface data on a latlon grid starting from 20E 60N with the given spacing in degrees.
// The temperature is 10 * row number, which is linear in the y-direction.

std::unique_ptr<NFmiQueryData> rowdata(int nx, int ny, double dlon, double dlat)
{
  NFmiParamBag pbag;
  pbag.Add(NFmiDataIdent(NFmiParam(kFmiTemperature,
                                   "test",
                                   kFloatMissing,
                                   kFloatMissing,
                                   kFloatMissing,
                                   kFloatMissing,
                                   "%.1f",
                                   kLinearly)));
  NFmiParamDescriptor pdesc(pbag);
  NFmiMetTime t1 = TestQueryData::FirstTime();
  NFmiMetTime t2 = TestQueryData::Time(60);
  NFmiTimeDescriptor tdesc(t1, NFmiTimeBag(t1, t2, 60));
  NFmiLatLonArea area(NFmiPoint(20, 60), NFmiPoint(20 + dlon * (nx - 1), 60 + dlat * (ny - 1)));
  NFmiGrid grid(&area, nx, ny);
  NFmiHPlaceDescriptor hdesc(grid);
  NFmiVPlaceDescriptor vdesc;
  NFmiQueryInfo qinfo(pdesc, tdesc, hdesc, vdesc);
  std::unique_ptr<NFmiQueryData> data(NFmiQueryDataUtil::CreateEmptyData(qinfo));

  NFmiFastQueryInfo info(data.get());
  info.First();
  for (info.ResetTime(); info.NextTime();)
    for (info.ResetLocation(); info.NextLocation();)
      info.FloatValue(10.F * (info.LocationIndex() / nx));
  return data;
}

// The y-gradient of the temperature at the given point

double grady(NFmiQueryData& theData, const NFmiPoint& theLatLon, bool thePeekAlongTudes)
{
  std::shared_ptr<NFmiFastQueryInfo> info(new NFmiFastQueryInfo(&theData));
  info->First();
  info->Param(kFmiTemperature);

  NFmiInfoAreaMaskGrad mask(NFmiCalculationCondition(),
                            NFmiAreaMask::kInfo,
                            NFmiInfoData::kViewable,
                            info,
                            thePeekAlongTudes,
                            NFmiAreaMask::DirectionY,
                            kFmiTemperature,
                            NFmiAreaMask::kNoValue);
  mask.Initialize();
  NFmiMetTime time = TestQueryData::FirstTime();
  mask.Time(time);
  NFmiCalculationParams params(theLatLon, 0, time, 0);
  return mask.Value(params, false);
}

// ----------------------------------------------------------------------

void gradient_y_near_edges()
{
  // 5x5 grid with one degree spacing, 10 degrees per row
  auto data = rowdata(5, 5, 1, 1);
  const double rowheight = NFmiFastQueryInfo(data.get()).Grid()->Area()->WorldXYHeight() / 4;
  const double expected = 10 / rowheight;

  // In the middle, on the edge rows and less than half a row from the edge rows
  for (double lat : {62.0, 61.3, 60.0, 64.0, 60.75, 60.25, 63.25, 63.75})
    for (double lon : {22.0, 20.0, 24.0, 20.25})
    {
      double value = grady(*data, NFmiPoint(lon, lat), false);
      if (value == kFloatMissing || std::abs(value / expected - 1) > 1e-3)
        TEST_FAILED("The y-gradient at " + std::to_string(lon) + "," + std::to_string(lat) +
                    " should be " + std::to_string(expected) + ", not " + str(value));
    }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void gradient_y_along_longitudes()
{
  // Columns two degrees apart, rows one degree apart. Peeking along the longitudes must
  // use the distance between the rows, not the distance between the columns.
  auto data = rowdata(5, 7, 2, 1);
  const NFmiPoint centre(24, 63);

  double gridvalue = grady(*data, centre, false);
  double tudevalue = grady(*data, centre, true);

  if (gridvalue == kFloatMissing || tudevalue == kFloatMissing)
    TEST_FAILED("The y-gradients should not be missing in the centre of the grid");

  // The rows are along the latitudes, so both ways should agree
  if (std::abs(tudevalue / gridvalue - 1) > 0.01)
    TEST_FAILED("The y-gradient along the longitudes should be " + std::to_string(gridvalue) +
                ", not " + std::to_string(tudevalue));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// Surface data in a condition of a vertical function: the second mask used the stationary
// flag of the first one

void simple_condition_stationary()
{
  // Ordinary surface data with a value changing in time: 10 and 20
  auto modeldata = TestQueryData::Create({kFmiTemperature}, 3, 3, 2);
  // Stationary data (for example topography) has one time, which is not the calculation time
  auto stationarydata = TestQueryData::Create({kFmiPressure}, 3, 3, 1, {}, kFmiPressureLevel,
                                              false, -6000);
  std::shared_ptr<NFmiFastQueryInfo> modelinfo(new NFmiFastQueryInfo(modeldata.get()));
  std::shared_ptr<NFmiFastQueryInfo> stationaryinfo(new NFmiFastQueryInfo(stationarydata.get()));
  modelinfo->First();
  for (modelinfo->ResetTime(); modelinfo->NextTime();)
    for (modelinfo->ResetLocation(); modelinfo->NextLocation();)
      modelinfo->FloatValue(10 * (modelinfo->TimeIndex() + 1));
  stationaryinfo->First();
  for (stationaryinfo->ResetLocation(); stationaryinfo->NextLocation();)
    stationaryinfo->FloatValue(3);
  modelinfo->First();
  stationaryinfo->First();

  std::shared_ptr<NFmiAreaMask> modelmask(new NFmiInfoAreaMask(NFmiCalculationCondition(),
                                                               NFmiAreaMask::kInfo,
                                                               NFmiInfoData::kViewable,
                                                               modelinfo,
                                                               kFmiBadParameter,
                                                               NFmiAreaMask::kNoValue));
  std::shared_ptr<NFmiAreaMask> stationarymask(new NFmiInfoAreaMask(NFmiCalculationCondition(),
                                                                    NFmiAreaMask::kInfo,
                                                                    NFmiInfoData::kStationary,
                                                                    stationaryinfo,
                                                                    kFmiBadParameter,
                                                                    NFmiAreaMask::kNoValue));

  NFmiMetTime time = TestQueryData::Time(30);
  NFmiCalculationParams params(NFmiPoint(21, 61), 4, time, 0);

  // T - topo and topo - T between the time steps
  NFmiSimpleConditionPart part1(modelmask, NFmiAreaMask::Sub, stationarymask);
  part1.Initialize();
  NFmiSimpleConditionPart part2(stationarymask, NFmiAreaMask::Sub, modelmask);
  part2.Initialize();

  double value = part1.Value(params, true);
  if (value != 12)
    TEST_FAILED("Value of T - topo should be 12, not " + str(value));
  value = part2.Value(params, true);
  if (value != -12)
    TEST_FAILED("Value of topo - T should be -12, not " + str(value));

  value = part1.PressureValue(850, params);
  if (value != 12)
    TEST_FAILED("PressureValue of T - topo should be 12, not " + str(value));
  value = part2.PressureValue(850, params);
  if (value != -12)
    TEST_FAILED("PressureValue of topo - T should be -12, not " + str(value));

  value = part1.HeightValue(1000, params);
  if (value != 12)
    TEST_FAILED("HeightValue of T - topo should be 12, not " + str(value));
  value = part2.HeightValue(1000, params);
  if (value != -12)
    TEST_FAILED("HeightValue of topo - T should be -12, not " + str(value));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// A point outside the grid of a bitmap mask used to wrap into another row

void bitmap_mask_outside()
{
  // 10 x 10 points with a one degree spacing, only the bottom right point (29E 60N) is masked
  NFmiLatLonArea area(NFmiPoint(20, 60), NFmiPoint(29, 69));
  NFmiBitmapAreaMask mask(10, 10, &area, nullptr, nullptr, NFmiAreaMask::kNoValue);
  mask.Mask(9, true);

  if (!mask.IsMasked(NFmiPoint(29, 60)))
    TEST_FAILED("29E 60N should be masked");
  if (mask.IsMasked(NFmiPoint(28, 60)))
    TEST_FAILED("28E 60N should not be masked");
  if (mask.IsMasked(NFmiPoint(20, 61)))
    TEST_FAILED("20E 61N should not be masked");

  // One grid step west of the second row: column -1 of row 1 is the same index as column 9 of row 0
  if (mask.IsMasked(NFmiPoint(19, 61)))
    TEST_FAILED("19E 61N is outside the grid and should not be masked");
  // One grid step east of the grid: column 10 of a row which does not exist
  mask.Mask(20, true);
  if (mask.IsMasked(NFmiPoint(30, 61)))
    TEST_FAILED("30E 61N is outside the grid and should not be masked");
  if (mask.MaskValue(NFmiPoint(19, 61)) != 0)
    TEST_FAILED("The mask value of 19E 61N should be 0");

  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  const char* error_message_prefix() const override { return "\n\t"; }
  void test() override
  {
    TEST(vertical_find_height);
    TEST(vertical_find_height_between);
    TEST(vertical_find_height_missing);
    TEST(gradient_y_near_edges);
    TEST(gradient_y_along_longitudes);
    TEST(simple_condition_stationary);
    TEST(bitmap_mask_outside);
  }
};

}  // namespace NFmiInfoAreaMaskTest

int main()
{
  cout << endl << "NFmiInfoAreaMask tester" << endl << "=======================" << endl;
  NFmiInfoAreaMaskTest::tests t;
  return t.run();
}
