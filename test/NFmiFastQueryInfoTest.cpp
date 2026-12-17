// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiFastQueryInfo
 */
// ======================================================================

#include "NFmiDataIdent.h"
#include "NFmiFastQueryInfo.h"
#include "NFmiGlobals.h"
#include "NFmiInterpolation.h"
#include "NFmiLevel.h"
#include "NFmiLevelType.h"
#include "NFmiMetTime.h"
#include "NFmiParam.h"
#include "NFmiParameterName.h"
#include "NFmiPoint.h"
#include "NFmiProducer.h"
#include "NFmiProducerName.h"
#include "NFmiQueryData.h"
#include "NFmiSaveBaseFactory.h"
#include "NFmiStringTools.h"
#include "NFmiTime.h"
#include "NFmiTotalWind.h"
#include "NFmiWeatherAndCloudiness.h"
#include "TestQueryData.h"
#include <gis/CoordinateMatrix.h>
#include <regression/tframe.h>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>

// Fill all times and levels of the current parameter with 10*column + 3*row

void fillcolumnsandrows(NFmiFastQueryInfo &info)
{
  unsigned long nx = info.GridXNumber();
  for (info.ResetLevel(); info.NextLevel();)
    for (info.ResetTime(); info.NextTime();)
      for (info.ResetLocation(); info.NextLocation();)
      {
        unsigned long i = info.LocationIndex();
        info.FloatValue(10.0F * (i % nx) + 3.0F * (i / nx));
      }
}

using namespace std;

// The test data

std::unique_ptr<NFmiQueryData> qd;
std::unique_ptr<NFmiFastQueryInfo> qi;

