// ======================================================================
/*!
 * \file
 * \brief Small in-memory querydata for regression tests
 */
// ======================================================================

#pragma once

#include "NFmiDataIdent.h"
#include "NFmiFastQueryInfo.h"
#include "NFmiGrid.h"
#include "NFmiHPlaceDescriptor.h"
#include "NFmiLatLonArea.h"
#include "NFmiLevelBag.h"
#include "NFmiMetTime.h"
#include "NFmiParam.h"
#include "NFmiParamBag.h"
#include "NFmiParamDescriptor.h"
#include "NFmiQueryData.h"
#include "NFmiQueryDataUtil.h"
#include "NFmiTimeBag.h"
#include "NFmiTimeDescriptor.h"
#include "NFmiTimeList.h"
#include "NFmiVPlaceDescriptor.h"
#include <memory>
#include <vector>

namespace TestQueryData
{
//! The first valid time of the test data
inline NFmiMetTime FirstTime()
{
  return NFmiMetTime(2020, 1, 1, 12, 0, 0, 1);
}

//! The time with the given offset in minutes from the first time
inline NFmiMetTime Time(long theMinutes)
{
  NFmiMetTime t = FirstTime();
  t.ChangeByMinutes(theMinutes);
  return t;
}

// ----------------------------------------------------------------------
/*!
 * \brief Create empty (all missing) data
 *
 * The grid is a latlon grid with a one degree spacing starting from 20E 60N,
 * the times are hourly starting from 2020-01-01 12:00 UTC plus the given start
 * offset, which is also the origin time. The parameters are linearly interpolated.
 * Without levels the data is surface data.
 */
// ----------------------------------------------------------------------

inline std::unique_ptr<NFmiQueryData> Create(const std::vector<FmiParameterName> &theParams,
                                             int nx,
                                             int ny,
                                             int ntimes,
                                             const std::vector<float> &theLevels = {},
                                             FmiLevelType theLevelType = kFmiPressureLevel,
                                             bool useTimeList = false,
                                             long theStartMinutes = 0)
{
  NFmiParamBag pbag;
  for (auto id : theParams)
    pbag.Add(NFmiDataIdent(NFmiParam(id,
                                     "test",
                                     kFloatMissing,
                                     kFloatMissing,
                                     kFloatMissing,
                                     kFloatMissing,
                                     "%.1f",
                                     kLinearly)));
  NFmiParamDescriptor pdesc(pbag);

  NFmiMetTime t1 = Time(theStartMinutes);
  NFmiMetTime t2 = Time(theStartMinutes + 60 * (ntimes - 1));
  NFmiTimeDescriptor tdesc;
  if (useTimeList)
  {
    NFmiTimeList tlist;
    for (int i = 0; i < ntimes; i++)
      tlist.Add(new NFmiMetTime(Time(theStartMinutes + 60 * i)));
    tdesc = NFmiTimeDescriptor(t1, tlist);
  }
  else
    tdesc = NFmiTimeDescriptor(t1, NFmiTimeBag(t1, t2, 60));

  NFmiLatLonArea area(NFmiPoint(20, 60), NFmiPoint(20 + nx - 1, 60 + ny - 1));
  NFmiGrid grid(&area, nx, ny);
  NFmiHPlaceDescriptor hdesc(grid);

  NFmiVPlaceDescriptor vdesc;
  if (!theLevels.empty())
  {
    NFmiLevelBag lbag;
    for (auto value : theLevels)
      lbag.AddLevel(NFmiLevel(theLevelType, value));
    vdesc = NFmiVPlaceDescriptor(lbag);
  }

  NFmiQueryInfo info(pdesc, tdesc, hdesc, vdesc);
  return std::unique_ptr<NFmiQueryData>(NFmiQueryDataUtil::CreateEmptyData(info));
}

}  // namespace TestQueryData
