// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiWeatherAndCloudiness
 */
// ======================================================================

#include "NFmiCombinedParam.h"
#include "NFmiDataIdent.h"
#include "NFmiFastQueryInfo.h"
#include "NFmiGlobals.h"
#include "NFmiGrid.h"
#include "NFmiHPlaceDescriptor.h"
#include "NFmiLatLonArea.h"
#include "NFmiMetTime.h"
#include "NFmiParamBag.h"
#include "NFmiParamDescriptor.h"
#include "NFmiParameterName.h"
#include "NFmiPoint.h"
#include "NFmiProducer.h"
#include "NFmiQueryData.h"
#include "NFmiQueryDataUtil.h"
#include "NFmiTimeBag.h"
#include "NFmiTimeDescriptor.h"
#include "NFmiVPlaceDescriptor.h"
#include "NFmiWeatherAndCloudiness.h"
#include <regression/tframe.h>
#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <utility>
#include <vector>

using namespace std;

namespace NFmiWeatherAndCloudinessTest
{
std::string str(double value)
{
  return std::to_string(value);
}

// Sub parameters with values representable exactly in the packed form

const std::vector<std::pair<FmiParameterName, double>> subvalues{{kFmiTotalCloudCover, 70},
                                                                 {kFmiLowCloudCover, 40},
                                                                 {kFmiMediumCloudCover, 20},
                                                                 {kFmiPrecipitationType, 1},
                                                                 {kFmiPrecipitationForm, 3},
                                                                 {kFmiProbabilityThunderstorm, 30},
                                                                 {kFmiFogIntensity, 2}};

// ----------------------------------------------------------------------

void subvalues_roundtrip()
{
  NFmiWeatherAndCloudiness weather(7.);
  for (const auto& item : subvalues)
    if (!weather.SubValue(item.second, item.first))
      TEST_FAILED("Failed to set parameter " + std::to_string(item.first));

  // Setting one value must not change the others
  for (const auto& item : subvalues)
  {
    double value = weather.SubValue(item.first);
    if (std::abs(value - item.second) > 1e-6)
      TEST_FAILED("Parameter " + std::to_string(item.first) + " should be " + str(item.second) +
                  ", got " + str(value));
  }

  // The values must survive packing
  NFmiWeatherAndCloudiness copy(weather.LongValue(), kFmiPackedWeather, kFloatMissing, 7.);
  for (const auto& item : subvalues)
  {
    double value = copy.SubValue(item.first);
    if (std::abs(value - item.second) > 1e-6)
      TEST_FAILED("Packed parameter " + std::to_string(item.first) + " should be " +
                  str(item.second) + ", got " + str(value));
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void cloud_cover_resolution()
{
  // Cloud covers are stored with a 10% resolution
  NFmiWeatherAndCloudiness weather(7.);
  weather.SubValue(64, kFmiTotalCloudCover);
  if (weather.SubValue(kFmiTotalCloudCover) != 60)
    TEST_FAILED("64% should be stored as 60%, got " + str(weather.SubValue(kFmiTotalCloudCover)));
  weather.SubValue(100, kFmiTotalCloudCover);
  if (weather.SubValue(kFmiTotalCloudCover) != 100)
    TEST_FAILED("100% should be stored as 100%, got " +
                str(weather.SubValue(kFmiTotalCloudCover)));
  weather.SubValue(-5, kFmiTotalCloudCover);
  if (weather.SubValue(kFmiTotalCloudCover) != 0)
    TEST_FAILED("Negative cloud cover should be stored as 0%, got " +
                str(weather.SubValue(kFmiTotalCloudCover)));
  TEST_PASSED();
}

// ----------------------------------------------------------------------

void precipitation()
{
  // Precipitation is stored with a non-linear scale, small amounts more accurately
  for (double rr : {0.0, 0.1, 0.4, 1.0, 2.5, 7.0, 20.0})
  {
    NFmiWeatherAndCloudiness weather(7.);
    weather.SubValue(rr, kFmiPrecipitation1h);
    double value = weather.SubValue(kFmiPrecipitation1h);
    double tolerance = std::max(0.05, 0.1 * rr);
    if (std::abs(value - rr) > tolerance)
      TEST_FAILED("Precipitation " + str(rr) + " came back as " + str(value));

    NFmiWeatherAndCloudiness copy(weather.LongValue(), kFmiPackedWeather, kFloatMissing, 7.);
    if (copy.SubValue(kFmiPrecipitation1h) != value)
      TEST_FAILED("Packed precipitation " + str(rr) + " changed to " +
                  str(copy.SubValue(kFmiPrecipitation1h)));
  }

  // Increasing amounts must stay in order
  double previous = -1;
  for (double rr = 0; rr < 30; rr += 0.3)
  {
    NFmiWeatherAndCloudiness weather(7.);
    weather.SubValue(rr, kFmiPrecipitation1h);
    double value = weather.SubValue(kFmiPrecipitation1h);
    if (value < previous)
      TEST_FAILED("Precipitation " + str(rr) + " gave " + str(value) + " < " + str(previous));
    previous = value;
  }
  TEST_PASSED();
}

// ----------------------------------------------------------------------

void missing_values()
{
  // A new object has no values
  NFmiWeatherAndCloudiness empty(7.);
  for (const auto& item : subvalues)
    if (empty.SubValue(item.first) != kFloatMissing)
      TEST_FAILED("Parameter " + std::to_string(item.first) + " should initially be missing, got " +
                  str(empty.SubValue(item.first)));

  // The setters do not accept missing values: the old value is kept and false is returned
  NFmiWeatherAndCloudiness weather(7.);
  for (const auto& item : subvalues)
  {
    weather.SubValue(item.second, item.first);
    if (weather.SubValue(kFloatMissing, item.first))
      TEST_FAILED("Setting parameter " + std::to_string(item.first) +
                  " to missing should be rejected");
    if (std::abs(weather.SubValue(item.first) - item.second) > 1e-6)
      TEST_FAILED("Parameter " + std::to_string(item.first) + " should have kept its value");
  }
  TEST_PASSED();
}

// ----------------------------------------------------------------------

void precipitation_form_classes()
{
  // 0=drizzle 1=rain 2=sleet 3=snow 4=freezing drizzle 5=freezing rain 6=hail
  if (!NFmiWeatherAndCloudiness::IsLiquid(1) || NFmiWeatherAndCloudiness::IsLiquid(3))
    TEST_FAILED("Rain is liquid, snow is not");
  if (!NFmiWeatherAndCloudiness::IsSolid(3) || NFmiWeatherAndCloudiness::IsSolid(1))
    TEST_FAILED("Snow is solid, rain is not");
  if (!NFmiWeatherAndCloudiness::IsHalfLiquid(2))
    TEST_FAILED("Sleet is half liquid");
  TEST_PASSED();
}

// ----------------------------------------------------------------------

// In version 7 high clouds are stored as a class 0...6 (0, 10, 30, 50, 70, 90, 100 %), the
// other cloud covers as tenths. The class number must not be used as tenths.

void high_clouds_v7()
{
  auto total = [](NFmiWeatherAndCloudiness& w) { return w.SubValue(kFmiTotalCloudCover); };
  auto high = [](NFmiWeatherAndCloudiness& w) { return w.SubValue(kFmiHighCloudCover); };

  {
    NFmiWeatherAndCloudiness weather(7.);
    weather.SubValue(100, kFmiHighCloudCover);
    if (total(weather) != 100)
      TEST_FAILED("High clouds 100% should give total cloudiness 100%, got " + str(total(weather)));
  }
  {
    // The class 40...59 % implies a total cloudiness of at least 40%
    NFmiWeatherAndCloudiness weather(7.);
    weather.SubValue(50, kFmiHighCloudCover);
    if (total(weather) != 40)
      TEST_FAILED("High clouds 50% should give total cloudiness 40%, got " + str(total(weather)));
  }

  // High clouds equal to the total cloudiness must not change the total cloudiness
  for (double value : {0., 5., 10., 20., 30., 44., 50., 60., 70., 80., 90., 95., 100.})
  {
    NFmiWeatherAndCloudiness weather(7.);
    weather.SubValue(value, kFmiTotalCloudCover);
    double expected = total(weather);
    double expectedhigh = NFmiWeatherAndCloudiness(7.).SubValue(kFmiHighCloudCover);
    {
      NFmiWeatherAndCloudiness tmp(7.);
      tmp.SubValue(value, kFmiHighCloudCover);
      expectedhigh = high(tmp);
    }
    weather.SubValue(value, kFmiHighCloudCover);
    if (total(weather) != expected)
      TEST_FAILED("Total cloudiness " + str(expected) + " changed to " + str(total(weather)) +
                  " when setting high clouds " + str(value));

    // and the other way round
    NFmiWeatherAndCloudiness weather2(7.);
    weather2.SubValue(value, kFmiHighCloudCover);
    weather2.SubValue(value, kFmiTotalCloudCover);
    if (high(weather2) != expectedhigh)
      TEST_FAILED("High clouds " + str(expectedhigh) + " changed to " + str(high(weather2)) +
                  " when setting total cloudiness " + str(value));
  }

  {
    // Total cloudiness limits the high clouds
    NFmiWeatherAndCloudiness weather(7.);
    weather.SubValue(100, kFmiHighCloudCover);
    weather.SubValue(50, kFmiTotalCloudCover);
    if (total(weather) != 50 || high(weather) != 50)
      TEST_FAILED("High clouds 100% and then total cloudiness 50% should give 50% and 50%, got " +
                  str(high(weather)) + " and " + str(total(weather)));
  }
  {
    // Cloud symbol 3600: all cloud layers get the total cloudiness
    NFmiWeatherAndCloudiness weather(3600, 0, 5, 70, kFloatMissing, 0, 7.);
    if (high(weather) != 70)
      TEST_FAILED("Cloud symbol 3600 with total cloudiness 70% should give high clouds 70%, got " +
                  str(high(weather)));
    NFmiWeatherAndCloudiness weather2(3500, 0, 5, 100, kFloatMissing, 0, 7.);
    if (high(weather2) != 100)
      TEST_FAILED("Cloud symbol 3500 with total cloudiness 100% should give high clouds 100%: " +
                  str(high(weather2)));
  }
  {
    // Version 6 stores tenths
    NFmiWeatherAndCloudiness weather(6.);
    weather.SubValue(50, kFmiHighCloudCover);
    if (total(weather) != 50 || high(weather) != 50)
      TEST_FAILED("Version 6 high clouds 50% should give total cloudiness 50%, got " +
                  str(total(weather)));
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// Grid interpolation reuses the result object: a missing mean must not keep the
// precipitation of the previous grid cell

void weighted_mean_reused()
{
  NFmiWeatherAndCloudiness rain1(7.);
  rain1.SubValue(80, kFmiTotalCloudCover);
  rain1.SubValue(2.0, kFmiPrecipitation1h);
  NFmiWeatherAndCloudiness rain2(rain1);
  NFmiWeatherAndCloudiness missing(7.);

  NFmiWeatherAndCloudiness result(7.);
  result.SetToWeightedMean(&rain1, 0.5F, &rain2, 0.5F, &rain1, 0.5F, &rain2, 0.5F);
  if (std::abs(result.SubValue(kFmiPrecipitation1h) - 2.0) > 0.2)
    TEST_FAILED("The mean of 2 mm and 2 mm should be 2 mm, got " +
                str(result.SubValue(kFmiPrecipitation1h)));

  result.SetToWeightedMean(&missing, 0.5F, &missing, 0.5F, &missing, 0.5F, &missing, 0.5F);
  if (result.SubValue(kFmiPrecipitation1h) != kFloatMissing)
    TEST_FAILED("The mean of missing values should have missing precipitation, got " +
                str(result.SubValue(kFmiPrecipitation1h)));
  if (result.LongValue() != missing.LongValue())
    TEST_FAILED("The mean of missing values should be the missing value");

  TEST_PASSED();
}

// ----------------------------------------------------------------------

//! Weather data with seven hourly times: clear until the last two hours, which are overcast
std::unique_ptr<NFmiQueryData> period_data()
{
  NFmiParamBag pbag;
  NFmiWeatherAndCloudiness tmp(7.);
  std::unique_ptr<NFmiDataIdent> weatherparam(tmp.CreateParam(NFmiProducer()));
  pbag.Add(*weatherparam);
  NFmiParamDescriptor pdesc(pbag);
  NFmiMetTime t1(2020, 1, 1, 12, 0, 0, 60);
  NFmiMetTime t2(2020, 1, 1, 18, 0, 0, 60);
  NFmiTimeDescriptor tdesc(t1, NFmiTimeBag(t1, t2, 60));
  NFmiLatLonArea area(NFmiPoint(20, 60), NFmiPoint(22, 62));
  NFmiGrid grid(&area, 3, 3);
  NFmiHPlaceDescriptor hdesc(grid);
  NFmiVPlaceDescriptor vdesc;
  NFmiQueryInfo qinfo(pdesc, tdesc, hdesc, vdesc, 7.);
  std::unique_ptr<NFmiQueryData> data(NFmiQueryDataUtil::CreateEmptyData(qinfo));

  NFmiFastQueryInfo info(data.get());
  info.First();
  for (info.ResetTime(); info.NextTime();)
    for (info.ResetLocation(); info.NextLocation();)
    {
      NFmiWeatherAndCloudiness weather(7.);
      weather.SubValue(info.TimeIndex() >= 5 ? 100 : 0, kFmiTotalCloudCover);
      weather.SubValue(0, kFmiPrecipitation1h);
      info.FloatValue(weather.TransformedFloatValue());
    }
  return data;
}

// The weighted period used only the last time step, and without a location nothing at all

void weighted_period()
{
  auto data = period_data();
  NFmiFastQueryInfo info(data.get());
  info.First();
  info.Param(kFmiTotalCloudCover);
  info.TimeIndex(3);  // 15:00, the period of four hours is 13:00 - 17:00: 0, 0, 0, 0 and 100 %

  // A period around the current time at a location

  NFmiWeatherAndCloudiness weather(7.);
  weather.SetToWeightedPeriod(&info, NFmiPoint(21, 61), 4, false, 1, 1, 1);
  double value = weather.SubValue(kFmiTotalCloudCover);
  if (value != 20)
    TEST_FAILED("The mean cloudiness of 13-17 at a location should be 20, got " + str(value));

  // Without a location the current grid point is used

  info.LocationIndex(4);
  value = info.TimePeriodFloatValue(4, 1, 1, 1);
  if (value == kFloatMissing || value < 20 || value > 70)
    TEST_FAILED("The cloudiness of 13-17 leaning to the maximum should be 20-70, got " +
                str(value));

  NFmiMetTime t1(2020, 1, 1, 13, 0, 0, 60);
  NFmiMetTime t2(2020, 1, 1, 17, 0, 0, 60);
  NFmiWeatherAndCloudiness weather2(7.);
  weather2.SetToWeightedPeriod(&info, NFmiPoint(), t1, t2, false, 1, 1, 1);
  value = weather2.SubValue(kFmiTotalCloudCover);
  if (value != 20)
    TEST_FAILED("The mean cloudiness of 13-17 at the current point should be 20, got " +
                str(value));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// The interpolated cloudiness of a rainy cell must not depend on the previous grid point
// interpolated with the same result object

void weighted_mean_independent_of_previous()
{
  // Rain without a precipitation type (bits 21-22 of version 7 data)
  NFmiWeatherAndCloudiness typed(7.);
  typed.SubValue(30, kFmiTotalCloudCover);
  typed.SubValue(2.0, kFmiPrecipitation1h);
  NFmiWeatherAndCloudiness rain(typed.LongValue() | (3UL << 21), kFmiPackedWeather);
  NFmiWeatherAndCloudiness dry(7.);
  dry.SubValue(30, kFmiTotalCloudCover);
  dry.SubValue(0.0, kFmiPrecipitation1h);

  NFmiWeatherAndCloudiness fresh(7.);
  fresh.SetToWeightedMean(&rain, 0.5F, &rain, 0.5F, &rain, 0.5F, &rain, 0.5F);

  NFmiWeatherAndCloudiness reused(7.);
  reused.SetToWeightedMean(&dry, 0.5F, &dry, 0.5F, &dry, 0.5F, &dry, 0.5F);
  reused.SetToWeightedMean(&rain, 0.5F, &rain, 0.5F, &rain, 0.5F, &rain, 0.5F);

  if (fresh.SubValue(kFmiTotalCloudCover) != reused.SubValue(kFmiTotalCloudCover))
    TEST_FAILED("Interpolated cloudiness should be " + str(fresh.SubValue(kFmiTotalCloudCover)) +
                " also after a dry grid point, got " + str(reused.SubValue(kFmiTotalCloudCover)));
  if (fresh.LongValue() != reused.LongValue())
    TEST_FAILED("The interpolated value should not depend on the previous grid point");

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// Strong thunder with overcast sky is weather symbol 64, which must decode back to thunder

void hessaa_thunder_overcast()
{
  NFmiWeatherAndCloudiness weather(7.);
  weather.SubValue(90, kFmiTotalCloudCover);
  weather.SubValue(2.0, kFmiPrecipitation1h);
  weather.SubValue(60, kFmiProbabilityThunderstorm);
  double symbol = weather.SubValue(kFmiWeatherSymbol3);
  if (symbol != 64)
    TEST_FAILED("Thunder 60 % with N 90 % should be symbol 64, got " + str(symbol));

  NFmiWeatherAndCloudiness decoded(64UL, kFmiHessaaWeather);
  if (decoded.SubValue(kFmiProbabilityThunderstorm) != 60)
    TEST_FAILED("Symbol 64 should decode to thunder 60 %, got " +
                str(decoded.SubValue(kFmiProbabilityThunderstorm)));
  if (decoded.SubValue(kFmiTotalCloudCover) != 100)
    TEST_FAILED("Symbol 64 should decode to overcast, got " +
                str(decoded.SubValue(kFmiTotalCloudCover)));
  if (decoded.SubValue(kFmiWeatherSymbol3) != 64)
    TEST_FAILED("Symbol 64 should round trip, got symbol " +
                str(decoded.SubValue(kFmiWeatherSymbol3)));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// Thunder synop codes 95 and 97 must give rain in warm air and snow in cold air for any
// humidity, also above 90 % and between the integer humidity ranges

void synop_thunder_form()
{
  for (unsigned long code : {95UL, 97UL})
  {
    for (float rh : {30.0F, 40.5F, 60.0F, 90.5F, 91.0F, 95.0F, 100.0F})
    {
      NFmiWeatherAndCloudiness warm(8UL, code, rh, 20.0F, 7.);
      if (warm.SubValue(kFmiPrecipitationForm) != kTRain)
        TEST_FAILED("Synop " + std::to_string(code) + " at +20 C and RH " + str(rh) +
                    " should be rain, got form " + str(warm.SubValue(kFmiPrecipitationForm)));
      NFmiWeatherAndCloudiness cold(8UL, code, rh, -10.0F, 7.);
      if (cold.SubValue(kFmiPrecipitationForm) != kTSnow)
        TEST_FAILED("Synop " + std::to_string(code) + " at -10 C and RH " + str(rh) +
                    " should be snow, got form " + str(cold.SubValue(kFmiPrecipitationForm)));
    }
  }
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  const char* error_message_prefix() const override { return "\n\t"; }
  void test() override
  {
    TEST(subvalues_roundtrip);
    TEST(cloud_cover_resolution);
    TEST(precipitation);
    TEST(missing_values);
    TEST(precipitation_form_classes);
    TEST(high_clouds_v7);
    TEST(weighted_mean_reused);
    TEST(weighted_mean_independent_of_previous);
    TEST(hessaa_thunder_overcast);
    TEST(synop_thunder_form);
    TEST(weighted_period);
  }
};

}  // namespace NFmiWeatherAndCloudinessTest

int main()
{
  cout << endl << "NFmiWeatherAndCloudiness tester" << endl << "===============================" << endl;
  NFmiWeatherAndCloudinessTest::tests t;
  return t.run();
}