//! Protection against conflicts with global functions
namespace NFmiFastQueryInfoTest
{
// Note! All other tests depend on the success of this test!

void reading()
{
  string filename = "data/hiladata.sqd";
  ifstream input(filename.c_str());
  if (!input)
    TEST_FAILED("Failed to open " + filename + " for reading");

  input >> *qd;

  if (input.bad())
    TEST_FAILED("Input stream " + filename + " was left in bad state");

  qi.reset(new NFmiFastQueryInfo(qd.get()));

  TEST_PASSED();
}

void constructing()
{
  NFmiQueryData qd1("data/hiladata.sqd");
  NFmiQueryData qd2("data/hiladata.sqd.gz");
  NFmiQueryData qd3("data/hiladata.sqd.bz2");

  NFmiFastQueryInfo q(&qd1);
  NFmiFastQueryInfo gzipped(&qd2);
  NFmiFastQueryInfo bzipped(&qd3);

  TEST_PASSED();
}

void reset()
{
  TEST_NOT_IMPLEMENTED();
}
void resetparam()
{
  TEST_NOT_IMPLEMENTED();
}
void resetlocation()
{
  TEST_NOT_IMPLEMENTED();
}
void resetlevel()
{
  TEST_NOT_IMPLEMENTED();
}
void resettime()
{
  TEST_NOT_IMPLEMENTED();
}
void resetheader()
{
  TEST_NOT_IMPLEMENTED();
}
void first()
{
  TEST_NOT_IMPLEMENTED();
}
void firstparam()
{
  TEST_NOT_IMPLEMENTED();
}
void firstlocation()
{
  TEST_NOT_IMPLEMENTED();
}
void firstlevel()
{
  TEST_NOT_IMPLEMENTED();
}
void firsttime()
{
  TEST_NOT_IMPLEMENTED();
}
void firstheader()
{
  TEST_NOT_IMPLEMENTED();
}
void nextparam()
{
  using NFmiStringTools::Convert;

  unsigned long id;

  qi->Reset();

  if ((id = qi->Param().GetParamIdent()) != kFmiTemperature)
    TEST_FAILED("Param after reset should be Temperature, not " + Convert(id));

  if (!qi->NextParam())
    TEST_FAILED("Expecting next parameter to be Temperature");

  if ((id = qi->Param().GetParamIdent()) != kFmiTemperature)
    TEST_FAILED("First param should be Temperature, not " + Convert(id));

  if (!qi->NextParam())
    TEST_FAILED("Expecting next parameter to be DewPoint");

  if ((id = qi->Param().GetParamIdent()) != kFmiDewPoint)
    TEST_FAILED("Second param should be DewPoint, not " + Convert(id));

  if (!qi->NextParam())
    TEST_FAILED("Expecting next parameter to be DewPoint");

  if ((id = qi->Param().GetParamIdent()) != kFmiTotalWindMS)
    TEST_FAILED("Third param should be TotalWindMS, not " + Convert(id));

  if (!qi->NextParam())
    TEST_FAILED("Expecting next parameter to be WeatherAndCloudiness");

  if ((id = qi->Param().GetParamIdent()) != kFmiWeatherAndCloudiness)
    TEST_FAILED("Fourth param should be WeatherAndCloudiness, not " + Convert(id));

  if (qi->NextParam())
    TEST_FAILED("Not expecting more parameters after WeatherAndCloudiness");

  TEST_PASSED();
}

void nextlocation()
{
  TEST_NOT_IMPLEMENTED();
}
void nextlevel()
{
  TEST_NOT_IMPLEMENTED();
}
void nexttime()
{
  using NFmiStringTools::Convert;

  NFmiMetTime t;

  qi->Reset();

  if ((t = qi->ValidTime()) != NFmiMetTime(1900, 1, 1, 1, 0, 0))
    TEST_FAILED("ValidTime after reset should be 1900 1 1 1 0 0, not " + Convert(t));

  if (!qi->NextTime())
    TEST_FAILED("Expecting more than 1 timestep in test data");

  if ((t = qi->ValidTime()) != NFmiMetTime(2002, 10, 9, 6, 0, 0))
    TEST_FAILED("ValidTime after 1 nexttime should be 2002 10 9 6 0 0, not " + Convert(t));

  if (!qi->NextTime())
    TEST_FAILED("Expecting more than 2 timesteps in test data");

  if ((t = qi->ValidTime()) != NFmiMetTime(2002, 10, 9, 7, 0, 0))
    TEST_FAILED("ValidTime after 2 nexttimes should be 2002 10 9 7 0 0, not " + Convert(t));

  TEST_PASSED();
}

void nextheader()
{
  TEST_NOT_IMPLEMENTED();
}
void previousparam()
{
  TEST_NOT_IMPLEMENTED();
}
void previoustime()
{
  TEST_NOT_IMPLEMENTED();
}
void previouslocation()
{
  TEST_NOT_IMPLEMENTED();
}
void previouslevel()
{
  TEST_NOT_IMPLEMENTED();
}
void nextactiveparam()
{
  TEST_NOT_IMPLEMENTED();
}
void nextactivelocation()
{
  TEST_NOT_IMPLEMENTED();
}
void nextactivelevel()
{
  TEST_NOT_IMPLEMENTED();
}
void nextactivetime()
{
  TEST_NOT_IMPLEMENTED();
}
void previousactivelevel()
{
  TEST_NOT_IMPLEMENTED();
}
void previousactivetime()
{
  TEST_NOT_IMPLEMENTED();
}
void isactiveparam()
{
  TEST_NOT_IMPLEMENTED();
}
void activatelocation()
{
  TEST_NOT_IMPLEMENTED();
}
void activatelevel()
{
  TEST_NOT_IMPLEMENTED();
}
void activatetime()
{
  TEST_NOT_IMPLEMENTED();
}
void activatetimeperiod()
{
  TEST_NOT_IMPLEMENTED();
}
void getactivetimeperiod()
{
  TEST_NOT_IMPLEMENTED();
}
void islocation()
{
  if (qi->IsLocation())
    TEST_FAILED("Should return false for gridded data");

  TEST_PASSED();
}

void islevel()
{
  if (!qi->IsLevel())
    TEST_FAILED("Should return true for the test data");

  TEST_PASSED();
}

void isarea()
{
  if (qi->IsArea())
    TEST_FAILED("Should return false for gridded data");

  TEST_PASSED();
}

void isgrid()
{
  if (!qi->IsGrid())
    TEST_FAILED("Should return true for gridded data");

  TEST_PASSED();
}

void isvalidtime()
{
  if (!qi->IsValidTime())
    TEST_FAILED("Should return true for the test data");

  TEST_PASSED();
}

void isorigintime()
{
  if (qi->IsOriginTime())
    TEST_FAILED("Should return false for the test data");

  TEST_PASSED();
}

void isheader()
{
  TEST_NOT_IMPLEMENTED();
}
void param()
{
  if (!qi->Param(NFmiDataIdent(NFmiParam(kFmiTemperature), NFmiProducer(kFmiMETEOR))))
    TEST_FAILED("Failed to set Temperature parameter on");

  if (!qi->Param(NFmiDataIdent(NFmiParam(kFmiDewPoint), NFmiProducer(kFmiMETEOR))))
    TEST_FAILED("Failed to set DewPoint parameter on");

  if (!qi->Param(NFmiDataIdent(NFmiParam(kFmiTotalWindMS), NFmiProducer(kFmiMETEOR))))
    TEST_FAILED("Failed to set TotalWindMS parameter on");

  if (!qi->Param(NFmiDataIdent(NFmiParam(kFmiPrecipitation1h), NFmiProducer(kFmiMETEOR))))
    TEST_FAILED("Failed to set Precipitation1h parameter on");

  if (qi->Param(NFmiDataIdent(NFmiParam(kFmiPrecipitation1h), NFmiProducer(kFmiSYNOP))))
    TEST_FAILED("Should fail to set Precipitation1h parameter on with wrong producer");

  if (qi->Param(NFmiDataIdent(NFmiParam(kFmiPoP), NFmiProducer(kFmiMETEOR))))
    TEST_FAILED("Should have failed to set PoP parameter on");

  TEST_PASSED();
}

void location()
{
  TEST_NOT_IMPLEMENTED();
}
void usestaticmask()
{
  TEST_NOT_IMPLEMENTED();
}
void staticdatamask()
{
  TEST_NOT_IMPLEMENTED();
}
void validtimewindow()
{
  TEST_NOT_IMPLEMENTED();
}
void nearestlocation()
{
  TEST_NOT_IMPLEMENTED();
}
void nearestpoint()
{
  TEST_NOT_IMPLEMENTED();
}
void nearestlocations()
{
  TEST_NOT_IMPLEMENTED();
}
void level()
{
  using NFmiStringTools::Convert;

  qi->First();
  const NFmiLevel& lev = *qi->Level();

  unsigned long l;

  if ((l = lev.LevelTypeId()) != kFmiAnyLevelType)
    TEST_FAILED("Level typeid should be kFmiAnyLevelType, not " + Convert(l));

  if ((l = lev.LevelValue()) != 0)
    TEST_FAILED("Level value should be 0, not " + Convert(l));

  TEST_PASSED();
}

void time()
{
  using NFmiStringTools::Convert;

  qi->Reset();

  NFmiMetTime t;

  if ((t = qi->Time()) != NFmiMetTime(1900, 1, 1, 1))
    TEST_FAILED("First time should be 1.1.1900 01:00, not " + Convert(t));

  if (!qi->NextTime())
    TEST_FAILED("Data should have more than 1 timestep");

  if ((t = qi->Time()) != NFmiMetTime(2002, 10, 9, 6))
    TEST_FAILED("Second time should be 9.10.2002 06:00, not " + Convert(t));

  TEST_PASSED();
}

void timetoneareststep()
{
  TEST_NOT_IMPLEMENTED();
}
void area()
{
  TEST_NOT_IMPLEMENTED();
}
void grid()
{
  TEST_NOT_IMPLEMENTED();
}
void latlon()
{
  TEST_NOT_IMPLEMENTED();
}
void relativepoint()
{
  TEST_NOT_IMPLEMENTED();
}
void producer()
{
  TEST_NOT_IMPLEMENTED();
}
void setproducer()
{
  TEST_NOT_IMPLEMENTED();
}
void validtime()
{
  using NFmiStringTools::Convert;

  qi->Reset();

  NFmiMetTime t;

  if ((t = qi->ValidTime()) != NFmiMetTime(1900, 1, 1, 1))
    TEST_FAILED("First time should be 1.1.1900 01:00, not " + Convert(t));

  if (!qi->NextTime())
    TEST_FAILED("Data should have more than 1 timestep");

  if ((t = qi->ValidTime()) != NFmiMetTime(2002, 10, 9, 6))
    TEST_FAILED("First time should be 9.10.2002 06:00, not " + Convert(t));

  TEST_PASSED();
}

void origintime()
{
  using NFmiStringTools::Convert;

  NFmiMetTime t;

  if ((t = qi->OriginTime()) != NFmiMetTime(2002, 10, 9, 6))
    TEST_FAILED("Origin time should be 9.10.2002 06:00, not " + Convert(t));

  TEST_PASSED();
}

void validtimes()
{
  TEST_NOT_IMPLEMENTED();
}
void parambag()
{
  TEST_NOT_IMPLEMENTED();
}
void hplacedescriptor()
{
  TEST_NOT_IMPLEMENTED();
}
void vplacedescriptor()
{
  TEST_NOT_IMPLEMENTED();
}
void timedescriptor()
{
  TEST_NOT_IMPLEMENTED();
}
void paramdescriptor()
{
  TEST_NOT_IMPLEMENTED();
}
void setlocaltimes()
{
  TEST_NOT_IMPLEMENTED();
}
void islocaltime()
{
  TEST_NOT_IMPLEMENTED();
}
void forecastperiod()
{
  using NFmiStringTools::Convert;

  unsigned long p;

  if ((p = qi->ForecastPeriod()) != 0)
    TEST_FAILED("Forecast period should be 0, not " + Convert(p));

  TEST_PASSED();
}

void owner()
{
  TEST_NOT_IMPLEMENTED();
}
void timestamp()
{
  TEST_NOT_IMPLEMENTED();
}
void leader()
{
  TEST_NOT_IMPLEMENTED();
}
void header()
{
  TEST_NOT_IMPLEMENTED();
}
void resettext()
{
  TEST_NOT_IMPLEMENTED();
}
void nexttext()
{
  TEST_NOT_IMPLEMENTED();
}
void text()
{
  TEST_NOT_IMPLEMENTED();
}
void resetpostproc()
{
  TEST_NOT_IMPLEMENTED();
}
void nextpostproc()
{
  TEST_NOT_IMPLEMENTED();
}
void postproc()
{
  TEST_NOT_IMPLEMENTED();
}
void size()
{
  TEST_NOT_IMPLEMENTED();
}
void sizeparams()
{
  TEST_NOT_IMPLEMENTED();
}
void sizelocations()
{
  TEST_NOT_IMPLEMENTED();
}
void sizelevels()
{
  TEST_NOT_IMPLEMENTED();
}
void sizetimes()
{
  TEST_NOT_IMPLEMENTED();
}
void sizeactiveparams()
{
  TEST_NOT_IMPLEMENTED();
}
void sizeactivelocations()
{
  TEST_NOT_IMPLEMENTED();
}
void sizeactivelevels()
{
  TEST_NOT_IMPLEMENTED();
}
void sizeactivetimes()
{
  TEST_NOT_IMPLEMENTED();
}
void floatvalue()
{
  using NFmiStringTools::Convert;

  qi->First();

  float val;

  val = qi->FloatValue();
  if (abs(val - 5.9) > 1e-5)
    TEST_FAILED("First param first time value should be 5.9, not " + Convert(val));

  qi->NextTime();
  val = qi->FloatValue();
  if (abs(val - 6.42002) > 1e-5)
    TEST_FAILED("First param second time value should be 6.42002, not " + Convert(val));

  qi->NextTime();
  val = qi->FloatValue();
  if (abs(val - 6.64012) > 1e-5)
    TEST_FAILED("First param third time value should be 6.64012, not " + Convert(val));

  qi->First();
  qi->NextParam();

  val = qi->FloatValue();
  if (abs(val - 1.44126) > 1e-5)
    TEST_FAILED("Second param first time value should be 1.44126, not " + Convert(val));

  qi->NextTime();
  val = qi->FloatValue();
  if (abs(val - 2.32046) > 1e-5)
    TEST_FAILED("Second param second time value should be 2.32046, not " + Convert(val));

  qi->NextTime();
  val = qi->FloatValue();
  if (abs(val - 1.56875) > 1e-5)
    TEST_FAILED("Second param third time value should be 1.56875, not " + Convert(val));

  TEST_PASSED();
}

void interpolatedvalue()
{
  using NFmiStringTools::Convert;

  qi->First();
  qi->Param(kFmiTemperature);
  float value = qi->InterpolatedValue(NFmiPoint(25, 60));
  if (abs(value - 1.80367) > 1e-5)
    TEST_FAILED("Expected t2m 1.80367 for 25,60 at time 1, got " + Convert(value));

  qi->NextTime();
  value = qi->InterpolatedValue(NFmiPoint(25, 60));
  if (abs(value - 2.27819) > 1e-5)
    TEST_FAILED("Expected t2m 2.27819 for 25,60 at time 2, got " + Convert(value));

  value = qi->InterpolatedValue(NFmiPoint(27, 62));
  if (abs(value - 0.226417) > 1e-5)
    TEST_FAILED("Expected t2m 0.226417 for 27,62 at time 2, got " + Convert(value));

  qi->First();
  qi->Param(kFmiPrecipitation1h);

  value = qi->InterpolatedValue(NFmiPoint(25, 60));
  if (abs(value - 0) > 1e-5)
    TEST_FAILED("Expected rr1h 0 for 25,60 at time 1, got " + Convert(value));

  qi->NextTime();
  value = qi->InterpolatedValue(NFmiPoint(25, 60));
  if (abs(value - 0) > 1e-5)
    TEST_FAILED("Expected rr1h 0 for 25,60 at time 2, got " + Convert(value));

  value = qi->InterpolatedValue(NFmiPoint(22, 65));
  if (abs(value - 0.252077) > 1e-5)
    TEST_FAILED("Expected rr1h 0.252077 for 22,65 at time 2, got " + Convert(value));

  {
    // special tests for fixing UV interpolation bug

    NFmiQueryData qdata("data/uv.sqd");
    NFmiFastQueryInfo qinfo(&qdata);
    qinfo.First();
    qinfo.Param(kFmiUVIndexMax);

    for (int h = 0; h <= 23; h++)
    {
      value = qinfo.InterpolatedValue(NFmiPoint(25, 60), NFmiTime(2009, 4, 21, h, 0), 6 * 60);
      if (h == 12)
      {
        if (abs(value - 3.35) > 1e-5)
          TEST_FAILED("Expected uv 3.35 at 12 UTC, got " + Convert(value));
      }
      else
      {
        if (value != kFloatMissing)
          TEST_FAILED("Expected uv kFloatMissing at " + Convert(h) + " UTC, got " + Convert(value));
      }
    }
  }

  TEST_PASSED();
}

void peeklocationvalue()
{
  TEST_NOT_IMPLEMENTED();
}
void peeklocationlatlon()
{
  TEST_NOT_IMPLEMENTED();
}
void peektimevalue()
{
  TEST_NOT_IMPLEMENTED();
}
void peekvalue()
{
  TEST_NOT_IMPLEMENTED();
}
void gridvalue()
{
  TEST_NOT_IMPLEMENTED();
}
void heightvalue()
{
  TEST_NOT_IMPLEMENTED();
}
void pressurelevelvalue()
{
  TEST_NOT_IMPLEMENTED();
}
void findnearesttime()
{
  TEST_NOT_IMPLEMENTED();
}
void classid()
{
  using NFmiStringTools::Convert;

  unsigned long id = qi->ClassId();

  if (qi->ClassId() != kNFmiQueryInfo)
    TEST_FAILED("Class id should be kNFmiFastQueryInfo, not " + Convert(id));

  TEST_PASSED();
}

void classname()
{
  TEST_NOT_IMPLEMENTED();
}
void refdatapool()
{
  TEST_NOT_IMPLEMENTED();
}
void refquerydata()
{
  TEST_NOT_IMPLEMENTED();
}
void usesubparam()
{
  TEST_NOT_IMPLEMENTED();
}
void timeperiodfloatvalue()
{
  TEST_NOT_IMPLEMENTED();
}
void interpolatedtimeperiodfloatvalue()
{
  TEST_NOT_IMPLEMENTED();
}
void calcleveldata()
{
  TEST_NOT_IMPLEMENTED();
}
void calclocationdata()
{
  TEST_NOT_IMPLEMENTED();
}
void calclocationdatawithextremeplace()
{
  TEST_NOT_IMPLEMENTED();
}
void calctimedata()
{
  TEST_NOT_IMPLEMENTED();
}
void calctimedatawithextremetime()
{
  TEST_NOT_IMPLEMENTED();
}
void calinterpolatedtimedata()
{
  TEST_NOT_IMPLEMENTED();
}
void modifylocationdata()
{
  TEST_NOT_IMPLEMENTED();
}
void modifyleveldata()
{
  TEST_NOT_IMPLEMENTED();
}
void modifytimeslocationdata()
{
  TEST_NOT_IMPLEMENTED();
}
void timeresolution()
{
  TEST_NOT_IMPLEMENTED();
}
void paramindex()
{
  TEST_NOT_IMPLEMENTED();
}
void locationindex()
{
  TEST_NOT_IMPLEMENTED();
}
void levelindex()
{
  TEST_NOT_IMPLEMENTED();
}
void timeindex()
{
  TEST_NOT_IMPLEMENTED();
}
void calctimeuncertainty()
{
  TEST_NOT_IMPLEMENTED();
}
void calcareauncertainy()
{
  TEST_NOT_IMPLEMENTED();
}
void timeuncertaintystart()
{
  TEST_NOT_IMPLEMENTED();
}
void timeuncertaintyend()
{
  TEST_NOT_IMPLEMENTED();
}
void areauncertaintystart()
{
  TEST_NOT_IMPLEMENTED();
}
void areauncertaintyend()
{
  TEST_NOT_IMPLEMENTED();
}
void top()
{
  TEST_NOT_IMPLEMENTED();
}
void bottom()
{
  TEST_NOT_IMPLEMENTED();
}
void left()
{
  TEST_NOT_IMPLEMENTED();
}
void right()
{
  TEST_NOT_IMPLEMENTED();
}
void findfirstkey()
{
  TEST_NOT_IMPLEMENTED();
}
void findnextkey()
{
  TEST_NOT_IMPLEMENTED();
}
void addkey()
{
  TEST_NOT_IMPLEMENTED();
}
void getallkeys()
{
  TEST_NOT_IMPLEMENTED();
}
void getcurrentkey()
{
  TEST_NOT_IMPLEMENTED();
}
void setcurrentkeyvalue()
{
  TEST_NOT_IMPLEMENTED();
}
void removecurrentkey()
{
  TEST_NOT_IMPLEMENTED();
}
void removeallkeys()
{
  TEST_NOT_IMPLEMENTED();
}
void doendianbyteswap()
{
  TEST_NOT_IMPLEMENTED();
}
void infoversion()
{
  using NFmiStringTools::Convert;

  double version = qi->InfoVersion();
  if (version != 6)
    TEST_FAILED("Info Version should be 6, not " + Convert(version));

  TEST_PASSED();
}

void masktype()
{
  TEST_NOT_IMPLEMENTED();
}
// FlightRouteValues must accept one height or pressure for several points and times

void flightroutevalues()
{
  using NFmiStringTools::Convert;

  const std::vector<NFmiPoint> points{NFmiPoint(20, 60), NFmiPoint(21, 60), NFmiPoint(22, 61)};
  const std::vector<NFmiMetTime> times(3, TestQueryData::Time(0));
  const std::vector<float> expected{0, 10, 23};

  {
    auto data = TestQueryData::Create({kFmiTemperature}, 3, 3, 2, {50, 100, 200}, kFmiHeight);
    NFmiFastQueryInfo info(data.get());
    info.First();
    fillcolumnsandrows(info);
    info.First();

    auto values = info.FlightRouteValues({100}, points, times);
    if (values.NX() != 3 || values.NY() != 1)
      TEST_FAILED("FlightRouteValues should return a 3x1 matrix for one height and 3 points");
    for (std::size_t i = 0; i < 3; i++)
      if (std::abs(values[i][0] - expected[i]) > 0.001)
        TEST_FAILED("FlightRouteValues with one height: value " + Convert(i) + " should be " +
                    Convert(expected[i]) + ", not " + Convert(values[i][0]));

    // One point and time, several heights
    values = info.FlightRouteValues({60, 100, 150}, {points[2]}, {times[0]});
    if (values.NX() != 3 || values.NY() != 1)
      TEST_FAILED("FlightRouteValues should return a 3x1 matrix for 3 heights and one point");
    for (std::size_t i = 0; i < 3; i++)
      if (std::abs(values[i][0] - 23) > 0.001)
        TEST_FAILED("FlightRouteValues with one point: value " + Convert(i) +
                    " should be 23, not " + Convert(values[i][0]));
  }

  {
    auto data = TestQueryData::Create({kFmiTemperature}, 3, 3, 2, {1000, 850, 700});
    NFmiFastQueryInfo info(data.get());
    info.First();
    fillcolumnsandrows(info);
    info.First();

    auto values = info.FlightRouteValuesLogP({850}, points, times);
    if (values.NX() != 3 || values.NY() != 1)
      TEST_FAILED("FlightRouteValuesLogP should return a 3x1 matrix for one pressure and 3 points");
    for (std::size_t i = 0; i < 3; i++)
      if (std::abs(values[i][0] - expected[i]) > 0.001)
        TEST_FAILED("FlightRouteValuesLogP with one pressure: value " + Convert(i) +
                    " should be " + Convert(expected[i]) + ", not " + Convert(values[i][0]));

    values = info.FlightRouteValuesLogP({900, 850, 750}, {points[2]}, {times[0]});
    if (values.NX() != 3 || values.NY() != 1)
      TEST_FAILED("FlightRouteValuesLogP should return a 3x1 matrix for 3 pressures and one point");
    for (std::size_t i = 0; i < 3; i++)
      if (std::abs(values[i][0] - 23) > 0.001)
        TEST_FAILED("FlightRouteValuesLogP with one point: value " + Convert(i) +
                    " should be 23, not " + Convert(values[i][0]));
  }

  TEST_PASSED();
}

// ActivateParam must change the activity of the current parameter of the fast info

void activateparam()
{
  using NFmiStringTools::Convert;

  auto data = TestQueryData::Create({kFmiTemperature, kFmiPressure, kFmiHumidity}, 2, 2, 2);
  NFmiFastQueryInfo info(data.get());
  info.First();

  for (unsigned long idx = 0; idx < 3; idx++)
  {
    info.ParamIndex(idx);
    if (!info.ActivateParam(false))
      TEST_FAILED("ActivateParam(false) failed for parameter " + Convert(idx));
    for (unsigned long i = 0; i < 3; i++)
    {
      info.ParamIndex(i);
      if (info.IsActiveParam() != (i != idx))
        TEST_FAILED("Parameter " + Convert(i) + " should be " +
                    (i != idx ? "active" : "inactive") + " after deactivating parameter " +
                    Convert(idx));
    }
    info.ParamIndex(idx);
    info.ActivateParam(true);
    if (!info.IsActiveParam())
      TEST_FAILED("Parameter " + Convert(idx) + " should be active after ActivateParam(true)");
  }

  // The same directly for the parameter bag: the current parameter must not change
  NFmiParamBag bag = info.ParamBag();
  bag.Reset();
  bag.Next();
  if (!bag.SetActive(2, false))
    TEST_FAILED("NFmiParamBag::SetActive(2,false) failed");
  if (bag.Param(2)->IsActive())
    TEST_FAILED("Parameter 2 of the bag should be inactive after SetActive(2,false)");
  if (!bag.Param(0)->IsActive())
    TEST_FAILED("Parameter 0 of the bag should be active after SetActive(2,false)");
  if (bag.CurrentIndex() != 0)
    TEST_FAILED("SetActive(2,false) should not change the current parameter of the bag");
  if (bag.SetActive(3, false))
    TEST_FAILED("NFmiParamBag::SetActive(3,false) should fail for a bag of 3 parameters");

  TEST_PASSED();
}

// GetLevelToVec and its relatives must fail when the request is outside the data

void getleveltovec()
{
  auto data = TestQueryData::Create({kFmiTemperature}, 3, 3, 2);
  NFmiFastQueryInfo info(data.get());
  info.First();
  fillcolumnsandrows(info);
  info.First();

  std::vector<float> values;
  if (!info.GetLevelToVec(values))
    TEST_FAILED("GetLevelToVec failed for valid indexes");
  if (values.size() != 9 || values[0] != 0 || values[5] != 23 || values[8] != 26)
    TEST_FAILED("GetLevelToVec returned wrong values");

  if (!info.GetLevelToVecPartial(1, 1, 2, 2, values))
    TEST_FAILED("GetLevelToVecPartial failed for a valid subgrid");
  if (values.size() != 4 || values[0] != 13 || values[1] != 23 || values[2] != 16 ||
      values[3] != 26)
    TEST_FAILED("GetLevelToVecPartial returned wrong values");

  // The last row is 2, row 3 is outside the data
  if (info.GetLevelToVecPartial(0, 2, 2, 3, values))
    TEST_FAILED("GetLevelToVecPartial should fail when the last row is outside the grid");

  // An invalid time index makes the start index invalid
  info.ResetTime();
  if (info.GetLevelToVec(values))
    TEST_FAILED("GetLevelToVec should fail when the time index is invalid");
  if (info.GetLevelToVecPartial(0, 0, 1, 1, values))
    TEST_FAILED("GetLevelToVecPartial should fail when the time index is invalid");
  if (info.GetCube(values))
    TEST_FAILED("GetCube should fail when the time index is invalid");
  if (info.SetLevelFromVec(std::vector<float>(9, 1.0F)))
    TEST_FAILED("SetLevelFromVec should fail when the time index is invalid");

  TEST_PASSED();
}

// Cached time interpolation of wind direction must agree with the non-cached one

void cachedwinddirection()
{
  using NFmiStringTools::Convert;

  auto data = TestQueryData::Create({kFmiWindSpeedMS, kFmiWindDirection}, 2, 2, 2);
  NFmiFastQueryInfo info(data.get());

  for (info.ResetLocation(); info.NextLocation();)
  {
    info.Param(kFmiWindSpeedMS);
    info.TimeIndex(0);
    info.FloatValue(5);
    info.TimeIndex(1);
    info.FloatValue(5);
    info.Param(kFmiWindDirection);
    info.TimeIndex(0);
    info.FloatValue(0);
    info.TimeIndex(1);
    info.FloatValue(90);
  }

  // A quarter of the way from direction 0 to direction 90 with equal speeds
  const float expected = 18.435F;

  NFmiMetTime t = TestQueryData::Time(15);
  info.First();
  info.Param(kFmiWindDirection);

  float value = info.InterpolatedValue(t);
  if (std::abs(value - expected) > 0.01)
    TEST_FAILED("InterpolatedValue should be 18.435, not " + Convert(value));

  info.First();
  info.Param(kFmiWindDirection);
  NFmiTimeCache cache = info.CalcTimeCache(t);
  value = info.CachedInterpolation(cache);
  if (std::abs(value - expected) > 0.01)
    TEST_FAILED("CachedInterpolation should be 18.435, not " + Convert(value));

  TEST_PASSED();
}

// GetLevelIndex must find every level of descending and ascending pressure level data

void levelindexpressurelevels()
{
  using NFmiStringTools::Convert;

  for (bool descending : {true, false})
  {
    std::vector<float> levels{1000, 850, 500, 300};
    if (!descending)
      levels = {300, 500, 850, 1000};
    auto data = TestQueryData::Create({kFmiTemperature}, 2, 2, 2, levels);
    NFmiFastQueryInfo info(data.get());
    const std::string name = (descending ? "descending" : "ascending");
    // The first level of ascending data is not found (an older known limitation), so start
    // from the second level for it
    for (std::size_t i = (descending ? 0 : 1); i < levels.size(); i++)
    {
      double pind = -1;
      if (!info.GetLevelIndex(NFmiPoint(20, 60), TestQueryData::FirstTime(), levels[i], pind))
        TEST_FAILED("Level " + Convert(levels[i]) + " of " + name + " data was not found");
      if (std::abs(pind - static_cast<double>(i)) > 1e-6)
        TEST_FAILED("Level index of " + Convert(levels[i]) + " in " + name + " data should be " +
                    Convert(i) + ", not " + Convert(pind));
    }
    double pind = -1;
    const float above = (descending ? levels.back() : levels.front()) - 1;
    if (info.GetLevelIndex(NFmiPoint(20, 60), TestQueryData::FirstTime(), above, pind))
      TEST_FAILED("Pressure " + Convert(above) + " above the " + name + " data should not be found");
  }
  TEST_PASSED();
}

// Wind direction interpolation must not need wind speeds

void winddirectionwithoutspeed()
{
  using NFmiStringTools::Convert;

  // Without a wind speed parameter, with missing wind speeds, and the same with a time list
  for (int variant = 0; variant < 4; variant++)
  {
    std::vector<FmiParameterName> params{kFmiWindDirection};
    if (variant % 2 == 1)
      params.push_back(kFmiWindSpeedMS);
    const bool timelist = (variant >= 2);
    auto data = TestQueryData::Create(params, 2, 2, 2, {}, kFmiPressureLevel, timelist);
    NFmiFastQueryInfo info(data.get());
    const std::string name =
        std::string(variant % 2 == 1 ? "with missing speeds" : "without speed") +
        (timelist ? " (time list)" : "");

    // Directions 80 and 100 in the columns at the first time, 170 and 190 at the second time
    info.First();
    info.Param(kFmiWindDirection);
    for (info.ResetTime(); info.NextTime();)
      for (info.ResetLocation(); info.NextLocation();)
        info.FloatValue(80.0F + 20 * (info.LocationIndex() % 2) + 90 * info.TimeIndex());

    const NFmiMetTime t1 = TestQueryData::Time(0);
    const NFmiMetTime halftime = TestQueryData::Time(30);
    const NFmiPoint middle(20.5, 60.5);

    info.First();
    info.Param(kFmiWindDirection);

    // Time interpolation at a grid point: between 80 and 170
    float value = info.InterpolatedValue(halftime);
    if (std::abs(value - 125) > 0.01)
      TEST_FAILED("Time interpolated direction " + name + " should be 125, not " + Convert(value));
    NFmiTimeCache timecache = info.CalcTimeCache(halftime);
    value = info.CachedInterpolation(timecache);
    if (std::abs(value - 125) > 0.01)
      TEST_FAILED("Cached time interpolated direction " + name + " should be 125, not " +
                  Convert(value));

    // Space interpolation at the first time: between 80 and 100
    info.TimeIndex(0);
    value = info.InterpolatedValue(middle);
    if (std::abs(value - 90) > 0.01)
      TEST_FAILED("Space interpolated direction " + name + " should be 90, not " + Convert(value));
    value = info.CachedInterpolation(info.CalcLocationCache(middle));
    if (std::abs(value - 90) > 0.01)
      TEST_FAILED("Cached space interpolated direction " + name + " should be 90, not " +
                  Convert(value));
    value = info.InterpolatedValue(middle, t1, 360);
    if (std::abs(value - 90) > 0.01)
      TEST_FAILED("Interpolated direction " + name + " at the first time should be 90, not " +
                  Convert(value));

    // Both: between 80, 100, 170 and 190
    value = info.InterpolatedValue(middle, halftime, 360);
    if (std::abs(value - 135) > 0.01)
      TEST_FAILED("Interpolated direction " + name + " between the times should be 135, not " +
                  Convert(value));
    value = info.CachedInterpolation(info.CalcLocationCache(middle), timecache);
    if (std::abs(value - 135) > 0.01)
      TEST_FAILED("Cached interpolated direction " + name + " between the times should be 135, " +
                  "not " + Convert(value));
  }

  TEST_PASSED();
}

// Interpolation on the east edge of the grid must use the last column only

void eastedge()
{
  using NFmiStringTools::Convert;

  // On the last column (20) half way between rows 0 and 1: (20 + 23)/2
  const float expected = 21.5F;
  const NFmiPoint latlon(22, 60.5);

  {
    auto data =
        TestQueryData::Create({kFmiTemperature, kFmiWindSpeedMS, kFmiWindDirection}, 3, 3, 2);
    NFmiFastQueryInfo info(data.get());
    info.First();
    info.Param(kFmiTemperature);
    fillcolumnsandrows(info);
    info.Param(kFmiWindDirection);
    fillcolumnsandrows(info);
    // Wind speed is missing at column 1 on rows 0 and 1, which must not matter
    // on the last column or on the last row
    info.Param(kFmiWindSpeedMS);
    fillcolumnsandrows(info);
    info.FirstLevel();
    for (info.ResetTime(); info.NextTime();)
      for (unsigned long i = 1; i < 6; i += 3)
      {
        info.LocationIndex(i);
        info.FloatValue(kFloatMissing);
      }

    info.First();
    info.Param(kFmiTemperature);

    float value = info.InterpolatedValue(latlon, TestQueryData::Time(30), 360);
    if (std::abs(value - expected) > 0.001)
      TEST_FAILED("InterpolatedValue(latlon,time) should be 21.5 on the east edge, not " +
                  Convert(value));

    info.First();
    info.Param(kFmiTemperature);
    value = info.FastPressureLevelValue(2.0, 0.5);
    if (std::abs(value - expected) > 0.001)
      TEST_FAILED("FastPressureLevelValue(2,0.5) should be 21.5 on the east edge, not " +
                  Convert(value));

    // The wind speeds must be read from the same points as the directions
    info.First();
    info.Param(kFmiWindDirection);
    value = info.InterpolatedValue(latlon, TestQueryData::Time(30), 360);
    if (std::abs(value - expected) > 0.001)
      TEST_FAILED("Wind direction should be 21.5 on the east edge, not " + Convert(value));

    // On the last row half way between columns 1 and 2: directions 16 and 26
    info.First();
    info.Param(kFmiWindDirection);
    value = info.InterpolatedValue(NFmiPoint(21.5, 62), TestQueryData::Time(30), 360);
    if (std::abs(value - 21) > 0.001)
      TEST_FAILED("Wind direction should be 21 on the north edge, not " + Convert(value));
  }

  {
    auto data = TestQueryData::Create({kFmiTemperature}, 3, 3, 2, {50, 100, 200}, kFmiHeight);
    NFmiFastQueryInfo info(data.get());
    info.First();
    fillcolumnsandrows(info);
    info.First();
    float value = info.HeightValue(100, latlon);
    if (std::abs(value - expected) > 0.001)
      TEST_FAILED("HeightValue(height,latlon) should be 21.5 on the east edge, not " +
                  Convert(value));
  }

  {
    auto data = TestQueryData::Create({kFmiTemperature}, 3, 3, 2, {1000, 850, 700});
    NFmiFastQueryInfo info(data.get());
    info.First();
    fillcolumnsandrows(info);
    info.First();
    NFmiLocationCache cache = info.CalcLocationCache(latlon);
    float value = info.CachedPressureLevelValue(850, cache);
    if (std::abs(value - expected) > 0.001)
      TEST_FAILED("CachedPressureLevelValue should be 21.5 on the east edge, not " +
                  Convert(value));
  }

  TEST_PASSED();
}

// Values() for a coordinate matrix must interpolate in time without a time range limit

void valuesbetweentimes()
{
  using NFmiStringTools::Convert;

  Fmi::CoordinateMatrix coords(2, 2, 20.25, 60.25, 20.75, 60.75);
  NFmiMetTime t = TestQueryData::Time(30);

  for (int pass = 0; pass < 2; pass++)
  {
    bool timelist = (pass == 1);
    auto data = TestQueryData::Create({kFmiTemperature}, 2, 2, 2, {}, kFmiPressureLevel, timelist);
    NFmiFastQueryInfo info(data.get());
    info.First();
    for (info.ResetTime(); info.NextTime();)
      for (info.ResetLocation(); info.NextLocation();)
        info.FloatValue(5);
    info.First();

    auto values = info.Values(coords, t, kFloatMissing, kFloatMissing);
    if (values.NX() != 2 || values.NY() != 2)
      TEST_FAILED("Values() should return a 2x2 matrix");
    for (std::size_t j = 0; j < 2; j++)
      for (std::size_t i = 0; i < 2; i++)
        if (values[i][j] != 5)
          TEST_FAILED(std::string("Values() between time steps should be 5 for ") +
                      (timelist ? "time list" : "time bag") + " data, not " +
                      Convert(values[i][j]));
  }

  TEST_PASSED();
}

// GetInterpolatedLevel must not return values left from an earlier call for other data

void getinterpolatedlevel()
{
  using NFmiStringTools::Convert;

  auto data1 = TestQueryData::Create({kFmiTemperature}, 3, 3, 2);
  NFmiFastQueryInfo info1(data1.get());
  info1.First();
  for (info1.ResetTime(); info1.NextTime();)
    for (info1.ResetLocation(); info1.NextLocation();)
      info1.FloatValue(5);
  info1.First();

  std::vector<float> values;
  info1.GetInterpolatedLevel(values, TestQueryData::Time(30));
  if (values.size() != 9)
    TEST_FAILED("GetInterpolatedLevel should return 9 values");
  for (auto value : values)
    if (value != 5)
      TEST_FAILED("GetInterpolatedLevel should return 5 between the time steps, not " +
                  Convert(value));

  // Other data with missing values only, and a time outside the data
  auto data2 = TestQueryData::Create({kFmiTemperature}, 3, 3, 2);
  NFmiFastQueryInfo info2(data2.get());
  info2.First();
  info2.GetInterpolatedLevel(values, TestQueryData::Time(90));
  if (values.size() != 9)
    TEST_FAILED("GetInterpolatedLevel should return 9 values");
  for (auto value : values)
    if (value != kFloatMissing)
      TEST_FAILED("GetInterpolatedLevel should return missing values outside the times, not " +
                  Convert(value));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

//! Height level data with the given heights, the temperature is ten times the height
std::unique_ptr<NFmiQueryData> heightleveldata(const std::vector<float>& heights)
{
  auto data = TestQueryData::Create({kFmiTemperature}, 2, 2, 1, heights, kFmiHeight);
  NFmiFastQueryInfo info(data.get());
  info.First();
  for (info.ResetLevel(); info.NextLevel();)
    for (info.ResetLocation(); info.NextLocation();)
      info.FloatValue(10 * heights[info.LevelIndex()]);
  return data;
}

// A height equal to the first or the last level used to give a missing value

void heightvalue_at_levels()
{
  using NFmiStringTools::Convert;

  const std::vector<std::vector<float>> levelsets = {{50, 100, 200}, {200, 100, 50}};
  const std::vector<float> heights = {50, 75, 100, 150, 200};

  for (const auto& levels : levelsets)
  {
    auto data = heightleveldata(levels);
    NFmiFastQueryInfo info(data.get());
    info.First();
    const std::string order = (levels[0] < levels[1] ? "rising" : "descending");

    for (auto height : heights)
    {
      float value = info.HeightValue(height);
      if (value != 10 * height)
        TEST_FAILED("HeightValue(" + Convert(height) + ") should be " + Convert(10 * height) +
                    " for " + order + " levels, not " + Convert(value));
    }
    for (float height : {49.F, 201.F})
    {
      float value = info.HeightValue(height);
      if (value != kFloatMissing)
        TEST_FAILED("HeightValue(" + Convert(height) + ") should be missing for " + order +
                    " levels, not " + Convert(value));
    }
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// A level whose height is missing used to be taken as a level at the height 32700

void heightvalue_missing_height()
{
  using NFmiStringTools::Convert;

  const std::vector<float> heights = {50, 100, kFloatMissing, 400, 800};

  auto data = TestQueryData::Create(
      {kFmiTemperature, kFmiGeomHeight}, 2, 2, 1, {1, 2, 3, 4, 5}, kFmiHybridLevel);
  {
    NFmiFastQueryInfo info(data.get());
    info.First();
    for (info.ResetLevel(); info.NextLevel();)
      for (info.ResetLocation(); info.NextLocation();)
      {
        info.Param(kFmiGeomHeight);
        info.FloatValue(heights[info.LevelIndex()]);
        info.Param(kFmiTemperature);
        info.FloatValue(1000 * (info.LevelIndex() + 1));
      }
  }

  NFmiFastQueryInfo info(data.get());
  info.First();
  info.Param(kFmiTemperature);

  float value = info.HeightValue(75);
  if (value != 1500)
    TEST_FAILED("HeightValue(75) should be 1500, not " + Convert(value));
  value = info.HeightValue(600);
  if (value != 4500)
    TEST_FAILED("HeightValue(600) should be 4500, not " + Convert(value));

  // Between the levels at 100 and 400 the level in between has an unknown height
  value = info.HeightValue(300);
  if (value != kFloatMissing)
    TEST_FAILED("HeightValue(300) should be missing next to a level without a height, not " +
                Convert(value));
  value = info.HeightValue(150);
  if (value != kFloatMissing)
    TEST_FAILED("HeightValue(150) should be missing next to a level without a height, not " +
                Convert(value));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// Between the last column (350E) and the first column (0E) of a global grid a value was
// available at the time steps but not between them

void globalseam()
{
  using NFmiStringTools::Convert;

  NFmiParamBag pbag;
  pbag.Add(NFmiDataIdent(NFmiParam(kFmiTemperature,
                                   "linear",
                                   kFloatMissing,
                                   kFloatMissing,
                                   kFloatMissing,
                                   kFloatMissing,
                                   "%.1f",
                                   kLinearly)));
  pbag.Add(NFmiDataIdent(NFmiParam(kFmiPressure,
                                   "nearest",
                                   kFloatMissing,
                                   kFloatMissing,
                                   kFloatMissing,
                                   kFloatMissing,
                                   "%.1f",
                                   kNearestPoint)));
  for (auto id : {kFmiWindDirection, kFmiWindSpeedMS})
    pbag.Add(NFmiDataIdent(NFmiParam(id,
                                     "wind",
                                     kFloatMissing,
                                     kFloatMissing,
                                     kFloatMissing,
                                     kFloatMissing,
                                     "%.1f",
                                     kLinearly)));
  NFmiParamDescriptor pdesc(pbag);
  NFmiMetTime t1 = TestQueryData::Time(0);
  NFmiMetTime t2 = TestQueryData::Time(60);
  NFmiTimeDescriptor tdesc(t1, NFmiTimeBag(t1, t2, 60));
  NFmiLatLonArea area(NFmiPoint(0, -90), NFmiPoint(350, 90));
  NFmiGrid grid(&area, 36, 19);
  NFmiHPlaceDescriptor hdesc(grid);
  NFmiVPlaceDescriptor vdesc;
  NFmiQueryInfo qinfo(pdesc, tdesc, hdesc, vdesc);
  std::unique_ptr<NFmiQueryData> data(NFmiQueryDataUtil::CreateEmptyData(qinfo));

  // The value is 100 + longitude/10 + 10 * time index: 135 at 350E and 100 at 0E at the first time.
  // The wind does not change in time.
  NFmiFastQueryInfo info(data.get());
  for (info.ResetParam(); info.NextParam();)
    for (info.ResetTime(); info.NextTime();)
      for (info.ResetLocation(); info.NextLocation();)
      {
        if (info.Param().GetParamIdent() == kFmiWindDirection)
          info.FloatValue(info.LatLon().X() / 5 + info.LatLon().Y() / 9);
        else if (info.Param().GetParamIdent() == kFmiWindSpeedMS)
          info.FloatValue(3 + info.LatLon().X() / 50);
        else
          info.FloatValue(100 + info.LatLon().X() / 10 + 10 * info.TimeIndex());
      }

  const NFmiMetTime halftime = TestQueryData::Time(30);

  info.First();
  info.Param(kFmiTemperature);

  float value = info.InterpolatedValue(NFmiPoint(352, 5), t1, 360);
  if (std::abs(value - 128) > 1e-3)
    TEST_FAILED("Temperature at 352E at the first time should be 128, not " + Convert(value));
  value = info.InterpolatedValue(NFmiPoint(352, 5), halftime, 360);
  if (std::abs(value - 133) > 1e-3)
    TEST_FAILED("Temperature at 352E between the times should be 133, not " + Convert(value));
  value = info.InterpolatedValue(NFmiPoint(-2.5, 5), halftime, 360);
  if (std::abs(value - 113.75) > 1e-3)
    TEST_FAILED("Temperature at 2.5W between the times should be 113.75, not " + Convert(value));
  value = info.InterpolatedValue(NFmiPoint(345, 5), halftime, 360);
  if (std::abs(value - 139.5) > 1e-3)
    TEST_FAILED("Temperature at 345E between the times should be 139.5, not " + Convert(value));

  // The wind direction is the mean of unit vectors. The result at the time step comes from
  // the cached interpolation, which handles the seam.

  info.Param(kFmiWindDirection);
  float expected = info.InterpolatedValue(NFmiPoint(357, 5), t1, 360);
  if (expected == kFloatMissing || expected < 0 || expected > 70)
    TEST_FAILED("Wind direction at 357E at the first time should be 0...70, not " +
                Convert(expected));
  value = info.InterpolatedValue(NFmiPoint(357, 5), halftime, 360);
  if (std::abs(value - expected) > 1e-3)
    TEST_FAILED("Wind direction at 357E between the times should be " + Convert(expected) +
                ", not " + Convert(value));

  // A parameter which is not interpolated in space gets the value of the nearest column

  info.Param(kFmiPressure);
  float east = info.InterpolatedValue(NFmiPoint(350, 10), halftime, 360);
  float west = info.InterpolatedValue(NFmiPoint(0, 10), halftime, 360);
  if (east == kFloatMissing || west == kFloatMissing || east == west)
    TEST_FAILED("Pressure at 350E and 0E should be different valid values");
  value = info.InterpolatedValue(NFmiPoint(352, 9), halftime, 360);
  if (value != east)
    TEST_FAILED("Pressure at 352E between the times should be " + Convert(east) + ", not " +
                Convert(value));
  value = info.InterpolatedValue(NFmiPoint(358, 11), halftime, 360);
  if (value != west)
    TEST_FAILED("Pressure at 358E between the times should be " + Convert(west) + ", not " +
                Convert(value));

  // The same with the cached interpolation

  NFmiTimeCache timecache = info.CalcTimeCache(halftime);
  east = info.CachedInterpolation(info.CalcLocationCache(NFmiPoint(350, 10)), timecache);
  west = info.CachedInterpolation(info.CalcLocationCache(NFmiPoint(0, 10)), timecache);
  if (east == kFloatMissing || west == kFloatMissing || east == west)
    TEST_FAILED("Cached pressure at 350E and 0E should be different valid values");
  value = info.CachedInterpolation(info.CalcLocationCache(NFmiPoint(352, 9)), timecache);
  if (value != east)
    TEST_FAILED("Cached pressure at 352E between the times should be " + Convert(east) +
                ", not " + Convert(value));
  value = info.CachedInterpolation(info.CalcLocationCache(NFmiPoint(358, 11)), timecache);
  if (value != west)
    TEST_FAILED("Cached pressure at 358E between the times should be " + Convert(west) +
                ", not " + Convert(value));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// InterpolatedValue(latlon, time, range) between the time steps projects the point once, also
// for nearest point parameters and in the global seam

namespace
{
class LocationCountingInfo : public NFmiFastQueryInfo
{
 public:
  using NFmiFastQueryInfo::Location;
  using NFmiFastQueryInfo::NFmiFastQueryInfo;
  bool Location(const NFmiPoint& theLonLatPoint, NFmiPoint* theGridPoint = nullptr) override
  {
    ++count;
    return NFmiFastQueryInfo::Location(theLonLatPoint, theGridPoint);
  }
  int count = 0;
};
}  // namespace

void globalseam_projections()
{
  using NFmiStringTools::Convert;

  NFmiParamBag pbag;
  pbag.Add(NFmiDataIdent(NFmiParam(kFmiTemperature,
                                   "linear",
                                   kFloatMissing,
                                   kFloatMissing,
                                   kFloatMissing,
                                   kFloatMissing,
                                   "%.1f",
                                   kLinearly)));
  pbag.Add(NFmiDataIdent(NFmiParam(kFmiPressure,
                                   "nearest",
                                   kFloatMissing,
                                   kFloatMissing,
                                   kFloatMissing,
                                   kFloatMissing,
                                   "%.1f",
                                   kNearestPoint)));
  NFmiParamDescriptor pdesc(pbag);
  NFmiMetTime t1 = TestQueryData::Time(0);
  NFmiMetTime t2 = TestQueryData::Time(60);
  NFmiTimeDescriptor tdesc(t1, NFmiTimeBag(t1, t2, 60));
  NFmiLatLonArea area(NFmiPoint(0, -90), NFmiPoint(350, 90));
  NFmiGrid grid(&area, 36, 19);
  NFmiHPlaceDescriptor hdesc(grid);
  NFmiVPlaceDescriptor vdesc;
  NFmiQueryInfo qinfo(pdesc, tdesc, hdesc, vdesc);
  std::unique_ptr<NFmiQueryData> data(NFmiQueryDataUtil::CreateEmptyData(qinfo));

  LocationCountingInfo info(data.get());
  for (info.ResetParam(); info.NextParam();)
    for (info.ResetTime(); info.NextTime();)
      for (info.ResetLocation(); info.NextLocation();)
        info.FloatValue(100 + info.LatLon().X() / 10 + 10 * info.TimeIndex());

  const NFmiMetTime halftime = TestQueryData::Time(30);
  struct Case
  {
    FmiParameterName param;
    double lon, lat;
    float expected;
  };
  // The nearest point parameter takes the value of the later time
  const Case cases[] = {{kFmiPressure, 101, 10, 120},  // nearest point 100E
                        {kFmiPressure, 352, 9, 145},   // seam, nearest point 350E
                        {kFmiPressure, 358, 11, 110},  // seam, nearest point 0E
                        {kFmiTemperature, 105, 10, 115.5},
                        {kFmiTemperature, 352, 5, 133}};  // seam
  info.First();
  for (const auto& c : cases)
  {
    info.Param(c.param);
    info.count = 0;
    float value = info.InterpolatedValue(NFmiPoint(c.lon, c.lat), halftime, 360);
    if (std::abs(value - c.expected) > 1e-3)
      TEST_FAILED("Value at " + Convert(c.lon) + "," + Convert(c.lat) + " should be " +
                  Convert(c.expected) + ", not " + Convert(value));
    if (info.count != 1)
      TEST_FAILED("The point " + Convert(c.lon) + "," + Convert(c.lat) +
                  " should be projected once, not " + Convert(info.count) + " times");
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// The seam of a global grid is between its last and first column wherever the grid begins,
// and whether the grid reaches the poles or not. Only a grid beginning from the point 0,-90
// had values in the seam.

void globalseam_anywhere()
{
  using NFmiStringTools::Convert;

  struct Point
  {
    double lon, lat;
    float expected;
  };

  struct Case
  {
    const char* name;
    NFmiPoint bottomleft, topright;
    unsigned long ny;
    std::vector<Point> points;
  };

  // The value is 100 + longitude/10, and the columns are 10 degrees apart
  const std::vector<Case> cases = {
      {"a grid from the antimeridian",
       NFmiPoint(-180, -90),
       NFmiPoint(170, 90),
       19,
       {{165, 5, 116.5},     // between 160E and 170E
        {175, 5, 99.5},      // seam, between 170E (117) and 180W (82)
        {172.5, 5, 108.25},  // seam, a quarter of the way
        {180, 5, 82},        // seam, the antimeridian as an eastern longitude
        {-175, 5, 82.5}}},   // between 180W and 170W
      {"a grid from Greenwich between 60S and 60N",
       NFmiPoint(0, -60),
       NFmiPoint(350, 60),
       13,
       {{345, 5, 134.5},             // between 340E and 350E
        {355, 5, 117.5},             // seam, between 350E (135) and 0E (100)
        {-2.5, 5, 108.75},           // seam, as a western longitude
        {5, 5, 100.5},               // between 0E and 10E
        {355, 70, kFloatMissing}}},  // north of the grid at the seam
      {"a grid from 175W to 175E",
       NFmiPoint(-175, -85),
       NFmiPoint(175, 85),
       18,
       {{178, 5, 107},    // seam, east of the last column: between 175E (117.5) and 175W (82.5)
        {180, 5, 100},    // seam, the antimeridian
        {-180, 5, 100},   // seam, the antimeridian as a western longitude
        {-178, 5, 93}}},  // seam, west of the first column
      {"a grid from 5E to 355E",
       NFmiPoint(5, -85),
       NFmiPoint(355, 85),
       18,
       {{358, 5, 125},   // seam, east of the last column: between 355E (135.5) and 5E (100.5)
        {-2, 5, 125},    // the same point as a western longitude
        {2, 5, 111}}}};  // seam, west of the first column

  std::string msg;

  for (const auto& c : cases)
  {
    NFmiParamBag pbag;
    pbag.Add(NFmiDataIdent(NFmiParam(kFmiTemperature,
                                     "linear",
                                     kFloatMissing,
                                     kFloatMissing,
                                     kFloatMissing,
                                     kFloatMissing,
                                     "%.1f",
                                     kLinearly)));
    NFmiParamDescriptor pdesc(pbag);
    NFmiMetTime t1 = TestQueryData::Time(0);
    NFmiMetTime t2 = TestQueryData::Time(60);
    NFmiTimeDescriptor tdesc(t1, NFmiTimeBag(t1, t2, 60));
    NFmiLatLonArea area(c.bottomleft, c.topright);
    NFmiGrid grid(&area, 36, c.ny);
    NFmiHPlaceDescriptor hdesc(grid);
    NFmiVPlaceDescriptor vdesc;
    NFmiQueryInfo qinfo(pdesc, tdesc, hdesc, vdesc);
    std::unique_ptr<NFmiQueryData> data(NFmiQueryDataUtil::CreateEmptyData(qinfo));

    NFmiFastQueryInfo info(data.get());
    for (info.ResetParam(); info.NextParam();)
      for (info.ResetTime(); info.NextTime();)
        for (info.ResetLocation(); info.NextLocation();)
          info.FloatValue(100 + info.LatLon().X() / 10);

    info.First();
    info.Param(kFmiTemperature);

    for (const auto& p : c.points)
    {
      float value = info.InterpolatedValue(NFmiPoint(p.lon, p.lat), t1, 360);
      if (std::abs(value - p.expected) > 1e-3)
        msg += std::string("\n\t") + c.name + ": the value at " + Convert(p.lon) + "," +
               Convert(p.lat) + " should be " + Convert(p.expected) + ", not " + Convert(value);

      // Between the time steps the point takes another route to the seam
      value = info.InterpolatedValue(NFmiPoint(p.lon, p.lat), TestQueryData::Time(30), 360);
      if (std::abs(value - p.expected) > 1e-3)
        msg += std::string("\n\t") + c.name + ": the value between the times at " + Convert(p.lon) +
               "," + Convert(p.lat) + " should be " + Convert(p.expected) + ", not " +
               Convert(value);
    }
  }

  if (!msg.empty())
    TEST_FAILED(msg);

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// The seam of a global grid is interpolated as inside the grid also for the combined parameters
// and their sub parameters. The weather and its sub parameters were missing in the seam, as was
// any parameter at the grid points of the first column, and a point halfway between the columns
// got the value of the western column when inside the grid it gets the value of the eastern one.

namespace
{
// A global grid of the parameters of hiladata.sqd, the weather and the wind included, from the
// given longitude. The values depend on the longitude and the time only, the same at the
// same longitude in any grid.

std::unique_ptr<NFmiQueryData> CombinedGlobalData(double theFirstLongitude)
{
  NFmiQueryData source("data/hiladata.sqd");
  NFmiParamDescriptor pdesc(source.Info()->ParamDescriptor());
  NFmiMetTime t1 = TestQueryData::Time(0);
  NFmiMetTime t2 = TestQueryData::Time(60);
  NFmiTimeDescriptor tdesc(t1, NFmiTimeBag(t1, t2, 60));
  NFmiLatLonArea area(NFmiPoint(theFirstLongitude, -90), NFmiPoint(theFirstLongitude + 350, 90));
  NFmiGrid grid(&area, 36, 19);
  NFmiHPlaceDescriptor hdesc(grid);
  NFmiVPlaceDescriptor vdesc;
  NFmiQueryInfo qinfo(pdesc, tdesc, hdesc, vdesc);
  std::unique_ptr<NFmiQueryData> data(NFmiQueryDataUtil::CreateEmptyData(qinfo));

  NFmiFastQueryInfo info(data.get());
  const double version = info.InfoVersion();
  for (info.ResetTime(); info.NextTime();)
    for (info.ResetLocation(); info.NextLocation();)
    {
      double lon = std::round(info.LatLon().X());
      if (lon < 0)
        lon += 360;
      const int t = static_cast<int>(info.TimeIndex());

      info.Param(kFmiTemperature);
      info.FloatValue(100 + lon / 10 + 10 * t);

      NFmiTotalWind wind(static_cast<float>(std::fmod(lon + 20 * t + 90, 360.)),
                         static_cast<float>(3 + lon / 50 + t),
                         kFmiDirectionAndSpeed,
                         version);
      info.Param(kFmiTotalWindMS);
      info.FloatValue(wind.TransformedFloatValue());

      NFmiWeatherAndCloudiness weather(version);
      weather.SubValue(lon / 3.5, kFmiTotalCloudCover);
      weather.SubValue(lon / 7 + 20 * t, kFmiMiddleAndLowCloudCover);
      weather.SubValue(lon / 100, kFmiPrecipitation1h);
      weather.SubValue(lon >= 300 ? 1 : 0, kFmiPrecipitationForm);
      weather.SubValue(lon >= 340 ? 2 : 1, kFmiPrecipitationType);
      weather.SubValue(lon / 5, kFmiProbabilityThunderstorm);
      info.Param(kFmiWeatherAndCloudiness);
      info.FloatValue(weather.TransformedFloatValue());
    }
  return data;
}

bool SameValue(float theValue, float theExpected)
{
  // The interpolation weights of a point on a column in the seam may be off by 1e-13
  return theValue == theExpected ||
         std::abs(theValue - theExpected) <= 1e-6 * std::max(1.0F, std::abs(theExpected));
}
}  // namespace

void globalseam_combined()
{
  using NFmiStringTools::Convert;

  // The seam of grid A is between 350E and 0E, in grid B the same points are inside the grid
  auto dataA = CombinedGlobalData(0);
  auto dataB = CombinedGlobalData(-180);
  NFmiFastQueryInfo infoA(dataA.get());
  NFmiFastQueryInfo infoB(dataB.get());

  struct Point
  {
    double lonA, lonB, lat;
  };

  const std::vector<Point> points = {{355, -5, 5},
                                     {352.5, -7.5, 25},
                                     {-2.5, -2.5, 5},
                                     {360, 0, 0},    // at a grid point of the first column
                                     {360, 0, 45},   // on the first column between the rows
                                     {355, -5, 90},  // the north pole
                                     {357, -3, -90}};

  const std::vector<FmiParameterName> params = {kFmiTemperature,
                                                kFmiTotalWindMS,
                                                kFmiWindSpeedMS,
                                                kFmiWindDirection,
                                                kFmiWindVectorMS,
                                                kFmiWeatherAndCloudiness,
                                                kFmiTotalCloudCover,
                                                kFmiPrecipitation1h,
                                                kFmiMiddleAndLowCloudCover,
                                                kFmiPrecipitationForm,
                                                kFmiPrecipitationType,
                                                kFmiWeatherSymbol3,
                                                kFmiProbabilityThunderstorm};

  std::string msg;

  for (auto param : params)
    for (const auto& p : points)
      for (long minutes : {0L, 30L})
      {
        const NFmiMetTime t = TestQueryData::Time(minutes);
        const NFmiPoint pointA(p.lonA, p.lat);
        const NFmiPoint pointB(p.lonB, p.lat);

        infoA.First();
        infoB.First();
        if (!infoA.Param(param) || !infoB.Param(param))
          TEST_FAILED("Failed to set parameter " + Convert(static_cast<int>(param)));

        const std::string where = "parameter " + Convert(static_cast<int>(param)) + " at " +
                                  Convert(p.lonA) + "," + Convert(p.lat) + " at +" +
                                  Convert(minutes) + " minutes";

        float expected = infoB.InterpolatedValue(pointB, t, 360);
        float value = infoA.InterpolatedValue(pointA, t, 360);
        if (!SameValue(value, expected))
          msg += "\n\t" + where + ": " + Convert(value) + " instead of " + Convert(expected);

        // The cached interpolation, with and without the size of the source grid
        for (bool sized : {false, true})
        {
          auto cacheA =
              (sized ? infoA.CalcLocationCache(pointA, 36, 19) : infoA.CalcLocationCache(pointA));
          auto cacheB =
              (sized ? infoB.CalcLocationCache(pointB, 36, 19) : infoB.CalcLocationCache(pointB));
          expected = infoB.CachedInterpolation(cacheB, infoB.CalcTimeCache(t));
          value = infoA.CachedInterpolation(cacheA, infoA.CalcTimeCache(t));
          if (!SameValue(value, expected))
            msg += "\n\t" + where + ", cached" + (sized ? " with the grid size" : "") + ": " +
                   Convert(value) + " instead of " + Convert(expected);
        }
      }

  if (!msg.empty())
    TEST_FAILED(msg);

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// A point slightly outside the west or the south edge of a grid is accepted as a point on the
// edge. It got the value of the next column or row, since the position in the grid cell was taken
// from the floor of the grid coordinate while the cell began from the edge.

namespace
{
// A 10x10 grid whose values depend on the column and the row, and the temperatures also on the
// time and the height
std::unique_ptr<NFmiQueryData> EdgeTestData(const std::vector<float>& theHeights)
{
  auto data = TestQueryData::Create(
      {kFmiTemperature, kFmiWindDirection}, 10, 10, 2, theHeights, kFmiHeight);
  NFmiFastQueryInfo info(data.get());
  const auto xsize = info.Grid()->XNumber();
  for (info.ResetParam(); info.NextParam();)
    for (info.ResetLevel(); info.NextLevel();)
      for (info.ResetTime(); info.NextTime();)
        for (info.ResetLocation(); info.NextLocation();)
        {
          const auto column = info.LocationIndex() % xsize;
          const auto row = info.LocationIndex() / xsize;
          float value = 100 + 10 * column + row;
          if (info.Param().GetParamIdent() == kFmiTemperature)
          {
            value += 20 * info.TimeIndex();
            if (!theHeights.empty())
              value += info.Level()->LevelValue() / 100;
          }
          info.FloatValue(value);
        }
  return data;
}

// The value at a grid point at or just outside the edge given the value at the first grid point
double EdgeValue(const NFmiPoint& theGridPoint, double theFirstValue)
{
  return theFirstValue + 10 * std::max(0.0, theGridPoint.X()) + std::max(0.0, theGridPoint.Y());
}
}  // namespace

void gridedges()
{
  using NFmiStringTools::Convert;

  // Grid points just outside the west edge, the south edge and the south west corner
  const std::vector<NFmiPoint> points = {
      NFmiPoint(-0.00005, 0.5), NFmiPoint(0.5, -0.00005), NFmiPoint(-0.00005, -0.00005)};

  std::string msg;
  auto check = [&msg](const std::string& what, float value, double expected)
  {
    if (std::abs(value - expected) > 0.001)
      msg += "\n\t" + what + ": " + Convert(value) + " instead of " + Convert(expected);
  };

  auto surfaceData = EdgeTestData({});
  NFmiFastQueryInfo info(surfaceData.get());
  info.First();
  for (const auto& p : points)
  {
    const NFmiPoint latlon = info.Grid()->GridToLatLon(p);
    const std::string where = " at grid point " + Convert(p.X()) + "," + Convert(p.Y());

    info.Param(kFmiTemperature);
    for (long minutes : {0L, 30L})
    {
      const NFmiMetTime t = TestQueryData::Time(minutes);
      const double expected = EdgeValue(p, 100 + 20 * minutes / 60.0);
      const std::string what = "temperature" + where + " at +" + Convert(minutes) + " minutes";
      check(what, info.InterpolatedValue(latlon, t, 360), expected);
      for (bool sized : {false, true})
      {
        auto cache =
            (sized ? info.CalcLocationCache(latlon, 10, 10) : info.CalcLocationCache(latlon));
        check("cached " + what + (sized ? " with the grid size" : ""),
              info.CachedInterpolation(cache, info.CalcTimeCache(t)),
              expected);
      }
    }

    info.Param(kFmiWindDirection);
    info.Time(TestQueryData::Time(0));
    check("wind direction" + where, info.InterpolatedValue(latlon), EdgeValue(p, 100));

    info.Param(kFmiTemperature);
    check("temperature by the grid point" + where,
          info.FastPressureLevelValue(p.X(), p.Y()),
          EdgeValue(p, 100));
  }

  auto heightData = EdgeTestData({100, 500, 1000});
  NFmiFastQueryInfo hinfo(heightData.get());
  hinfo.First();
  hinfo.Param(kFmiTemperature);
  for (const auto& p : points)
    check("temperature at 300 m at grid point " + Convert(p.X()) + "," + Convert(p.Y()),
          hinfo.HeightValue(300, hinfo.Grid()->GridToLatLon(p), TestQueryData::Time(0), 360),
          EdgeValue(p, 103));

  if (!msg.empty())
    TEST_FAILED(msg);

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// A sub parameter of the weather which is interpolated by the weather, such as the precipitation
// form, gets the value of the nearest time from the cached interpolation between the time steps.
// The values of the sub parameter were interpolated as packed weathers, which gave numbers such
// as -1.6e29.

void combinedsubparam_cachedtime()
{
  using NFmiStringTools::Convert;

  auto data = CombinedGlobalData(-180);
  NFmiFastQueryInfo info(data.get());
  info.First();

  // The time between the time steps and the time step nearest to it
  const std::vector<std::pair<long, long>> times = {{20, 0}, {30, 0}, {40, 60}};

  std::string msg;
  for (auto param : {kFmiPrecipitationForm, kFmiWeatherSymbol3})
  {
    if (!info.Param(param))
      TEST_FAILED("Failed to set parameter " + Convert(static_cast<int>(param)));

    for (const auto& point : {NFmiPoint(-15, 5), NFmiPoint(-7.5, 25), NFmiPoint(10, 0)})
      for (bool sized : {false, true})
      {
        auto cache =
            (sized ? info.CalcLocationCache(point, 36, 19) : info.CalcLocationCache(point));
        for (const auto& [minutes, nearest] : times)
        {
          const float expected =
              info.CachedInterpolation(cache, info.CalcTimeCache(TestQueryData::Time(nearest)));
          const float value =
              info.CachedInterpolation(cache, info.CalcTimeCache(TestQueryData::Time(minutes)));
          if (value != expected)
            msg += "\n\tparameter " + Convert(static_cast<int>(param)) + " at " +
                   Convert(point.X()) + "," + Convert(point.Y()) + " at +" + Convert(minutes) +
                   " minutes" + (sized ? " with the grid size" : "") + ": " + Convert(value) +
                   " instead of " + Convert(expected);
        }
      }
  }

  if (!msg.empty())
    TEST_FAILED(msg);

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// The seam of a global grid is interpolated as inside the grid also at a pressure or at a
// height. The values were missing.

namespace
{
// A global grid of temperatures on the given levels from the given longitude. The values
// depend on the longitude, the time and the level only.

std::unique_ptr<NFmiQueryData> LevelGlobalData(FmiLevelType theLevelType, double theFirstLongitude)
{
  NFmiParamBag pbag;
  pbag.Add(NFmiDataIdent(NFmiParam(kFmiTemperature,
                                   "linear",
                                   kFloatMissing,
                                   kFloatMissing,
                                   kFloatMissing,
                                   kFloatMissing,
                                   "%.1f",
                                   kLinearly)));
  NFmiParamDescriptor pdesc(pbag);
  NFmiMetTime t1 = TestQueryData::Time(0);
  NFmiMetTime t2 = TestQueryData::Time(60);
  NFmiTimeDescriptor tdesc(t1, NFmiTimeBag(t1, t2, 60));
  NFmiLatLonArea area(NFmiPoint(theFirstLongitude, -90), NFmiPoint(theFirstLongitude + 350, 90));
  NFmiGrid grid(&area, 36, 19);
  NFmiHPlaceDescriptor hdesc(grid);
  NFmiLevelBag lbag;
  const auto levels = (theLevelType == kFmiPressureLevel ? std::vector<float>{1000, 850, 500}
                                                         : std::vector<float>{100, 500, 1000});
  for (auto level : levels)
    lbag.AddLevel(NFmiLevel(theLevelType, level));
  NFmiVPlaceDescriptor vdesc(lbag);
  NFmiQueryInfo qinfo(pdesc, tdesc, hdesc, vdesc);
  std::unique_ptr<NFmiQueryData> data(NFmiQueryDataUtil::CreateEmptyData(qinfo));

  NFmiFastQueryInfo info(data.get());
  for (info.ResetLevel(); info.NextLevel();)
    for (info.ResetTime(); info.NextTime();)
      for (info.ResetLocation(); info.NextLocation();)
      {
        double lon = std::round(info.LatLon().X());
        if (lon < 0)
          lon += 360;
        info.FloatValue(static_cast<float>(100 + lon / 10 + 10 * info.TimeIndex() +
                                           info.Level()->LevelValue() / 100));
      }
  return data;
}
}  // namespace

void globalseam_levels()
{
  using NFmiStringTools::Convert;

  struct Point
  {
    double lonA, lonB, lat;
  };

  const std::vector<Point> points = {
      {355, -5, 5}, {352.5, -7.5, 25}, {-2.5, -2.5, 5}, {360, 0, 0}, {360, 0, 45}, {355, -5, 90}};

  std::string msg;

  for (auto levelType : {kFmiPressureLevel, kFmiHeight})
  {
    // The seam of grid A is between 350E and 0E, in grid B the same points are inside the grid
    auto dataA = LevelGlobalData(levelType, 0);
    auto dataB = LevelGlobalData(levelType, -180);
    NFmiFastQueryInfo infoA(dataA.get());
    NFmiFastQueryInfo infoB(dataB.get());
    infoA.First();
    infoB.First();

    for (const auto& p : points)
      for (long minutes : {0L, 30L})
      {
        const NFmiMetTime t = TestQueryData::Time(minutes);
        const NFmiPoint pointA(p.lonA, p.lat);
        const NFmiPoint pointB(p.lonB, p.lat);
        const std::string where =
            std::string(levelType == kFmiPressureLevel ? "700 hPa" : "300 m") + " at " +
            Convert(p.lonA) + "," + Convert(p.lat) + " at +" + Convert(minutes) + " minutes";

        std::vector<std::pair<std::string, std::pair<float, float>>> values;
        if (levelType == kFmiPressureLevel)
        {
          values.push_back({"",
                            {infoA.PressureLevelValue(700, pointA, t, 360),
                             infoB.PressureLevelValue(700, pointB, t, 360)}});
          for (bool sized : {false, true})
          {
            auto cacheA =
                (sized ? infoA.CalcLocationCache(pointA, 36, 19) : infoA.CalcLocationCache(pointA));
            auto cacheB =
                (sized ? infoB.CalcLocationCache(pointB, 36, 19) : infoB.CalcLocationCache(pointB));
            values.push_back(
                {sized ? ", cached with the grid size" : ", cached",
                 {infoA.CachedPressureLevelValue(700, cacheA, infoA.CalcTimeCache(t)),
                  infoB.CachedPressureLevelValue(700, cacheB, infoB.CalcTimeCache(t))}});
          }
        }
        else
          values.push_back(
              {"",
               {infoA.HeightValue(300, pointA, t, 360), infoB.HeightValue(300, pointB, t, 360)}});

        for (const auto& [what, v] : values)
          if (v.first == kFloatMissing || std::abs(v.first - v.second) > 1e-4)
            msg += "\n\t" + where + what + ": " + Convert(v.first) + " instead of " +
                   Convert(v.second);
      }
  }

  if (!msg.empty())
    TEST_FAILED(msg);

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// A height cross section of the packed wind vector (speed * 100 + direction / 10) must interpolate
// the wind, not the packed number. The model level winds and heights are from the MEPS test data
// of the smartmet-test-data package.

void crosssectionwindvector()
{
  using NFmiStringTools::Convert;

  const std::string filename =
      "/usr/share/smartmet/test/data/meps_ml/202610150000_meps_ml_helsinki.sqd";
  NFmiQueryData meps(filename);
  NFmiFastQueryInfo src(&meps);
  src.First();
  const unsigned long nlevels = src.SizeLevels();
  std::vector<float> levels;
  for (src.ResetLevel(); src.NextLevel();)
    levels.push_back(src.Level()->LevelValue());

  // Heights and packed wind vectors of the first time at the first 2x2 points
  auto data =
      TestQueryData::Create({kFmiGeomHeight, kFmiWindVectorMS}, 2, 2, 1, levels, kFmiHybridLevel);
  NFmiFastQueryInfo info(data.get());
  info.First();
  for (unsigned long j = 0; j < 2; j++)
    for (unsigned long i = 0; i < 2; i++)
    {
      src.LocationIndex(j * src.GridXNumber() + i);
      info.LocationIndex(j * 2 + i);
      for (unsigned long k = 0; k < nlevels; k++)
      {
        src.LevelIndex(k);
        info.LevelIndex(k);
        src.Param(kFmiGeomHeight);
        info.Param(kFmiGeomHeight);
        info.FloatValue(src.FloatValue());
        src.Param(kFmiWindSpeedMS);
        float ws = src.FloatValue();
        src.Param(kFmiWindDirection);
        float wd = src.FloatValue();
        info.Param(kFmiWindVectorMS);
        info.FloatValue(std::round(ws) * 100 + std::round(wd / 10));
      }
    }

  // The first pair of adjacent levels at the first point whose speeds differ by an odd number,
  // their packed mean has a direction over 360 degrees
  info.Param(kFmiWindVectorMS);
  info.LocationIndex(0);
  float height = kFloatMissing;
  float wv1 = 0;
  float wv2 = 0;
  for (unsigned long k = 0; k + 1 < nlevels && height == kFloatMissing; k++)
  {
    info.LevelIndex(k);
    wv1 = info.FloatValue();
    info.LevelIndex(k + 1);
    wv2 = info.FloatValue();
    if ((static_cast<int>(wv1) / 100 + static_cast<int>(wv2) / 100) % 2 != 0)
    {
      info.Param(kFmiGeomHeight);
      info.LevelIndex(k);
      float h1 = info.FloatValue();
      info.LevelIndex(k + 1);
      float h2 = info.FloatValue();
      height = (h1 + h2) / 2;
      info.Param(kFmiWindVectorMS);
    }
  }
  if (height == kFloatMissing)
    TEST_FAILED("No suitable levels found in " + filename);

  info.First();
  info.Param(kFmiWindVectorMS);
  const std::vector<float> heights{height};
  const std::vector<NFmiPoint> points{info.LatLon(0)};
  NFmiDataMatrix<float> values =
      info.CrossSectionValues(TestQueryData::FirstTime(), heights, points);
  const float value = values[0][0];
  const float expected = static_cast<float>(NFmiInterpolation::WindVector(0.5, wv1, wv2));
  if (std::abs(value - expected) > 1e-3)
    TEST_FAILED("Wind vector between " + Convert(wv1) + " and " + Convert(wv2) + " at " +
                Convert(height) + " m should be " + Convert(expected) + ", not " + Convert(value));

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * The actual test suite
 */
// ----------------------------------------------------------------------

class tests : public tframe::tests
{
 public:
  tests()
  {
    qd.reset(new NFmiQueryData);
    qi.reset(new NFmiFastQueryInfo);
  }

  virtual ~tests()
  {
    qd.reset();
    qi.reset();
  }

 private:
  virtual const char* error_message_prefix() const { return "\n\t"; }
  void test(void)
  {
    TEST(reading);
    TEST(constructing);
    TEST(nextparam);
    TEST(nexttime);
    TEST(islocation);
    TEST(islevel);
    TEST(isarea);
    TEST(isgrid);
    TEST(isvalidtime);
    TEST(isorigintime);
    TEST(param);
    TEST(level);
    TEST(time);
    TEST(validtime);
    TEST(origintime);
    TEST(forecastperiod);
    TEST(floatvalue);
    TEST(interpolatedvalue);
    TEST(classid);
    TEST(infoversion);
    TEST(levelindexpressurelevels);
    TEST(winddirectionwithoutspeed);
    TEST(flightroutevalues);
    TEST(activateparam);
    TEST(getleveltovec);
    TEST(cachedwinddirection);
    TEST(eastedge);
    TEST(valuesbetweentimes);
    TEST(getinterpolatedlevel);
    TEST(heightvalue_at_levels);
    TEST(heightvalue_missing_height);
    TEST(globalseam);
    TEST(globalseam_projections);
    TEST(globalseam_anywhere);
    TEST(globalseam_combined);
    TEST(globalseam_levels);
    TEST(combinedsubparam_cachedtime);
    TEST(gridedges);
    TEST(crosssectionwindvector);
  }
};

}  // namespace NFmiFastQueryInfoTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiFastQueryInfo tester" << endl << "====================" << endl;
  NFmiFastQueryInfoTest::tests t;
  return t.run();
}

// ======================================================================
