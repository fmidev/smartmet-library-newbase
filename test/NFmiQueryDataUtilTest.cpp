// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiQueryDataUtil
 */
// ======================================================================

#include "NFmiDataIdent.h"
#include "NFmiFastQueryInfo.h"
#include "NFmiGlobals.h"
#include "NFmiGrid.h"
#include "NFmiHPlaceDescriptor.h"
#include "NFmiLatLonArea.h"
#include "NFmiMetTime.h"
#include "NFmiParam.h"
#include "NFmiParamBag.h"
#include "NFmiParamDescriptor.h"
#include "NFmiParameterName.h"
#include "NFmiProducer.h"
#include "NFmiQueryData.h"
#include "NFmiQueryDataUtil.h"
#include "NFmiTimeBag.h"
#include "NFmiTimeDescriptor.h"
#include "NFmiVPlaceDescriptor.h"
#include "NFmiWeatherAndCloudiness.h"
#include "TestQueryData.h"
#include <regression/tframe.h>
#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

namespace NFmiQueryDataUtilTest
{
const int nx = 4;
const int ny = 3;
const int ntimes = 2;

std::string str(double value)
{
  return std::to_string(value);
}

// The source values at one point

struct PointValues
{
  float n;
  float low;
  float medium;
  float high;
  float rr;
};

// Values which are representable exactly in the packed form, and the precipitation is not always
// the same so that a value taken from the wrong point is noticed. The last one is fully missing.

const std::vector<PointValues> pointvalues{
    {100, 80, 50, 30, 0.5F},
    {80, 80, 0, 0, 0},
    {100, 20, 100, kFloatMissing, 2},
    {50, 0, 0, 50, 0},
    {100, 100, 70, 10, 5},
    {30, 30, kFloatMissing, kFloatMissing, 0.1F},
    {0, 0, 0, 0, 0},
    {kFloatMissing, kFloatMissing, kFloatMissing, kFloatMissing, kFloatMissing}};

const PointValues& values_at(unsigned long theTimeIndex, unsigned long theLocationIndex)
{
  return pointvalues[(3 * theTimeIndex + theLocationIndex) % pointvalues.size()];
}

NFmiDataIdent plain_param(FmiParameterName theParam)
{
  return NFmiDataIdent(NFmiParam(theParam,
                                 "test",
                                 kFloatMissing,
                                 kFloatMissing,
                                 kFloatMissing,
                                 kFloatMissing,
                                 "%.1f",
                                 kLinearly));
}

std::unique_ptr<NFmiQueryData> create(const NFmiParamBag& theParams)
{
  NFmiParamDescriptor pdesc(theParams);
  NFmiMetTime t1 = TestQueryData::FirstTime();
  NFmiMetTime t2 = TestQueryData::Time(60 * (ntimes - 1));
  NFmiTimeDescriptor tdesc(t1, NFmiTimeBag(t1, t2, 60));
  NFmiLatLonArea area(NFmiPoint(20, 60), NFmiPoint(20 + nx - 1, 60 + ny - 1));
  NFmiGrid grid(&area, nx, ny);
  NFmiHPlaceDescriptor hdesc(grid);
  NFmiVPlaceDescriptor vdesc;
  NFmiQueryInfo qinfo(pdesc, tdesc, hdesc, vdesc, 7.);
  return std::unique_ptr<NFmiQueryData>(NFmiQueryDataUtil::CreateEmptyData(qinfo));
}

void fill_plain(NFmiFastQueryInfo& theInfo, FmiParameterName theParam, float theValue)
{
  if (!theInfo.Param(theParam))
    return;
  for (theInfo.ResetTime(); theInfo.NextTime();)
    for (theInfo.ResetLocation(); theInfo.NextLocation();)
      theInfo.FloatValue(theValue);
}

// Querydata which has the weather as a combined parameter, as in the editor data. The
// precipitation and the cloud covers are then sub parameters of it.

std::unique_ptr<NFmiQueryData> combined_data(bool withTemperatureAndHumidity)
{
  NFmiParamBag pbag;
  if (withTemperatureAndHumidity)
  {
    pbag.Add(plain_param(kFmiTemperature));
    pbag.Add(plain_param(kFmiHumidity));
  }
  NFmiWeatherAndCloudiness tmp(7.);
  std::unique_ptr<NFmiDataIdent> weatherparam(tmp.CreateParam(NFmiProducer()));
  pbag.Add(*weatherparam);
  // A parameter after the combined one too, so that the parameter indexes are tested better
  pbag.Add(plain_param(kFmiPressure));

  auto data = create(pbag);
  NFmiFastQueryInfo info(data.get());
  fill_plain(info, kFmiTemperature, 10);
  fill_plain(info, kFmiHumidity, 80);
  fill_plain(info, kFmiPressure, 1000);

  if (!info.Param(kFmiWeatherAndCloudiness))
    throw std::runtime_error("No weather parameter in the test data");
  for (info.ResetTime(); info.NextTime();)
    for (info.ResetLocation(); info.NextLocation();)
    {
      const auto& v = values_at(info.TimeIndex(), info.LocationIndex());
      NFmiWeatherAndCloudiness weather(7.);
      if (v.n != kFloatMissing)
        weather.SubValue(v.n, kFmiTotalCloudCover);
      if (v.low != kFloatMissing)
        weather.SubValue(v.low, kFmiLowCloudCover);
      if (v.medium != kFloatMissing)
        weather.SubValue(v.medium, kFmiMediumCloudCover);
      if (v.high != kFloatMissing)
        weather.SubValue(v.high, kFmiHighCloudCover);
      if (v.rr != kFloatMissing)
        weather.SubValue(v.rr, kFmiPrecipitation1h);
      info.FloatValue(weather.TransformedFloatValue());
    }
  return data;
}

// Querydata which has the same values as separate parameters

std::unique_ptr<NFmiQueryData> separate_data()
{
  NFmiParamBag pbag;
  for (auto id : {kFmiTemperature,
                  kFmiHumidity,
                  kFmiTotalCloudCover,
                  kFmiLowCloudCover,
                  kFmiMediumCloudCover,
                  kFmiHighCloudCover,
                  kFmiPrecipitation1h})
    pbag.Add(plain_param(id));

  auto data = create(pbag);
  NFmiFastQueryInfo info(data.get());
  fill_plain(info, kFmiTemperature, 10);
  fill_plain(info, kFmiHumidity, 80);
  for (info.ResetTime(); info.NextTime();)
    for (info.ResetLocation(); info.NextLocation();)
    {
      const auto& v = values_at(info.TimeIndex(), info.LocationIndex());
      info.Param(kFmiTotalCloudCover);
      info.FloatValue(v.n);
      info.Param(kFmiLowCloudCover);
      info.FloatValue(v.low);
      info.Param(kFmiMediumCloudCover);
      info.FloatValue(v.medium);
      info.Param(kFmiHighCloudCover);
      info.FloatValue(v.high);
      info.Param(kFmiPrecipitation1h);
      info.FloatValue(v.rr);
    }
  return data;
}

// Querydata with a combined weather parameter which has also the precipitation form, the fog
// intensity and the probability of thunder, and a separate precipitation form parameter which
// is available at every second point only.

std::unique_ptr<NFmiQueryData> optional_data()
{
  NFmiParamBag pbag;
  pbag.Add(plain_param(kFmiTemperature));
  pbag.Add(plain_param(kFmiHumidity));
  pbag.Add(plain_param(kFmiPotentialPrecipitationForm));
  NFmiWeatherAndCloudiness tmp(7.);
  std::unique_ptr<NFmiDataIdent> weatherparam(tmp.CreateParam(NFmiProducer()));
  pbag.Add(*weatherparam);

  auto data = create(pbag);
  NFmiFastQueryInfo info(data.get());
  fill_plain(info, kFmiTemperature, 10);
  fill_plain(info, kFmiHumidity, 80);

  for (info.ResetTime(); info.NextTime();)
    for (info.ResetLocation(); info.NextLocation();)
    {
      const auto& v = values_at(info.TimeIndex(), info.LocationIndex());
      unsigned long loc = info.LocationIndex();
      info.Param(kFmiPotentialPrecipitationForm);
      info.FloatValue(loc % 2 == 0 ? 2 : kFloatMissing);

      info.Param(kFmiWeatherAndCloudiness);
      NFmiWeatherAndCloudiness weather(7.);
      if (v.n != kFloatMissing)
      {
        weather.SubValue(v.n, kFmiTotalCloudCover);
        weather.SubValue(v.rr, kFmiPrecipitation1h);
        weather.SubValue(3, kFmiPrecipitationForm);
        weather.SubValue(loc % 3, kFmiFogIntensity);
        weather.SubValue(10 * (loc % 10), kFmiProbabilityThunderstorm);
      }
      info.FloatValue(weather.TransformedFloatValue());
    }
  return data;
}

// Build the weather parameter the way "qdversionchange -t 0 -a 7" does

std::unique_ptr<NFmiQueryData> make_weather(NFmiQueryData& theData)
{
  NFmiFastQueryInfo info(&theData);
  const bool keepCloudSymbol = false;
  const bool doTotalWind = false;
  const bool doWeatherAndCloudiness = true;
  const bool allowLessParams = true;
  const int maxThreads = 1;
  const bool doAccuratePrecip = false;
  return std::unique_ptr<NFmiQueryData>(NFmiQueryDataUtil::MakeCombineParams(info,
                                                                             7.,
                                                                             keepCloudSymbol,
                                                                             doTotalWind,
                                                                             doWeatherAndCloudiness,
                                                                             kFmiHourlyMaximumGust,
                                                                             allowLessParams,
                                                                             maxThreads,
                                                                             doAccuratePrecip));
}

// The same with parameters for the precipitation form, the fog intensity and the probability of
// thunder as with the options -f, -F and -P of qdversionchange

std::unique_ptr<NFmiQueryData> make_weather(NFmiQueryData& theData,
                                            const std::vector<int>& thePrecipFormParams,
                                            const std::vector<int>& theFogParams,
                                            const std::vector<int>& thePotParams)
{
  NFmiFastQueryInfo info(&theData);
  const bool keepCloudSymbol = false;
  const bool doTotalWind = false;
  const bool doWeatherAndCloudiness = true;
  const bool allowLessParams = true;
  const int maxThreads = 1;
  const bool doAccuratePrecip = false;
  return std::unique_ptr<NFmiQueryData>(NFmiQueryDataUtil::MakeCombineParams(info,
                                                                             7.,
                                                                             keepCloudSymbol,
                                                                             doTotalWind,
                                                                             doWeatherAndCloudiness,
                                                                             kFmiHourlyMaximumGust,
                                                                             thePrecipFormParams,
                                                                             theFogParams,
                                                                             thePotParams,
                                                                             allowLessParams,
                                                                             maxThreads,
                                                                             doAccuratePrecip));
}

// Compare the given parameter of the result with that of the reference data, both read the normal
// way. Returns an error message, which is empty if all is well.

std::string check_param(NFmiQueryData& theResult,
                        NFmiQueryData& theReference,
                        FmiParameterName theParam,
                        const std::string& theName)
{
  NFmiFastQueryInfo info(&theResult);
  NFmiFastQueryInfo refinfo(&theReference);
  if (!info.Param(theParam))
    return theName + " is not in the result";
  if (!refinfo.Param(theParam))
    return theName + " is not in the reference data";
  if (info.SizeLocations() != refinfo.SizeLocations() || info.SizeTimes() != refinfo.SizeTimes())
    return "The result does not have the grid and times of the source";

  for (info.ResetTime(), refinfo.ResetTime(); info.NextTime() && refinfo.NextTime();)
    for (info.ResetLocation(), refinfo.ResetLocation();
         info.NextLocation() && refinfo.NextLocation();)
    {
      float expected = refinfo.FloatValue();
      float value = info.FloatValue();
      if (value != expected)
        return theName + " at time " + std::to_string(info.TimeIndex()) + " location " +
               std::to_string(info.LocationIndex()) + " should be " + str(expected) + ", got " +
               str(value);
    }
  return "";
}

std::string check_result(NFmiQueryData& theResult, NFmiQueryData& theReference)
{
  std::string msg = check_param(theResult, theReference, kFmiPrecipitation1h, "Precipitation1h");
  if (msg.empty())
    msg = check_param(theResult, theReference, kFmiLowCloudCover, "LowCloudCover");
  if (msg.empty())
    msg = check_param(theResult, theReference, kFmiMediumCloudCover, "MediumCloudCover");
  if (msg.empty())
    msg = check_param(theResult, theReference, kFmiHighCloudCover, "HighCloudCover");
  if (msg.empty())
    msg = check_param(theResult, theReference, kFmiTotalCloudCover, "TotalCloudCover");
  return msg;
}

// The test data must have the wanted values, the precipitation with the accuracy of its classes

std::string check_test_data(NFmiQueryData& theData)
{
  NFmiFastQueryInfo info(&theData);
  for (info.ResetTime(); info.NextTime();)
    for (info.ResetLocation(); info.NextLocation();)
    {
      const auto& v = values_at(info.TimeIndex(), info.LocationIndex());
      info.Param(kFmiLowCloudCover);
      if (info.FloatValue() != v.low)
        return "LowCloudCover should be " + str(v.low) + ", got " + str(info.FloatValue());
      info.Param(kFmiMediumCloudCover);
      if (info.FloatValue() != v.medium)
        return "MediumCloudCover should be " + str(v.medium) + ", got " + str(info.FloatValue());
      info.Param(kFmiHighCloudCover);
      if (info.FloatValue() != v.high)
        return "HighCloudCover should be " + str(v.high) + ", got " + str(info.FloatValue());
      info.Param(kFmiPrecipitation1h);
      float rr = info.FloatValue();
      if (v.rr == kFloatMissing ? rr != kFloatMissing
                                : (rr == kFloatMissing || std::abs(rr - v.rr) > 0.1 * v.rr))
        return "Precipitation1h should be about " + str(v.rr) + ", got " + str(rr);
    }
  return "";
}

// ----------------------------------------------------------------------

// The source values are separate parameters

void combine_separate_params()
{
  auto data = separate_data();
  auto reference = combined_data(true);
  auto result = make_weather(*data);
  if (!result)
    TEST_FAILED("No result");
  std::string msg = check_result(*result, *reference);
  if (!msg.empty())
    TEST_FAILED(msg);
  TEST_PASSED();
}

// ----------------------------------------------------------------------

// The source values are sub parameters of a combined parameter, which used to be read as if the
// packed value of the combined parameter was the value of the sub parameter

void combine_sub_params()
{
  auto data = combined_data(true);

  std::string msg = check_test_data(*data);
  if (!msg.empty())
    TEST_FAILED("Invalid test data: " + msg);

  auto result = make_weather(*data);
  if (!result)
    TEST_FAILED("No result");
  msg = check_result(*result, *data);
  if (!msg.empty())
    TEST_FAILED(msg);

  // The other parameters are copied as such
  NFmiFastQueryInfo info(result.get());
  if (!info.Param(kFmiPressure))
    TEST_FAILED("Pressure is not in the result");
  for (info.ResetTime(); info.NextTime();)
    for (info.ResetLocation(); info.NextLocation();)
      if (info.FloatValue() != 1000)
        TEST_FAILED("Pressure should be 1000, got " + str(info.FloatValue()));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// The same without the temperature and the humidity, which are used for the form of the
// precipitation if they are available

void combine_sub_params_without_temperature()
{
  auto data = combined_data(false);
  auto result = make_weather(*data);
  if (!result)
    TEST_FAILED("No result");
  std::string msg = check_result(*result, *data);
  if (!msg.empty())
    TEST_FAILED(msg);
  TEST_PASSED();
}

// ----------------------------------------------------------------------

// The parameters given for the precipitation form, the fog intensity and the probability of
// thunder are sub parameters of a combined parameter. A negative id means the parameter is kept
// in the result, the value is used all the same.

void combine_optional_sub_params()
{
  auto data = optional_data();
  auto result = make_weather(
      *data, {kFmiPrecipitationForm}, {-kFmiFogIntensity}, {kFmiProbabilityThunderstorm});
  if (!result)
    TEST_FAILED("No result");

  std::string msg = check_param(*result, *data, kFmiPrecipitationForm, "PrecipitationForm");
  if (msg.empty())
    msg = check_param(*result, *data, kFmiFogIntensity, "FogIntensity");
  if (msg.empty())
    msg = check_param(*result, *data, kFmiProbabilityThunderstorm, "ProbabilityThunderstorm");
  if (msg.empty())
    msg = check_param(*result, *data, kFmiPrecipitation1h, "Precipitation1h");
  if (!msg.empty())
    TEST_FAILED(msg);
  TEST_PASSED();
}

// ----------------------------------------------------------------------

// The first parameter which has a value is used. A parameter which is not in the data is
// skipped, and so is a missing value.

void combine_optional_priority()
{
  auto data = optional_data();
  auto result =
      make_weather(*data,
                   {kFmiPrecipitationForm2, kFmiPotentialPrecipitationForm, kFmiPrecipitationForm},
                   {},
                   {});
  if (!result)
    TEST_FAILED("No result");

  NFmiFastQueryInfo info(result.get());
  NFmiFastQueryInfo srcinfo(data.get());
  if (!info.Param(kFmiPrecipitationForm) || !srcinfo.Param(kFmiPrecipitationForm))
    TEST_FAILED("No precipitation form");
  for (info.ResetTime(), srcinfo.ResetTime(); info.NextTime() && srcinfo.NextTime();)
    for (info.ResetLocation(), srcinfo.ResetLocation();
         info.NextLocation() && srcinfo.NextLocation();)
    {
      // 2 from the separate parameter at every second point, otherwise from the sub parameter
      // Without precipitation there is no form to check
      float rr = values_at(info.TimeIndex(), info.LocationIndex()).rr;
      if (rr == kFloatMissing || rr <= 0)
        continue;
      float expected = (info.LocationIndex() % 2 == 0 ? 2 : srcinfo.FloatValue());
      if (expected == kFloatMissing)
        TEST_FAILED("Invalid test data: no precipitation form");
      if (info.FloatValue() != expected)
        TEST_FAILED("PrecipitationForm at time " + std::to_string(info.TimeIndex()) + " location " +
                    std::to_string(info.LocationIndex()) + " should be " + str(expected) +
                    ", got " + str(info.FloatValue()));
    }
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  const char* error_message_prefix() const override { return "\n\t"; }
  void test() override
  {
    TEST(combine_separate_params);
    TEST(combine_sub_params);
    TEST(combine_sub_params_without_temperature);
    TEST(combine_optional_sub_params);
    TEST(combine_optional_priority);
  }
};

}  // namespace NFmiQueryDataUtilTest

int main()
{
  cout << endl << "NFmiQueryDataUtil tester" << endl << "========================" << endl;
  NFmiQueryDataUtilTest::tests t;
  return t.run();
}
