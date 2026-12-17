// ======================================================================
/*!
 * \file NFmiFastQueryInfo.cpp
 * \brief Implementation of class NFmiFastQueryInfo
 */
// ======================================================================
/*!
 * \class NFmiFastQueryInfo
 *
 * Undocumented
 *
 */
// ======================================================================

#ifdef _MSC_VER
#pragma warning(disable : 4512)  // poistaa MSVC++2008 kääntäjän ikävän näköisen boost:ista tulevan
                                 // varoituksen
#endif

#include "NFmiFastQueryInfo.h"
#include "NFmiAngle.h"
#include "NFmiArea.h"
#include "NFmiCombinedParam.h"
#include "NFmiDataIdent.h"
#include "NFmiDataModifier.h"
#include "NFmiDataPool.h"
#include "NFmiGrid.h"
#include "NFmiInterpolation.h"
#include "NFmiLevel.h"
#include "NFmiLocation.h"
#include "NFmiMetMath.h"
#include "NFmiParam.h"
#include "NFmiProducer.h"
#include "NFmiQueryData.h"
#include "NFmiRawData.h"
#include "NFmiTimeBag.h"
#include "NFmiTotalWind.h"
#include "NFmiWeatherAndCloudiness.h"
#include <gis/CoordinateMatrix.h>
#include <gis/CoordinateTransformation.h>
#include <macgyver/DateTime.h>
#include <macgyver/Exception.h>
#include <macgyver/StringConversion.h>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <utility>

// ----------------------------------------------------------------------
/*!
 * Constructor
 *
 * \param theInfoVersion Undocumented
 */
// ----------------------------------------------------------------------

NFmiFastQueryInfo::NFmiFastQueryInfo(double theInfoVersion)
    : NFmiQueryInfo(theInfoVersion),
      itsParamIndex(),
      itsLocationIndex(),
      itsLevelIndex(),
      itsTimeIndex(),
      itsParamSize(),
      itsLocationSize(),
      itsLevelSize(),
      itsTimeSize()
      //  , itsDataArraySize()
      // , itsDataArray()
      ,
      itsTemporaryGridData(nullptr),
      itsLocLevTimSize(),
      itsLevTimSize(),
      fUseSubParam(false),
      fHeightValueAvailable(false),
      fHeightLevelDataAvailable(false),
      fHeightParamIsRising(false),
      itsHeightParamIndex(static_cast<unsigned long>(-1)),
      fPressureValueAvailable(false),
      fPressureLevelDataAvailable(false),
      fPressureParamIsRising(false),
      itsPressureParamIndex(static_cast<unsigned long>(-1)),
      itsOldParamIndex(static_cast<unsigned long>(-1)),
      fOldFSubParamUsed(false),
      itsLongitudeParamIndex(static_cast<unsigned long>(-1)),
      itsLatitudeParamIndex(static_cast<unsigned long>(-1)),
      itsDataType(NFmiInfoData::kNoDataType),
      itsDummyTime(1900, 1, 1, 1, 1, 1)
{
  try
  {
    InitFastInfo();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Constructor
 *
 * \param theParamDescriptor Undocumented
 * \param theTimeDescriptor Undocumented
 * \param theHPlaceDescriptor Undocumented
 * \param theVPlaceDescriptor Undocumented
 * \param theInfoVersion
 */
// ----------------------------------------------------------------------

NFmiFastQueryInfo::NFmiFastQueryInfo(const NFmiParamDescriptor& theParamDescriptor,
                                     const NFmiTimeDescriptor& theTimeDescriptor,
                                     const NFmiHPlaceDescriptor& theHPlaceDescriptor,
                                     const NFmiVPlaceDescriptor& theVPlaceDescriptor,
                                     double theInfoVersion)
    : NFmiQueryInfo(theParamDescriptor,
                    theTimeDescriptor,
                    theHPlaceDescriptor,
                    theVPlaceDescriptor,
                    theInfoVersion),
      itsParamIndex(),
      itsLocationIndex(),
      itsLevelIndex(),
      itsTimeIndex(),
      itsParamSize(),
      itsLocationSize(),
      itsLevelSize(),
      itsTimeSize()
      //  , itsDataArraySize()
      //  , itsDataArray()
      ,
      itsTemporaryGridData(nullptr),
      itsLocLevTimSize(),
      itsLevTimSize(),
      fUseSubParam(false),
      fHeightValueAvailable(false),
      fHeightLevelDataAvailable(false),
      fHeightParamIsRising(false),
      itsHeightParamIndex(static_cast<unsigned long>(-1)),
      fPressureValueAvailable(false),
      fPressureLevelDataAvailable(false),
      fPressureParamIsRising(false),
      itsPressureParamIndex(static_cast<unsigned long>(-1)),
      itsOldParamIndex(static_cast<unsigned long>(-1)),
      fOldFSubParamUsed(false),
      itsLongitudeParamIndex(static_cast<unsigned long>(-1)),
      itsLatitudeParamIndex(static_cast<unsigned long>(-1)),
      itsDataType(NFmiInfoData::kNoDataType),
      itsDummyTime(1900, 1, 1, 1, 1, 1)
{
  try
  {
    InitFastInfo();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Constructor
 *
 * \param data Undocumented
 * \param theParamDescriptor Undocumented
 * \param theTimeDescriptor Undocumented
 * \param theHPlaceDescriptor Undocumented
 * \param theVPlaceDescriptor Undocumented
 */
// ----------------------------------------------------------------------

NFmiFastQueryInfo::NFmiFastQueryInfo(NFmiQueryData* data,
                                     NFmiParamDescriptor* theParamDescriptor,
                                     NFmiTimeDescriptor* theTimeDescriptor,
                                     NFmiHPlaceDescriptor* theHPlaceDescriptor,
                                     NFmiVPlaceDescriptor* theVPlaceDescriptor)
    : NFmiQueryInfo(
          data, theParamDescriptor, theTimeDescriptor, theHPlaceDescriptor, theVPlaceDescriptor),
      itsParamIndex(),
      itsLocationIndex(),
      itsLevelIndex(),
      itsTimeIndex(),
      itsParamSize(),
      itsLocationSize(),
      itsLevelSize(),
      itsTimeSize()
      //  , itsDataArraySize()
      //  , itsDataArray()
      ,
      itsTemporaryGridData(nullptr),
      itsLocLevTimSize(),
      itsLevTimSize(),
      fUseSubParam(false),
      fHeightValueAvailable(false),
      fHeightLevelDataAvailable(false),
      fHeightParamIsRising(false),
      itsHeightParamIndex(static_cast<unsigned long>(-1)),
      fPressureValueAvailable(false),
      fPressureLevelDataAvailable(false),
      fPressureParamIsRising(false),
      itsPressureParamIndex(static_cast<unsigned long>(-1)),
      itsOldParamIndex(static_cast<unsigned long>(-1)),
      fOldFSubParamUsed(false),
      itsLongitudeParamIndex(static_cast<unsigned long>(-1)),
      itsLatitudeParamIndex(static_cast<unsigned long>(-1)),
      itsDataType(NFmiInfoData::kNoDataType),
      itsDummyTime(1900, 1, 1, 1, 1, 1)
{
  try
  {
    InitFastInfo();
    // tehdään First, niin Info-iteraattori on heti käytettävissä (ja mm. levelit
    // osoittaa 1. leveliin, mikä unohtuu helposti käyttäjiltä)
    NFmiFastQueryInfo::First();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Constructor
 *
 * \param theInfo The object being copied
 */
// ----------------------------------------------------------------------

NFmiFastQueryInfo::NFmiFastQueryInfo(const NFmiQueryInfo& theInfo)
    : NFmiQueryInfo(theInfo),
      itsParamIndex(),
      itsLocationIndex(),
      itsLevelIndex(),
      itsTimeIndex(),
      itsParamSize(),
      itsLocationSize(),
      itsLevelSize(),
      itsTimeSize()
      //  , itsDataArraySize()
      //  , itsDataArray()
      ,
      itsTemporaryGridData(nullptr),
      itsLocLevTimSize(),
      itsLevTimSize(),
      fUseSubParam(false),
      fHeightValueAvailable(false),
      fHeightLevelDataAvailable(false),
      fHeightParamIsRising(false),
      itsHeightParamIndex(static_cast<unsigned long>(-1)),
      fPressureValueAvailable(false),
      fPressureLevelDataAvailable(false),
      fPressureParamIsRising(false),
      itsPressureParamIndex(static_cast<unsigned long>(-1)),
      itsOldParamIndex(static_cast<unsigned long>(-1)),
      fOldFSubParamUsed(false),
      itsLongitudeParamIndex(static_cast<unsigned long>(-1)),
      itsLatitudeParamIndex(static_cast<unsigned long>(-1)),
      itsDataType(NFmiInfoData::kNoDataType),
      itsDummyTime(1900, 1, 1, 1, 1, 1)
{
  try
  {
    InitFastInfo();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Copy constructor
 *
 * \param theInfo The object being copied
 */

// ----------------------------------------------------------------------
NFmiFastQueryInfo::NFmiFastQueryInfo(const NFmiFastQueryInfo &theInfo)
    : NFmiQueryInfo(theInfo),
      itsParamIndex(theInfo.itsParamIndex),
      itsLocationIndex(theInfo.itsLocationIndex),
      itsLevelIndex(theInfo.itsLevelIndex),
      itsTimeIndex(theInfo.itsTimeIndex),
      itsParamSize(theInfo.itsParamSize),
      itsLocationSize(theInfo.itsLocationSize),
      itsLevelSize(theInfo.itsLevelSize),
      itsTimeSize(theInfo.itsTimeSize)
      //  , itsDataArraySize(theInfo.itsDataArraySize)
      //  , itsDataArray(theInfo.itsDataArray)
      ,
      itsTemporaryGridData(
          theInfo.itsTemporaryGridData ? new NFmiGrid(*theInfo.itsTemporaryGridData) : nullptr),
      itsLocLevTimSize(theInfo.itsLocLevTimSize),
      itsLevTimSize(theInfo.itsLevTimSize),
      fUseSubParam(theInfo.fUseSubParam),
      fHeightValueAvailable(theInfo.fHeightValueAvailable),
      fHeightLevelDataAvailable(theInfo.fHeightLevelDataAvailable),
      itsHeightLevelDataHeights(theInfo.itsHeightLevelDataHeights),
      fHeightParamIsRising(theInfo.fHeightParamIsRising),
      itsHeightParamIndex(theInfo.itsHeightParamIndex),
      fPressureValueAvailable(theInfo.fPressureValueAvailable),
      fPressureLevelDataAvailable(theInfo.fPressureLevelDataAvailable),
      fPressureParamIsRising(theInfo.fPressureParamIsRising),
      itsPressureParamIndex(theInfo.itsPressureParamIndex),
      itsOldParamIndex(theInfo.itsOldParamIndex),
      fOldFSubParamUsed(theInfo.fOldFSubParamUsed),
      itsPressureLevelDataPressures(theInfo.itsPressureLevelDataPressures),
      itsLongitudeParamIndex(theInfo.itsLongitudeParamIndex),
      itsLatitudeParamIndex(theInfo.itsLatitudeParamIndex),
      itsFastStationIdSeekList(theInfo.itsFastStationIdSeekList),
      itsDataType(theInfo.itsDataType),
      itsDummyTime(theInfo.itsDummyTime)
{
  // ei kutsuta InitFastInfo:a!!!!!
}

// ----------------------------------------------------------------------
/*!
 * Destructora
 */
// ----------------------------------------------------------------------

NFmiFastQueryInfo::~NFmiFastQueryInfo()
{
  try
  {
    delete itsTemporaryGridData;
  }
  catch (...)
  {
    Fmi::Exception exception(BCP, "Destructor failed", nullptr);
    exception.printError();
  }
}

// ----------------------------------------------------------------------
/*!
 *
 */
// ----------------------------------------------------------------------

void NFmiFastQueryInfo::Reset()
{
  try
  {
    fUseSubParam = false;

    ResetParam();
    ResetLocation();
    ResetLevel();
    ResetTime();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return true, jos jokaisen descriptorin First() onnistuu, muutoin false
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::First()
{
  try
  {
    fUseSubParam = false;
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    bool firstOK = true;
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    firstOK &= FirstParam();
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    firstOK &= FirstLocation();
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    firstOK &= FirstLevel();
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    firstOK &= FirstTime();

    return firstOK;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param fIgnoreSubParam Undocumented
 * \return Undocumented
 * \todo Make subparameters work
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::NextParam(bool fIgnoreSubParam)
{
  try
  {
    if (fIgnoreSubParam)
    {
      fUseSubParam = false;
      itsParamIndex++;
      if (itsParamIndex < itsParamSize)
        return true;

      itsParamIndex = itsParamSize;
      return false;
    }

    if (itsParamIndex == static_cast<unsigned long>(-1))
      itsParamDescriptor->Reset();

    bool status = itsParamDescriptor->Next(fIgnoreSubParam);
    itsParamIndex = NFmiQueryInfo::ParamIndex();
    fUseSubParam = itsParamDescriptor->IsSubParamUsed();

    if (fUseSubParam)
    {
      NFmiDataIdent &param =
          itsParamDescriptor->Param(true);  // huom! tässä pitää pyytää yliparametria (->true)
      ChangeCombinedParamParser(param);
    }

    return status;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::NextLevel()
{
  try
  {
    itsLevelIndex++;
    if (itsLevelIndex < itsLevelSize)
      return true;

    itsLevelIndex = itsLevelSize;
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param fIgnoreSubParam Undocumented
 * \return Undocumented
 * \todo Make subparameters work
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::PreviousParam(bool fIgnoreSubParam)
{
  try
  {
    if (fIgnoreSubParam)
    {
      fUseSubParam = false;
      if (itsParamIndex > 0 &&
          itsParamIndex != static_cast<unsigned long>(-1))  // != -1 pakko tarkistaa, koska se on
                                                            // todellisuudessa yli 4 miljardia
                                                            // ulong:ina
      {
        itsParamIndex--;
        return true;
      }

      itsParamIndex = static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
      return false;
    }

    NFmiDataIdent temp(Param());  // tämä asettaa alla olevan queryinfon oikeaan osoitteeseen
    NFmiQueryInfo::Param(temp);
    bool status = NFmiQueryInfo::PreviousParam(fIgnoreSubParam);
    itsParamIndex = NFmiQueryInfo::ParamIndex();
    fUseSubParam = itsParamDescriptor->IsSubParamUsed();
    return status;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::PreviousLocation()
{
  try
  {
    if (itsLocationIndex > 0 &&
        itsLocationIndex !=
            static_cast<unsigned long>(-1))  // != -1 pakko tarkistaa, koska se on todellisuudessa
                                             // yli 4 miljardia ulong:ina
    {
      itsLocationIndex--;
      return true;
    }

    itsLocationIndex =
        static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::PreviousLevel()
{
  try
  {
    if (itsLevelIndex > 0 && itsLevelIndex != static_cast<unsigned long>(
                                                  -1))  // != -1 pakko tarkistaa, koska se on
                                                        // todellisuudessa yli 4 miljardia ulong:ina
    {
      itsLevelIndex--;
      return true;
    }

    itsLevelIndex = static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::PreviousTime()
{
  try
  {
    if (itsTimeIndex > 0 && itsTimeIndex != static_cast<unsigned long>(
                                                -1))  // != -1 pakko tarkistaa, koska se on
                                                      // todellisuudessa yli 4 miljardia ulong:ina
    {
      itsTimeIndex--;
      return true;
    }

    itsTimeIndex = static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theParam Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::Param(const NFmiParam &theParam)
{
  try
  {
    // HUOM!!! tästä voisi varmaan tehdä nopeamman!!!!
    if (NFmiQueryInfo::Param(theParam))
    {
      itsParamIndex = NFmiQueryInfo::ParamIndex();
      fUseSubParam = itsParamDescriptor->IsSubParamUsed();
      return true;
    }

    itsParamIndex = static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    fUseSubParam = false;
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theParam Undocumented
 * \param theSubParam Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::Param(const NFmiParam &theParam, const NFmiParam &theSubParam)
{
  try
  {
    // HUOM!!! tästä voisi varmaan tehdä nopeamman!!!!
    // Metodin käyttö: kts. NFmiQueryInfo::Param(NFmiParam&, NFmiParam&)
    if (NFmiQueryInfo::Param(theParam, theSubParam))
    {
      itsParamIndex = NFmiQueryInfo::ParamIndex();
      fUseSubParam = itsParamDescriptor->IsSubParamUsed();
      return true;
    }

    itsParamIndex = static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    fUseSubParam = false;
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theDataIdent Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::Param(const NFmiDataIdent &theDataIdent)
{
  try
  {
    // HUOM!!! tästä voisi varmaan tehdä nopeamman!!!!
    if (NFmiQueryInfo::Param(theDataIdent))
    {
      itsParamIndex = NFmiQueryInfo::ParamIndex();
      fUseSubParam = itsParamDescriptor->IsSubParamUsed();
      return true;
    }

    itsParamIndex = static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    fUseSubParam = false;
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theLocation Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::Location(const NFmiLocation &theLocation)
{
  try
  {
    // HUOM!!! tästä voisi varmaan tehdä nopeamman!!!!
    if (NFmiQueryInfo::Location(theLocation))
    {
      itsLocationIndex = NFmiQueryInfo::LocationIndex();
      return true;
    }

    itsLocationIndex =
        static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theIdent Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::Location(const unsigned long &theIdent)
{
  try
  {
    if (!itsFastStationIdSeekList.empty())
    {  // jos on rakennettu fast-seeker, käytetään sitä
      StationIdSeekContainer::iterator it = itsFastStationIdSeekList.find(theIdent);
      if (it != itsFastStationIdSeekList.end())
      {
        itsLocationIndex = (*it).second;
        return true;
      }
    }
    else if (NFmiQueryInfo::Location(theIdent))
    {
      itsLocationIndex = NFmiQueryInfo::LocationIndex();
      return true;
    }

    itsLocationIndex = static_cast<unsigned long>(
        -1);  // resetoidaan, kun yritetään mennä rajan yli, tai asemaa ei löydy
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theLocationName Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::Location(const NFmiString &theLocationName)
{
  try
  {
    // HUOM!!! tästä voisi varmaan tehdä nopeamman!!!!
    if (NFmiQueryInfo::Location(theLocationName))
    {
      itsLocationIndex = NFmiQueryInfo::LocationIndex();
      return true;
    }

    itsLocationIndex =
        static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theLonLatPoint Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::Location(const NFmiPoint &theLonLatPoint, NFmiPoint *theGridPoint)
{
  try
  {
    // HUOM!!! tästä voisi varmaan tehdä nopeamman!!!!
    if (NFmiQueryInfo::Location(theLonLatPoint, theGridPoint))
    {
      itsLocationIndex = NFmiQueryInfo::LocationIndex();
      return true;
    }

    itsLocationIndex =
        static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theLocation Undocumented
 * \param theMaxDistance Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::NearestLocation(const NFmiLocation &theLocation, double theMaxDistance)
{
  try
  {
    if (NFmiQueryInfo::NearestLocation(theLocation, theMaxDistance))
    {
      itsLocationIndex = NFmiQueryInfo::LocationIndex();
      return true;
    }
    itsLocationIndex =
        static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

bool NFmiFastQueryInfo::NearestLocation(const NFmiLocation &theLocation,
                                        const NFmiArea *theArea,
                                        double theMaxDistance)
{
  try
  {
    if (NFmiQueryInfo::NearestLocation(theLocation, theArea, theMaxDistance))
    {
      itsLocationIndex = NFmiQueryInfo::LocationIndex();
      return true;
    }

    itsLocationIndex =
        static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theLatLonPoint Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::NearestPoint(const NFmiPoint &theLatLonPoint)
{
  try
  {
    if (NFmiQueryInfo::NearestPoint(theLatLonPoint))
    {
      itsLocationIndex = NFmiQueryInfo::LocationIndex();
      return true;
    }

    itsLocationIndex =
        static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theLevelValue Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::Level(const NFmiLevel &theLevelValue)
{
  try
  {
    // HUOM!!! tästä voisi varmaan tehdä nopeamman!!!!
    if (NFmiQueryInfo::Level(theLevelValue))
    {
      itsLevelIndex = NFmiQueryInfo::LevelIndex();
      return true;
    }

    itsLevelIndex = static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theTime Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::Time(const NFmiMetTime &theTime)
{
  try
  {
    // HUOM!!! tästä voisi varmaan tehdä nopeamman!!!!
    if (NFmiQueryInfo::Time(theTime))
    {
      itsTimeIndex = NFmiQueryInfo::TimeIndex();
      return true;
    }

    itsTimeIndex = static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theTime Undocumented
 * \param theDirection Undocumented
 * \param theTimeRangeInMinutes Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::TimeToNearestStep(const NFmiMetTime &theTime,
                                          FmiDirection theDirection,
                                          long theTimeRangeInMinutes)
{
  try
  {
    // HUOM!!! tästä voisi varmaan tehdä nopeamman!!!!
    if (NFmiQueryInfo::TimeToNearestStep(theTime, theDirection, theTimeRangeInMinutes))
    {
      itsTimeIndex = NFmiQueryInfo::TimeIndex();
      return true;
    }

    itsTimeIndex = static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

NFmiDataIdent &NFmiFastQueryInfo::Param() const
{
  try
  {
    return itsParamDescriptor->Param(itsParamIndex, !fUseSubParam);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

NFmiProducer *NFmiFastQueryInfo::Producer()
{
  try
  {
    if (itsParamSize == 0)
      throw Fmi::Exception(
          BCP, "NFmiFastQueryInfo::Producer: Ei ole parametrejä, miltä voisi pyytää tuottajaa.");
    if (itsParamIndex >= itsParamSize)
      return itsParamDescriptor->Param(0, !fUseSubParam)
          .GetProducer();  // palautetaan reset-tilassa 1. parametrin tuottaja

    return itsParamDescriptor->Param(itsParamIndex, !fUseSubParam).GetProducer();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Tarvitsin funktion joka varmasti palauttaa tuottajan riippumatta siitä onko
 * Info reset tilassa parametrien suhteen vai ei.
 * \return Palauttaa ensimmäisen parametrin tuottajan, tai dummy tuottajan
 * jos ei ole ollenkaan parametreja.
 */
// ----------------------------------------------------------------------
const NFmiProducer &NFmiFastQueryInfo::FirstParamProducer()
{
  try
  {
    static NFmiProducer dummy;
    if (SizeParams() <= 0)
      return dummy;

    return *(itsParamDescriptor->Param(0, true).GetProducer());
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------
//   MUISTA OTTAA HUOMIOON GRIDIN PALAUTUS
//   (temporary location muuttuja luokkaan???)

const NFmiLocation *NFmiFastQueryInfo::Location() const
{
  try
  {
    static NFmiLocation dummy(kFloatMissing, kFloatMissing);
    const NFmiLocation *loc = itsHPlaceDescriptor->LocationWithIndex(itsLocationIndex);
    if (loc)
      return loc;

    dummy = NFmiLocation(LatLon());
    return &dummy;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

NFmiPoint NFmiFastQueryInfo::WorldXY(unsigned long index) const
{
  try
  {
    if (index >= itsLocationSize)
      return NFmiPoint::gMissingLatlon;

    return itsHPlaceDescriptor->WorldXY(index);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Palauttaa annetun indeksin koordinaatit. Koordinaatticache sijaitsee
 * QueryData-luokan cachessa
 *
 * \return Annetun indeksin koordinaatit
 */
// ----------------------------------------------------------------------

NFmiPoint NFmiFastQueryInfo::LatLon(unsigned long index) const
{
  try
  {
    static const NFmiPoint dummy(kFloatMissing, kFloatMissing);

    if (index >= itsLocationSize)
      return dummy;

    return (*itsRefQueryData->LatLonCache())[index];
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

const NFmiLevel *NFmiFastQueryInfo::Level() const
{
  try
  {
    return itsVPlaceDescriptor->Level(itsLevelIndex);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

FmiLevelType NFmiFastQueryInfo::LevelType() const
{
  try
  {
    if (itsLevelIndex < SizeLevels())
      return itsVPlaceDescriptor->Level(itsLevelIndex)->LevelType();

    return itsVPlaceDescriptor->Level(0)
        ->LevelType();  // Jos levelIndex ei ollut minkään levelin kohdalla,
    // 1. level type pitäisi aina löytyä ja sen pitäisi olla sama kuin kaikki muutkin
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

// HUOM!! VAARA, jos pyydetään aikaa, kun aika ei ole timeindeksin rajoissa,
// palautuu tilapäismuuttujan referenssi ja se ei ole välttämättä käyttökelpoinen
// (tällöin funktiota on tosin käytetty väärin!)

const NFmiMetTime &NFmiFastQueryInfo::Time() const
{
  try
  {
    if (itsTimeDescriptor->Time(itsTimeIndex))
      return NFmiQueryInfo::Time();

    return itsDummyTime;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

// HUOM!! VAARA, jos pyydetään aikaa, kun aika ei ole timeindeksin rajoissa,
// palautuu tilapäismuuttujan referenssi ja se ei ole välttämättä käyttökelpoinen
// (tällöin funktiota on tosin käytetty väärin!)

const NFmiMetTime &NFmiFastQueryInfo::ValidTime() const
{
  try
  {
    // HUOM!!! tästä voisi varmaan tehdä nopeamman!!!!
    if (itsTimeDescriptor->Time(itsTimeIndex))
      return NFmiQueryInfo::ValidTime();

    return itsDummyTime;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

// HUOM!! VAARA, jos pyydetään aikaa, kun aika ei ole timeindeksin rajoissa,
// palautuu tilapäismuuttujan referenssi ja se ei ole välttämättä käyttökelpoinen
// (tällöin funktiota on tosin käytetty väärin!)

const NFmiMetTime &NFmiFastQueryInfo::OriginTime() const
{
  try
  {
    // HUOM!!! tästä voisi varmaan tehd<E4> nopeamman!!!!
    // HUOM!!! en ole varma oikeasta toiminnasta, laitan palauttamaan suoraan origin timea
    return itsTimeDescriptor->OriginTime();  // tämän toiminta epävarma ainakin jos käytetään origin
                                             // timebagia validtimebagin sijasta!!!!
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}
// ----------------------------------------------------------------------
/*!
 * \param theXOffset Undocumented
 * \param theYOffset Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

float NFmiFastQueryInfo::PeekLocationValue(int theXOffset, int theYOffset) const
{
  try
  {
    unsigned long theHPlaceIndex = PeekLocationIndex(theXOffset, theYOffset);
    size_t idx = Index(itsParamIndex, theHPlaceIndex, itsLevelIndex, itsTimeIndex);
    return NFmiQueryInfo::PeekValue(idx);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// peek xy aika interpolaation kera
float NFmiFastQueryInfo::PeekLocationValue(int theXOffset,
                                           int theYOffset,
                                           const NFmiMetTime &theTime)
{
  try
  {
    unsigned long oldindex = itsLocationIndex;
    const NFmiPoint latlon(this->PeekLocationLatLon(theXOffset, theYOffset));
    float value = this->InterpolatedValue(latlon, theTime);
    itsLocationIndex = oldindex;
    return value;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param fUseExisting Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

NFmiGrid *NFmiFastQueryInfo::GridData(bool fUseExisting)
{
  try
  {
    if (!Grid())
      return nullptr;

    if (fUseExisting)
      return itsTemporaryGridData;

    delete itsTemporaryGridData;
    NFmiDataPool datapool;
    itsTemporaryGridData = new NFmiGrid(*Grid());
    auto *floatarray = new float[Grid()->Size()];

    unsigned long arrayCount = 0;
    ResetLocation();
    while (NextLocation())
    {
      floatarray[arrayCount++] = NFmiQueryInfo::FloatValue();
    }
    datapool.Init(Grid()->Size(), floatarray);
    itsTemporaryGridData->Init(&datapool);
    delete[] floatarray;
    return itsTemporaryGridData;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Assignment operator
 *
 * \param theInfo The object being copied
 * \return The object assigned to
 */
// ----------------------------------------------------------------------

NFmiFastQueryInfo &NFmiFastQueryInfo::operator=(const NFmiFastQueryInfo &theInfo)
{
  if (this == &theInfo)
    return *this;

  try
  {
    NFmiQueryInfo::operator=(theInfo);

    itsParamIndex = theInfo.itsParamIndex;
    itsLocationIndex = theInfo.itsLocationIndex;
    itsLevelIndex = theInfo.itsLevelIndex;
    itsTimeIndex = theInfo.itsTimeIndex;

    itsParamSize = theInfo.itsParamSize;
    itsLocationSize = theInfo.itsLocationSize;
    itsLevelSize = theInfo.itsLevelSize;
    itsTimeSize = theInfo.itsTimeSize;

    //  itsDataArraySize = theInfo.itsDataArraySize;
    //  itsDataArray = theInfo.itsDataArray;

    itsTemporaryGridData =
        theInfo.itsTemporaryGridData ? new NFmiGrid(*theInfo.itsTemporaryGridData) : nullptr;

    itsLocLevTimSize = theInfo.itsLocLevTimSize;
    itsLevTimSize = theInfo.itsLevTimSize;
    fUseSubParam = theInfo.fUseSubParam;
    fHeightValueAvailable = theInfo.fHeightValueAvailable;
    fHeightLevelDataAvailable = theInfo.fHeightLevelDataAvailable;
    itsHeightLevelDataHeights = theInfo.itsHeightLevelDataHeights;
    fHeightParamIsRising = theInfo.fHeightParamIsRising;
    itsHeightParamIndex = theInfo.itsHeightParamIndex;
    fPressureValueAvailable = theInfo.fPressureValueAvailable;
    fPressureLevelDataAvailable = theInfo.fPressureLevelDataAvailable;
    fPressureParamIsRising = theInfo.fPressureParamIsRising;
    itsPressureParamIndex = theInfo.itsPressureParamIndex;
    itsOldParamIndex = theInfo.itsOldParamIndex;
    fOldFSubParamUsed = theInfo.fOldFSubParamUsed;
    itsPressureLevelDataPressures = theInfo.itsPressureLevelDataPressures;
    itsLongitudeParamIndex = theInfo.itsLongitudeParamIndex;
    itsLatitudeParamIndex = theInfo.itsLatitudeParamIndex;
    itsDataType = theInfo.itsDataType;
    itsDummyTime = theInfo.itsDummyTime;

    return *this;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

namespace
{
// Hakee currentista pisteestä, parametrista ja ajasta arvoja
// niin kauan että löytyy kaksi "non missing" arvoa.
bool GetFirstAndSecondParamValues(NFmiFastQueryInfo *theInfo,
                                         float &theValue1,
                                         float &theValue2)
{
  try
  {
    float value = kFloatMissing;
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    int valuesFound = 0;
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    for (theInfo->ResetLevel(); theInfo->NextLevel();)
    {
      value = theInfo->FloatValue();
      if (value != kFloatMissing)
      {
        if (valuesFound == 0)
          theValue1 = value;
        else if (valuesFound == 1)
        {
          theValue2 = value;
          return true;
        }
        valuesFound++;
      }
    }
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Palautetaan muutama aikaindeksi joita käydään läpi kun etsitää korkeus dataa.
// Tämä siis sen takia, että datassa ei aina ole kaikilla ajan hetkillä kuin
// puuttuvaa korkeus dataa. Tässä fiksu arvaus mitä ajan hetkiä käydää läpi, koska jos
// käy kaikki hilapisteet ja ajat läpi, on se liian raskasta.
std::vector<unsigned long> FillTimeIndexies(NFmiFastQueryInfo *theInfo)
{
  try
  {
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    int timeSize = theInfo->SizeTimes();
    std::vector<unsigned long> timeIndexies;
    if (timeSize > 0)
    {
      timeIndexies.push_back(
          timeSize /
          2);  // laitetaan ensimmäiseksi puoliväli, koska alusta ja lopusta puuttuu helposti dataa
      if (timeSize > 4)
      {
        timeIndexies.push_back(timeSize / 4);  // laitetaan sitten neljäsosan kohta, koska alusta ja
                                               // lopusta puuttuu helposti dataa
        timeIndexies.push_back(3 * timeSize / 4);  // laitetaan sitten kolmannen neljäsosan kohta,
                                                   // koska alusta ja lopusta puuttuu helposti dataa
      }
      if (timeSize > 16)
      {
        timeIndexies.push_back(0);  // laitetaan vielä alusta muutamia aikoja mukaan
        timeIndexies.push_back(1);
        timeIndexies.push_back(2);
        timeIndexies.push_back(3);
        timeIndexies.push_back(timeSize - 1);  // laitetaan vielä lopusta muutamia aikoja mukaan
        timeIndexies.push_back(timeSize - 2);
        timeIndexies.push_back(timeSize - 3);
        timeIndexies.push_back(timeSize - 4);
      }
    }
    return timeIndexies;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

int GetGridDataIndex(int xSize, int xInd, int yInd)
{
  try
  {
    return (xSize * yInd) + xInd;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Palautetaan muutama locationindeksi joita käydään läpi kun etsitää korkeus dataa.
// Tämä siis sen takia, että datassa ei aina ole kaikissa paikoissa kuin
// puuttuvaa korkeus dataa. Tässä fiksu arvaus mitä paikkoja käydää läpi, koska jos
// käy kaikki hilapisteet ja ajat läpi, on se liian raskasta.
std::vector<unsigned long> FillLocationIndexies(NFmiFastQueryInfo *theInfo)
{
  try
  {
    if (theInfo->IsGrid())
    {  // hiladatalle palautetaan seuraavat paikkaindeksit
      int xSize = theInfo->Grid()->XNumber();
      int ySize = theInfo->Grid()->YNumber();
      std::vector<unsigned long> locationIndexies;
      if (xSize > 0 && ySize > 0)
      {
        locationIndexies.push_back(GetGridDataIndex(
            xSize, xSize / 2, ySize / 2));  // laitetaan ensimmäiseksi hilan puoliväli, koska
                                            // reunoista puuttuu helposti dataa
        locationIndexies.push_back(0);      // laitetaan 1. hilapiste
        // codechecker_intentional [optin.cplusplus.VirtualCall] own versions intended in
        // construction
        locationIndexies.push_back(theInfo->SizeLocations() -
                                   1);  // laitetaan mukaan vielä viimeinen hilapiste
        if (xSize > 4 && ySize > 4)
        {  // laitetaan sitten 'neljännes' kehä pisteet ks. kaava kuva
           // --------
           // -*-*-*--
           // --------
           // -*---*--
           // --------
           // -*-*-*--
           // --------

          locationIndexies.push_back(GetGridDataIndex(xSize, xSize / 4, ySize / 4));
          locationIndexies.push_back(GetGridDataIndex(xSize, xSize / 4, ySize / 2));
          locationIndexies.push_back(GetGridDataIndex(xSize, xSize / 4, 3 * ySize / 4));
          locationIndexies.push_back(GetGridDataIndex(xSize, xSize / 2, ySize / 4));
          locationIndexies.push_back(GetGridDataIndex(xSize, xSize / 2, 3 * ySize / 4));
          locationIndexies.push_back(GetGridDataIndex(xSize, 3 * xSize / 4, ySize / 4));
          locationIndexies.push_back(GetGridDataIndex(xSize, 3 * xSize / 4, ySize / 2));
          locationIndexies.push_back(GetGridDataIndex(xSize, 3 * xSize / 4, 3 * ySize / 4));
        }
      }
      return locationIndexies;
    }

    // asema datalle palautetaan seuraavat paikka indeksit
    int ssize = theInfo->SizeLocations();
    std::vector<unsigned long> locationIndexies;
    if (ssize > 0)
    {
      locationIndexies.push_back(
          ssize /
          2);  // laitetaan ensimmäiseksi puoliväli, koska alusta ja lopusta puuttuu helposti dataa
      if (ssize > 4)
      {
        locationIndexies.push_back(ssize / 4);  // laitetaan sitten neljäsosan kohta, koska alusta
                                                // ja lopusta puuttuu helposti dataa
        locationIndexies.push_back(3 * ssize / 4);  // laitetaan sitten kolmannen neljäsosan kohta,
                                                    // koska alusta ja lopusta puuttuu helposti
                                                    // dataa
      }
      if (ssize > 16)
      {
        locationIndexies.push_back(0);  // laitetaan vain alusta jotain lukuja listaan
        locationIndexies.push_back(1);
        locationIndexies.push_back(2);
        locationIndexies.push_back(3);
        locationIndexies.push_back(4);
        locationIndexies.push_back(ssize - 1);  // laietaan vain lopusta jotain indeksejä mukaan
        locationIndexies.push_back(ssize - 2);
        locationIndexies.push_back(ssize - 3);
        locationIndexies.push_back(ssize - 4);
        locationIndexies.push_back(ssize - 5);
      }
    }
    return locationIndexies;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// tutkii onko annetun parametrin arvot korkeus leveleiden mukaan
// nousevassa vai laskevassa järjestyksessä.
// Jos datassa on jotain puuttuvaa osiota, voi joutua tarkistamaan/käymään läpi muutamia
// aikoja/hilapisteitä.
// Asettaa lopuksi ajan ja paikan ennalleen.
bool IsParamValuesRising(NFmiFastQueryInfo *theInfo, unsigned long theParamIndex)
{
  try
  {
    bool rising = false;
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    if (theInfo->RefRawData() && theInfo->ParamIndex(theParamIndex))
    {
      // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
      unsigned long oldTimeIndex = theInfo->TimeIndex();
      // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
      unsigned long oldLocationIndex = theInfo->LocationIndex();
      std::vector<unsigned long> timeIndexies(FillTimeIndexies(theInfo));  // jos ei heti tärppää
                                                                           // (on puuttuvaa dataa
                                                                           // joissain ajoissa),
                                                                           // pitää käydä ehkä
                                                                           // useampia aikoja läpi
      std::vector<unsigned long> locIndexies(
          FillLocationIndexies(theInfo));  // jos ei heti tärppää (on puuttuvaa dataa joissain
      // pisteissä), pitää käydä ehkä useampia paikkoja läpi
      float firstValue = kFloatMissing;
      float secondValue = kFloatMissing;
      // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
      for (unsigned long timeIndexie : timeIndexies)
      {
        // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
        theInfo->TimeIndex(timeIndexie);
        for (unsigned long locIndexie : locIndexies)
        // codechecker_intentional [optin.cplusplus.VirtualCall] own versions intended in
        // construction
        {
          // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
          theInfo->LocationIndex(locIndexie);
          if (GetFirstAndSecondParamValues(theInfo, firstValue, secondValue))
          {
            // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
            rising = secondValue > firstValue;
            // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
            theInfo->TimeIndex(oldTimeIndex);
            // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
            theInfo->LocationIndex(oldLocationIndex);
            return rising;
          }
        // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
        }
      }
      // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
      theInfo->TimeIndex(oldTimeIndex);
      // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
      theInfo->LocationIndex(oldLocationIndex);
    }
    return rising;  // palautetaan 'false' arvo, vaikka ei ole tietoa, tämä on sitten oletus arvo
                    // puuttuvan datan takia.
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// tutkii onko annetun infon painepinta levelit laskevassa vai nousevassa järjestyksessä
// Laskeva = 1000, 925, 850, 700 jne.
// Nouseva = 300, 500, 700, 850 jne.
// HUOM! tämä toimii samoin painepinta datoille että height-level datoille
bool IsLevelValuesInRisingOrder(NFmiFastQueryInfo *theInfo)
{
  try
  {
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    unsigned long oldLevelIndex = theInfo->LevelIndex();
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    theInfo->LevelIndex(0);
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    double pressureLevel1 = theInfo->Level()->LevelValue();
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    theInfo->LevelIndex(1);
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    double pressureLevel2 = theInfo->Level()->LevelValue();
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    bool rising = pressureLevel2 > pressureLevel1;

    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    theInfo->LevelIndex(oldLevelIndex);
    return rising;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}
}  // namespace

// ----------------------------------------------------------------------
/*!
 * \brief Initialize the height parameter and height level information
 */
// ----------------------------------------------------------------------

void NFmiFastQueryInfo::InitHeightInfo()
{
  // tutkitaan onko level dataa ja jos on, löytyykö korkeus parametri
  // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
  itsHeightParamIndex = static_cast<unsigned long>(-1);
  // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
  if (Param(kFmiGeomHeight))
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    itsHeightParamIndex = itsParamIndex;
  // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
  else if (Param(kFmiGeopHeight))
    itsHeightParamIndex = itsParamIndex;
  fHeightValueAvailable =
      (itsLevelSize > 1) && (itsHeightParamIndex != static_cast<unsigned long>(-1));

  fHeightLevelDataAvailable = false;
  if (!fHeightValueAvailable && itsLevelSize > 1)
  {
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    unsigned long oldLevelIndex = itsLevelIndex;
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    LevelIndex(0);  // asetetaan varmuuden vuoksi 1. leveliin
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    if (Level()->LevelType() == kFmiHeight)
    {
      fHeightLevelDataAvailable = true;
      // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
      itsHeightLevelDataHeights = CalcHeightLevelDataHeights();
    }
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    LevelIndex(oldLevelIndex);
  }

  fHeightParamIsRising = false;
  if (fHeightValueAvailable)
    fHeightParamIsRising = IsParamValuesRising(this, itsHeightParamIndex);
  else if (fHeightLevelDataAvailable)
    fHeightParamIsRising = IsLevelValuesInRisingOrder(this);
}

// ----------------------------------------------------------------------
/*!
 * \brief Initialize the pressure parameter and pressure level information
 */
// ----------------------------------------------------------------------

void NFmiFastQueryInfo::InitPressureInfo()
{
  // tutkitaan onko level dataa ja jos on, löytyykö paine parametri
  // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
  itsPressureParamIndex = static_cast<unsigned long>(-1);
  // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
  if (Param(kFmiPressure))
    itsPressureParamIndex = itsParamIndex;
  fPressureValueAvailable =
      (itsLevelSize > 1) && (itsPressureParamIndex != static_cast<unsigned long>(-1));
  fPressureLevelDataAvailable = false;
  if (!fPressureValueAvailable && itsLevelSize > 1)
  {
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    unsigned long oldLevelIndex = itsLevelIndex;
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    LevelIndex(0);  // asetetaan varmuuden vuoksi 1. leveliin
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    if (Level()->LevelType() == kFmiPressureLevel)
    {
      fPressureLevelDataAvailable = true;
      // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
      itsPressureLevelDataPressures = CalcPressureLevelDataPressures();
    }
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    LevelIndex(oldLevelIndex);
  }

  fPressureParamIsRising = false;
  if (fPressureValueAvailable)
    fPressureParamIsRising = IsParamValuesRising(this, itsPressureParamIndex);
  else if (fPressureLevelDataAvailable)
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    fPressureParamIsRising = IsLevelValuesInRisingOrder(this);
}

// ----------------------------------------------------------------------
/*!
 *
 */
// ----------------------------------------------------------------------
void NFmiFastQueryInfo::InitFastInfo()
{
  try
  {
    if (itsParamDescriptor && itsHPlaceDescriptor && itsVPlaceDescriptor && itsTimeDescriptor)
    {
      itsParamSize = NFmiQueryInfo::SizeParams();
      itsLocationSize = NFmiQueryInfo::SizeLocations();
      itsLevelSize = NFmiQueryInfo::SizeLevels();
      itsTimeSize = NFmiQueryInfo::SizeTimes();

      itsParamIndex = NFmiQueryInfo::ParamIndex();
      itsLocationIndex = NFmiQueryInfo::LocationIndex();
      itsLevelIndex = NFmiQueryInfo::LevelIndex();
      itsTimeIndex = NFmiQueryInfo::TimeIndex();

      if (IsGrid())
      {
        // HUOM! Nämä alustukset pitäisi tehdä NFmiQueryInfo -luokassa, mutta jos
        // qdataa käytetään vain NFmiFastQueryInfo -luokan kautta (kuten pitäisi), ei tästä tule
        // ongelmaa.
        itsGridXNumber = Grid()->XNumber();
        itsGridYNumber = Grid()->YNumber();
        fIsStrechableGlobalGrid = NFmiGrid::IsStrechableGlobalGrid(*Grid());
      }

      itsLocLevTimSize = itsLocationSize * itsLevelSize * itsTimeSize;
      itsLevTimSize = itsLevelSize * itsTimeSize;
      fUseSubParam = itsParamDescriptor->IsSubParamUsed();

      unsigned long oldParamIndex = itsParamIndex;

      InitHeightInfo();
      InitPressureInfo();

      // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
      Param(kFmiLongitude);
      // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
      itsLongitudeParamIndex = ParamIndex();
      // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
      Param(kFmiLatitude);
      // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
      itsLatitudeParamIndex = ParamIndex();

      itsParamIndex = oldParamIndex;

      // initialisoidaan vielä mahdollinen station-id fast-seek indeksi lista
      itsFastStationIdSeekList.clear();
      if (itsHPlaceDescriptor->IsLocation())
      {
        for (itsHPlaceDescriptor->Reset(); itsHPlaceDescriptor->Next();)
        {
          itsFastStationIdSeekList[itsHPlaceDescriptor->Location()->GetIdent()] =
              itsHPlaceDescriptor->Index();
        }
      }
    }
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Laskee paine datan painepinta level tietojen avulla. xSize kertoo matriisin x koon ja levelSize y
// koon.
// Jokaiseen columniin siis sijoitetaan vain samat paine arvot uudestaan ja uudestaan.
std::vector<float> NFmiFastQueryInfo::CalcPressureLevelDataPressures()
{
  try
  {
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    std::vector<float> pressureLevels;
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    for (ResetLevel(); NextLevel();)
    {
      // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
      pressureLevels.push_back(Level()->LevelValue());
    }
    return pressureLevels;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Sama kuin CalcPressureLevelDataPressures, mutta heightlevel-datoille
std::vector<float> NFmiFastQueryInfo::CalcHeightLevelDataHeights()
{
  try
  {
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    std::vector<float> heightLevels;
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    for (ResetLevel(); NextLevel();)
    {
      // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
      heightLevels.push_back(Level()->LevelValue());
    }
    return heightLevels;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theIndex Undocumented
 * \param theValue Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::IndexFloatValue(size_t theIndex, float theValue)
{
  try
  {
    return itsRefRawData->SetValue(theIndex, theValue);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theTimeIndexOffset Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

// theTimeIndexOffset itseasiassa aikasiirto suoraan datan timebagin resoluutiona
// esim. 1 voi tarkoittaa 1 tunnin tai 6 tunnin siirtoa eteenpäin riippuen resoluutiosta.

float NFmiFastQueryInfo::PeekTimeValue(int theTimeIndexOffset)
{
  try
  {
    unsigned long timeIndex = itsTimeIndex;
    timeIndex += theTimeIndexOffset;
    if (timeIndex < itsTimeSize)
    {
      size_t idx = Index(itsParamIndex, itsLocationIndex, itsLevelIndex, timeIndex);
      return NFmiQueryInfo::PeekValue(idx);
    }
    return kFloatMissing;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theQueryInfo Undocumented
 * \param fIgnoreLevel Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::SetDescriptors(NFmiQueryInfo *theQueryInfo, bool fIgnoreLevel)
{
  try
  {
    bool status = NFmiQueryInfo::SetDescriptors(theQueryInfo, fIgnoreLevel);

    itsParamIndex = NFmiQueryInfo::ParamIndex();
    itsLocationIndex = NFmiQueryInfo::LocationIndex();
    itsLevelIndex = NFmiQueryInfo::LevelIndex();
    itsTimeIndex = NFmiQueryInfo::TimeIndex();

    return status;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theOtherInfo Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

NFmiQueryInfo *NFmiFastQueryInfo::CreateCombinedInfo(NFmiQueryInfo *theOtherInfo)
{
  try
  {
    return new NFmiFastQueryInfo(itsParamDescriptor->Combine(theOtherInfo->ParamDescriptor()),
                                 itsTimeDescriptor->Combine(theOtherInfo->TimeDescriptor()),
                                 itsHPlaceDescriptor->Combine(theOtherInfo->HPlaceDescriptor()),
                                 *itsVPlaceDescriptor);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theXOffset Undocumented
 * \param theYOffset Undocumented
 * \return Undocumented
 *
 * Note: Modifies current location! (Marko: Minusta ei muuta, ja tämän ja emon metodin voisi muuttaa
 * const:iksi)
 */
// ----------------------------------------------------------------------

const NFmiPoint NFmiFastQueryInfo::PeekLocationLatLon(int theXOffset, int theYOffset)
{
  try
  {
    if (IsGrid())
    {
      unsigned long index = itsLocationIndex;

      int peekXIndex = (index % itsGridXNumber) + theXOffset;
      int peekYIndex = (index / itsGridXNumber) + theYOffset;
      if (peekXIndex < 0 || peekXIndex >= int(itsGridXNumber) ||  // x- ja y-indeksien pitää pysyä
                                                                  // gridin sisällä offsettien kera!
          peekYIndex < 0 || peekYIndex >= int(itsGridYNumber))
      {
        return NFmiPoint::gMissingLatlon;
      }

      unsigned long peekindex = index + theYOffset * itsGridXNumber + theXOffset;

      return LatLon(peekindex);
    }
    return NFmiPoint::gMissingLatlon;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::NextActiveParam()
{
  try
  {
    return NextActiveParam(true);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param fIgnoreSubParam Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::NextActiveParam(bool fIgnoreSubParam)
{
  try
  {
    for (; NextParam(fIgnoreSubParam);)
    {
      if (IsActiveParam())
        return true;
    }
    return false;  // toteutetaan myöhemmin
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::IsActiveParam()
{
  try
  {
    return Param().IsActive();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param newState Undocumented
 * \param fIgnoreSubParam Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::ActivateParam(bool newState, bool /* fIgnoreSubParam */)
{
  try
  {
    return itsParamDescriptor->SetActivity(newState, itsParamIndex);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param newState Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::ActivateParam(bool newState)
{
  try
  {
    return ActivateParam(newState, true);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Palauttaa currentin paikan suhteellisen sijainnin (esim. gridin areassa)
 *
 * \return The current relative location
 */
// ----------------------------------------------------------------------

const NFmiPoint NFmiFastQueryInfo::RelativePoint() const
{
  try
  {
    if (IsGrid())
    {
      int currentXIndex = (itsLocationIndex % itsGridXNumber);
      int currentYIndex = (itsLocationIndex / itsGridXNumber);
      double relativeX = currentXIndex / (itsGridXNumber - 1.);
      double relativeY = currentYIndex / (itsGridYNumber - 1.);
      return NFmiPoint(relativeX, relativeY);
    }
    return NFmiPoint();  // ei-grid:in tapausta ei voi laskea
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theTimeOffset Undocumented
 * \param theXOffset Undocumented
 * \param theYOffset Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

float NFmiFastQueryInfo::PeekValue(int theTimeOffset, int theXOffset, int theYOffset)
{
  try
  {
    unsigned long locationIndex = itsLocationIndex;

    if (IsGrid())
    {
      int currentXIndex = (locationIndex % itsGridXNumber) + theXOffset;
      int currentYIndex = (locationIndex / itsGridXNumber) + theYOffset;

      // voiko tämän seuraavan tarkistuksen poistaa, kun indeksi tarkistetaan kuitenkin
      // Index-metodissa??
      if (currentXIndex >= 0 &&
          currentXIndex < int(itsGridXNumber) &&  // x- ja y-indeksien pitää pysyä gridin sisällä
                                                  // offsettien kera!
          currentYIndex >= 0 && currentYIndex < int(itsGridYNumber))
        locationIndex = locationIndex + theYOffset * itsGridXNumber + theXOffset;
      else
        locationIndex = static_cast<unsigned long>(-1);
    }
    else
      locationIndex = locationIndex + theXOffset;

    size_t idx = Index(itsParamIndex, locationIndex, itsLevelIndex, itsTimeIndex + theTimeOffset);
    return NFmiQueryInfo::PeekValue(idx);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theIndex Undocumented
 * \return Undocumented
 *
 * Note: This does not set the sub parameter flag properly if you are
 *       switching between sub parameters. Switch only between regular
 *       parameters and you are safe.
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::ParamIndex(unsigned long theIndex)
{
  try
  {
    if (theIndex >= itsParamSize)
    {
      itsParamIndex = static_cast<unsigned long>(-1);
      return false;
    }
    itsParamIndex = theIndex;
    fUseSubParam = false;
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theIndex Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::LocationIndex(unsigned long theIndex)
{
  try
  {
    if (theIndex >= itsLocationSize)
    {
      itsLocationIndex = static_cast<unsigned long>(-1);
      return false;
    }
    itsLocationIndex = theIndex;
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theIndex Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::LevelIndex(unsigned long theIndex)
{
  try
  {
    if (theIndex >= itsLevelSize)
    {
      itsLevelIndex = static_cast<unsigned long>(-1);
      return false;
    }
    itsLevelIndex = theIndex;
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theIndex Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::TimeIndex(unsigned long theIndex)
{
  try
  {
    if (theIndex >= itsTimeSize)
    {
      itsTimeIndex = static_cast<unsigned long>(-1);
      return false;
    }
    itsTimeIndex = theIndex;
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param moveBy Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::MoveUp(int moveBy)  // toimii vain gridi datalle oikein!!!
{
  try
  {
    int xLoc = itsLocationIndex % itsGridXNumber;
    int yLoc = itsLocationIndex / itsGridXNumber;
    yLoc += moveBy;
    if (yLoc < 0 || static_cast<unsigned int>(yLoc) >= itsGridYNumber)
      return false;  // ei liikuteta ulkopuolelle, eikä aseteta resettiin!!!

    itsLocationIndex = yLoc * itsGridXNumber + xLoc;
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param moveBy Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::MoveDown(int moveBy)  // toimii vain gridi datalle oikein!!!
{
  try
  {
    int xLoc = itsLocationIndex % itsGridXNumber;
    int yLoc = itsLocationIndex / itsGridXNumber;
    yLoc -= moveBy;
    if (yLoc < 0 || static_cast<unsigned int>(yLoc) >= itsGridYNumber)
      return false;  // ei liikuteta ulkopuolelle, eikä aseteta resettiin!!!

    itsLocationIndex = yLoc * itsGridXNumber + xLoc;
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param moveBy Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::MoveLeft(int moveBy)  // toimii vain gridi datalle oikein!!!
{
  try
  {
    int xLoc = itsLocationIndex % itsGridXNumber;
    int yLoc = itsLocationIndex / itsGridXNumber;
    xLoc -= moveBy;
    if (xLoc < 0 || static_cast<unsigned int>(xLoc) >= itsGridXNumber)
      return false;  // ei liikuteta ulkopuolelle, eikä aseteta resettiin!!!

    itsLocationIndex = yLoc * itsGridXNumber + xLoc;
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param moveBy Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::MoveRight(int moveBy)  // toimii vain gridi datalle oikein!!!
{
  try
  {
    int xLoc = itsLocationIndex % itsGridXNumber;
    int yLoc = itsLocationIndex / itsGridXNumber;
    xLoc += moveBy;
    if (xLoc < 0 || static_cast<unsigned int>(xLoc) >= itsGridXNumber)
      return false;  // ei liikuteta ulkopuolelle, eikä aseteta resettiin!!!

    itsLocationIndex = yLoc * itsGridXNumber + xLoc;
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::Top()  // toimii vain gridi datalle oikein!!!
{
  try
  {
    // tämä on hilan yläosa eli suurin y-indeksi
    int xLoc = itsLocationIndex % itsGridXNumber;
    int yLoc = itsGridYNumber - 1;

    itsLocationIndex = yLoc * itsGridXNumber + xLoc;
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::Bottom()  // toimii vain gridi datalle oikein!!!
{
  try
  {
    // tämä on hilan alaosa, eli 0 y-indeksi
    int xLoc = itsLocationIndex % itsGridXNumber;
    int yLoc = 0;

    itsLocationIndex = yLoc * itsGridXNumber + xLoc;
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::Left()  // toimii vain gridi datalle oikein!!!
{
  try
  {
    int xLoc = 0;
    int yLoc = itsLocationIndex / itsGridXNumber;

    itsLocationIndex = yLoc * itsGridXNumber + xLoc;
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::Right()  // toimii vain gridi datalle oikein!!!
{
  try
  {
    int xLoc = itsGridXNumber - 1;
    int yLoc = itsLocationIndex / itsGridXNumber;

    itsLocationIndex = yLoc * itsGridXNumber + xLoc;
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Palauttaa kaikki hilan XY-koordinaatit datamatriisiin
 *
 * \param theArea The projection in which to store the XY coordinates
 */
// ----------------------------------------------------------------------

Fmi::CoordinateMatrix NFmiFastQueryInfo::LocationsXY(const NFmiArea &theArea) const
{
  try
  {
    if (!IsGrid())
      return Fmi::CoordinateMatrix(0, 0);

    auto coords = LocationsWorldXY(theArea);

    auto nx = coords.width();
    auto ny = coords.height();

    for (auto j = 0ULL; j < ny; j++)
    {
      for (auto i = 0ULL; i < nx; i++)
      {
        coords.set(i, j, theArea.WorldXYToXY(coords(i, j)));
      }
    }

    return coords;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Palauttaa kaikki hilan WorldXY-koordinaatit datamatriisiin
 *
 * \param theMatrix The matrix in which to store the coordinates
 * \param theArea The projection in which to store the world XY coordinates
 */
// ----------------------------------------------------------------------

Fmi::CoordinateMatrix NFmiFastQueryInfo::LocationsWorldXY(const NFmiArea &theArea) const
{
  try
  {
    if (!IsGrid())
      return Fmi::CoordinateMatrix(0, 0);

    auto coords = CoordinateMatrix();

    Fmi::CoordinateTransformation transformation(Area()->SpatialReference(),
                                                 theArea.SpatialReference());
    coords.transform(transformation);
    return coords;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Palauttaa hilan data-arvot halutulta croppaus alueelta annettuun datamatriisiin.
 * Croppaus alue annetaan hila indekseinä x1,y1 ja x2,y2, jotka muodostavat hilaindeksi-
 * laatikon, joka cropataan (x ja y indeksit alkavat 0:sta).
 * Jos asema dataa, ei tehdä mitään.
 *
 * \param theMatrix The matrix in which to store the values
 */
// ----------------------------------------------------------------------

NFmiDataMatrix<float> NFmiFastQueryInfo::CroppedValues(int x1, int y1, int x2, int y2) const
{
  try
  {
    auto nx = (x2 - x1 + 1);
    auto ny = (y2 - y1 + 1);

    NFmiDataMatrix<float> values(nx, ny, kFloatMissing);

    if (IsGrid())
    {
      long long idx = Index(itsParamIndex, 0, itsLevelIndex, itsTimeIndex);
      long long offset = Index(itsParamIndex, 1, itsLevelIndex, itsTimeIndex) - idx;
      long long totalLineOffset = offset * itsGridXNumber;  // tällä hypitään kokonaisia rivejä
      long long startLineOffset = offset * x1;              // tällä hypitään rivin alku
      long long endLineOffset = offset * (itsGridXNumber - x2 - 1);  // tällä hypitään rivin loppu

      // Mika: Must have this loop order so that the offset trick works

      idx += totalLineOffset * y1;  // hypätään ensin alusta halutulle riville
      for (int j = 0; j < ny; j++)
      {
        idx += startLineOffset;       // hypätään cropatun rivin alusta haluttuun kohtaan
        for (int i = 0; i < nx; i++)  // pientä optimointia olisi jos for loopit saisi toisin päin
        {
          values[i][j] = NFmiQueryInfo::PeekValue(idx);
          idx += offset;
        }
        idx += endLineOffset;  // lopuksi pitää hypätä vielä cropattu rivin loppu pois
      }
    }

    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

namespace
{
float InterpolationHelper(float theValue1, float theValue2, float theFactor1)
{
  try
  {
    if (theValue1 == kFloatMissing && theValue2 == kFloatMissing)
      return kFloatMissing;
    if (theValue1 == kFloatMissing || theValue2 == kFloatMissing)
    {
      // Jos toinen arvoista puuttuva, palautetaan suoraan se arvo, jota lähempänä theFactor1 on,
      // oli se puuttuva tai ei Jos theFactor1 on 1, ollaan theValue1:n ajassa kiinni ja jos se on
      // 0, ollaan theValue2:n ajassa kiinni
      if (theFactor1 <= 0.5)
        return theValue2;
      return theValue1;
    }

    return theFactor1 * theValue1 + (1 - theFactor1) * theValue2;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}
}  // namespace

// Luokka jonka avulla tehdään matriisi aikainterpolaatioita hallitummin
class TimeInterpolationData
{
 public:
  bool doNearestTimeIfPossible = false;
  bool isGrid = false;
  bool hasWantedTime = false;
  unsigned long oldTimeIndex = gMissingIndex;
  bool isInsideAtAll = false;
  NFmiMetTime previousTime = NFmiMetTime::gMissingTime;
  unsigned long previousTimeIndex = gMissingIndex;
  float previousToInterpolatedTimeDifferenceInMinutes = 0;
  NFmiMetTime nextTime = NFmiMetTime::gMissingTime;
  unsigned long nextTimeIndex = gMissingIndex;
  float previousToNextTimeDifferenceInMinutes = 0;

  TimeInterpolationData(NFmiFastQueryInfo &info,
                        const NFmiMetTime &theInterpolatedTime,
                        long theTimeRangeInMinutes = kLongMissing,
                        bool doNearestTimeIfPossible = false)
  {
    try
    {
      this->doNearestTimeIfPossible = doNearestTimeIfPossible;
      oldTimeIndex = info.TimeIndex();
      isGrid = info.IsGrid();
      if (isGrid)
      {
        if (info.Time(theInterpolatedTime))
        {
          hasWantedTime = true;
          return;
        }

        if (this->doNearestTimeIfPossible)
        {
          if (info.TimeToNearestStep(theInterpolatedTime, kCenter, theTimeRangeInMinutes))
          {
            SetPreviousTimeValues(info, theInterpolatedTime);
          }
        }
        else
        {
          isInsideAtAll = info.IsInside(theInterpolatedTime);
          if (isInsideAtAll)
          {
            if (info.TimeToNearestStep(theInterpolatedTime, kBackward, theTimeRangeInMinutes) ||
                this->doNearestTimeIfPossible)
            {
              SetPreviousTimeValues(info, theInterpolatedTime);
              if (info.TimeToNearestStep(theInterpolatedTime, kForward, theTimeRangeInMinutes))
              {
                nextTime = info.Time();
                nextTimeIndex = info.TimeIndex();
                previousToNextTimeDifferenceInMinutes =
                    static_cast<float>(nextTime.DifferenceInMinutes(previousTime));
              }
            }
          }
        }
      }
    }
    catch (...)
    {
      throw Fmi::Exception::Trace(BCP, "Operation failed!");
    }
  }

  bool CanGetValues() const
  {
    try
    {
      if (!isGrid)
        return false;
      if (hasWantedTime)
        return true;
      if (doNearestTimeIfPossible)
      {
        if (previousTimeIndex == gMissingIndex && nextTimeIndex == gMissingIndex)
          return false;
      }
      else
      {
        if (!isInsideAtAll)
          return false;
        if (previousTimeIndex == gMissingIndex || nextTimeIndex == gMissingIndex)
          return false;
      }

      return true;
    }
    catch (...)
    {
      throw Fmi::Exception::Trace(BCP, "Operation failed!");
    }
  }

  bool HasWantedTime() const
  {
    try
    {
      return hasWantedTime;
    }
    catch (...)
    {
      throw Fmi::Exception::Trace(BCP, "Operation failed!");
    }
  }

  bool DoNearestTime() const
  {
    try
    {
      if (doNearestTimeIfPossible)
      {
        if (previousTimeIndex != gMissingIndex && nextTimeIndex == gMissingIndex)
          return true;
        if (previousTimeIndex == gMissingIndex && nextTimeIndex != gMissingIndex)
          return true;
      }

      return false;
    }
    catch (...)
    {
      throw Fmi::Exception::Trace(BCP, "Operation failed!");
    }
  }

  void SetPreviousTimeValues(const NFmiFastQueryInfo& info, const NFmiMetTime& theInterpolatedTime)
  {
    try
    {
      previousTime = info.Time();
      previousTimeIndex = info.TimeIndex();
      previousToInterpolatedTimeDifferenceInMinutes =
          static_cast<float>(theInterpolatedTime.DifferenceInMinutes(previousTime));
    }
    catch (...)
    {
      throw Fmi::Exception::Trace(BCP, "Operation failed!");
    }
  }
};

// ----------------------------------------------------------------------
/*!
 * Palauttaa kaikki hilan data-arvot annettuun datamatriisiin haluttuun
 * aikaan interpoloituna.
 *
 * \param theMatrix The matrix in which to store the values
 * \param theInterpolatedTime The desired time
 */
// ----------------------------------------------------------------------

// ----------------------------------------------------------------------
/*!
 * Palauttaa kaikki hilan data-arvot annettuun datamatriisiin haluttuun
 * aikaan interpoloituna.
 *
 * \param theMatrix The matrix in which to store the values
 * \param theInterpolatedTime The desired time
 */
// ----------------------------------------------------------------------
NFmiDataMatrix<float> NFmiFastQueryInfo::Values(const NFmiMetTime &theInterpolatedTime)
{
  try
  {
    return NFmiFastQueryInfo::Values(theInterpolatedTime, kLongMissing);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

NFmiDataMatrix<float> NFmiFastQueryInfo::Values(const NFmiMetTime &theInterpolatedTime,
                                                long theTimeRangeInMinutes,
                                                bool doNearestTimeIfPossible)
{
  try
  {
    TimeInterpolationData timeInterpolationData(
        *this, theInterpolatedTime, theTimeRangeInMinutes, doNearestTimeIfPossible);
    if (!timeInterpolationData.CanGetValues())
    {
      TimeIndex(timeInterpolationData.oldTimeIndex);
      return {};
    }

    // Handle exact existing time
    if (timeInterpolationData.HasWantedTime())
    {
      auto values = Values();
      TimeIndex(timeInterpolationData.oldTimeIndex);
      return values;
    }

    if (timeInterpolationData.DoNearestTime())
    {
      if (timeInterpolationData.previousTimeIndex != gMissingIndex)
        TimeIndex(timeInterpolationData.previousTimeIndex);
      else
        TimeIndex(timeInterpolationData.nextTimeIndex);
      auto values = Values();
      TimeIndex(timeInterpolationData.oldTimeIndex);
      return values;
    }

    // Extract leftside and rightside data values

    TimeIndex(timeInterpolationData.previousTimeIndex);
    auto values1 = Values();

    TimeIndex(timeInterpolationData.nextTimeIndex);
    auto values2 = Values();

    auto diff1 = timeInterpolationData.previousToInterpolatedTimeDifferenceInMinutes;
    auto diff2 = timeInterpolationData.previousToNextTimeDifferenceInMinutes;

    float factor = 1 - diff1 / diff2;

    // Then interpolate the data. We must be careful to obey the interpolation
    // rules of both discrete data and combined parameters

    FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
    unsigned long param = Param().GetParam()->GetIdent();

    const auto nx = values1.NX();
    const auto ny = values2.NY();

    if (param == kFmiTotalWindMS)
    {
      NFmiTotalWind resultWind(itsInfoVersion);
      for (std::size_t j = 0; j < ny; j++)
        for (std::size_t i = 0; i < nx; i++)
        {
          NFmiTotalWind tempWind1(values1[i][j], kFmiPackedWind, itsInfoVersion);
          NFmiTotalWind tempWind2(values2[i][j], kFmiPackedWind, itsInfoVersion);
          resultWind.SetToWeightedMean(
              &tempWind1, factor, &tempWind2, 1 - factor, &tempWind1, 0, &tempWind1, 0);
          values1[i][j] = resultWind.TransformedFloatValue();
        }
      TimeIndex(timeInterpolationData.oldTimeIndex);
      return values1;
    }

    if (param == kFmiWeatherAndCloudiness)
    {
      NFmiWeatherAndCloudiness resultWeather(itsInfoVersion);
      for (std::size_t j = 0; j < ny; j++)
        for (std::size_t i = 0; i < nx; i++)
        {
          NFmiWeatherAndCloudiness tempWeather1(
              values1[i][j], kFmiPackedWeather, kFloatMissing, itsInfoVersion);
          NFmiWeatherAndCloudiness tempWeather2(
              values2[i][j], kFmiPackedWeather, kFloatMissing, itsInfoVersion);
          resultWeather.SetToWeightedMean(
              &tempWeather1, factor, &tempWeather2, 1 - factor, &tempWeather1, 0, &tempWeather1, 0);
          values1[i][j] = resultWeather.TransformedFloatValue();
        }
      TimeIndex(timeInterpolationData.oldTimeIndex);
      return values1;
    }

    if (interp != kLinearly)
    {
      TimeIndex(timeInterpolationData.oldTimeIndex);
      if (factor > 0.5)
        return values1;
      return values2;
    }

    for (std::size_t j = 0; j < ny; j++)
      for (std::size_t i = 0; i < nx; i++)
        values1[i][j] = InterpolationHelper(values1[i][j], values2[i][j], factor);

    TimeIndex(timeInterpolationData.oldTimeIndex);

    return values1;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param startIndex Undocumented
 * \param step Undocumented
 * \param count Undocumented
 * \param values Vector to fill (and resize to count elements) with values startIndex,
 * startIndex+step, startIndex+step*2, ..., startIndex+step*(count-1) - current iterators are
 * invalidated by the resizing! \return false if out-of-range, true otherwise
 */
// ----------------------------------------------------------------------
bool NFmiFastQueryInfo::GetValues(size_t startIndex,
                                  size_t step,
                                  size_t count,
                                  std::vector<float> &values) const
{
  if (itsRefRawData && itsRefRawData->GetValues(startIndex, step, count, values))
  {
    DoSubParamConversions(values, __FUNCTION__);
    return true;
  }

  return false;
}

bool NFmiFastQueryInfo::SetValues(size_t startIndex,
                                  size_t step,
                                  size_t count,
                                  const std::vector<float> &values)
{
  if (IsSubParamUsed())
    throw(std::runtime_error(std::string(__FUNCTION__) + ": No sub-param support yet!"));

  return itsRefRawData ? itsRefRawData->SetValues(startIndex, step, count, values) : false;
}

// ----------------------------------------------------------------------
/*!
 * \param startIndex Undocumented
 * \param rowCount Undocumented
 * \param rowStep Undocumented
 * \param columCount Undocumented
 * \param columnStep Undocumented
 * \param values Vector to fill (and resize to count elements) with values startIndex,
 * startIndex+rowStep, startIndex+rowStep*2, ..., startIndex+rowStep*(count-1),
 * startIndex+columnStep, startIndex+columnStep+rowStep ... - current iterators are invalidated by
 * the resizing! \return false if out-of-range, true otherwise
 */
// ----------------------------------------------------------------------
bool NFmiFastQueryInfo::GetValuesPartial(size_t startIndex,
                                         size_t rowCount,
                                         size_t rowStep,
                                         size_t columnCount,
                                         size_t columnStep,
                                         std::vector<float> &values) const
{
  if (itsRefRawData && itsRefRawData->GetValuesPartial(
                           startIndex, rowCount, rowStep, columnCount, columnStep, values))
  {
    DoSubParamConversions(values, __FUNCTION__);
    return true;
  }
  return false;
}

bool NFmiFastQueryInfo::GetLevelToVec(std::vector<float> &values)
{
  try
  {
    FirstLocation();
    size_t startIndex = Index();
    size_t step = SizeTimes() * SizeLevels();
    size_t count = SizeLocations();

    return GetValues(startIndex, step, count, values);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

void NFmiFastQueryInfo::DoSubParamConversions(std::vector<float>& values,
                                              const std::string& callingFunctionName) const
{
  if (IsSubParamUsed())
  {
    if (itsCombinedParamParser)
    {
      std::transform(begin(values),
                     end(values),
                     begin(values),
                     [this](const float &fVal) { return SubValueFromFloat(fVal); });
    }
    else
      throw(std::runtime_error(callingFunctionName + ": CombinedParamParser missing!"));
  }
}

bool NFmiFastQueryInfo::SetLevelFromVec(const std::vector<float> &values)
{
  if (IsSubParamUsed())
    throw(std::runtime_error(std::string(__FUNCTION__) + ": No sub-param support yet!"));

  FirstLocation();
  size_t startIndex = Index();
  size_t step = SizeTimes() * SizeLevels();
  size_t count = SizeLocations();

  return SetValues(startIndex, step, count, values);
}

bool NFmiFastQueryInfo::GetLevelToVecPartial(
    size_t x1, size_t y1, size_t x2, size_t y2, std::vector<float> &values)
{
  try
  {
    size_t columnCount = x2 - x1 + 1;
    if (columnCount <= 0 || columnCount > itsGridXNumber)
      throw Fmi::Exception(BCP, "Degenerate X axis");
    size_t columnStep = SizeTimes() * SizeLevels();

    FirstLocation();
    // An invalid index must not be made to look valid by adding to it
    if (Index() == static_cast<size_t>(-1))
      return false;
    size_t startIndex = Index() + (x1 + y1 * itsGridXNumber) * columnStep;

    size_t rowCount = y2 - y1 + 1;
    if (rowCount <= 0 || rowCount > itsGridYNumber)
      throw Fmi::Exception(BCP, "Degenerate Y axis");
    size_t rowStep = (itsGridXNumber - columnCount) * columnStep;

    return GetValuesPartial(startIndex, rowCount, rowStep, columnCount, columnStep, values);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

bool NFmiFastQueryInfo::GetCube(std::vector<float> &values)
{
  try
  {
    values.resize(SizeLocations() * SizeLevels());

    FirstLevel();
    FirstLocation();
    size_t startIndex = Index();
    size_t step = SizeTimes();
    size_t count = SizeLocations() * SizeLevels();

    return GetValues(startIndex, step, count, values);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

bool NFmiFastQueryInfo::GetInterpolatedLevel(std::vector<float> &values, const NFmiMetTime &time)
{
  try
  {
    auto oldTime = TimeIndex();
    values.resize(SizeLocations());
    std::fill(begin(values), end(values), kFloatMissing);
    std::vector<float> nextValues(SizeLocations(), kFloatMissing);

    NFmiTimeCache timeCache = CalcTimeCache(time);

    TimeIndex(timeCache.itsTimeIndex1);
    GetLevelToVec(values);

    TimeIndex(timeCache.itsTimeIndex2);
    GetLevelToVec(nextValues);

    NFmiDataIdent &param = Param();
    FmiInterpolationMethod interp = param.GetParam()->InterpolationMethod();
    auto parId = static_cast<FmiParameterName>(param.GetParamIdent());

    std::transform(values.begin(),
                   values.end(),
                   nextValues.begin(),
                   values.begin(),
                   [&](const float &a, const float &b)
                   { return CachedTimeInterpolatedValue(a, b, timeCache, interp, parId); });

    TimeIndex(oldTime);

    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

bool NFmiFastQueryInfo::GetInterpolatedCube(std::vector<float> &values, const NFmiMetTime &time)
{
  try
  {
    auto oldTime = TimeIndex();

    values.resize(SizeLocations() * SizeLevels());
    std::fill(begin(values), end(values), kFloatMissing);

    NFmiTimeCache timeCache = CalcTimeCache(time);
    NFmiDataIdent &param = Param();
    FmiInterpolationMethod interp = param.GetParam()->InterpolationMethod();
    auto parId = static_cast<FmiParameterName>(param.GetParamIdent());
    bool simpleInterp = (interp == kNoneInterpolation) || (interp == kNearestPoint);
    if ((simpleInterp && timeCache.itsOffset <= 0.5) || timeCache.itsOffset < 0.001)
    {
      TimeIndex(timeCache.itsTimeIndex1);
      GetCube(values);
    }
    else if ((simpleInterp && timeCache.itsOffset > 0.5) || timeCache.itsOffset > 0.999)
    {
      TimeIndex(timeCache.itsTimeIndex2);
      GetCube(values);
    }
    else
    {
      auto nextValues = values;

      TimeIndex(timeCache.itsTimeIndex1);
      GetCube(values);

      TimeIndex(timeCache.itsTimeIndex2);
      GetCube(nextValues);

      std::transform(values.begin(),
                     values.end(),
                     nextValues.begin(),
                     values.begin(),
                     [&](const float &a, const float &b)
                     { return CachedTimeInterpolatedValue(a, b, timeCache, interp, parId); });
    }

    TimeIndex(oldTime);

    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Palauttaa kaikki hilan data-arvot annettuun datamatriisiin haluttuun
 * aikaan interpoloituna.
 *
 * \param theMatrix The matrix in which to store the values
 * \param theInterpolatedTime The desired time
 */
// ----------------------------------------------------------------------
NFmiDataMatrix<float> NFmiFastQueryInfo::CroppedValues(
    const NFmiMetTime &theInterpolatedTime, int x1, int y1, int x2, int y2)
{
  try
  {
    return CroppedValues(theInterpolatedTime, x1, y1, x2, y2, kLongMissing, false);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

namespace
{
// ----------------------------------------------------------------------
/*!
 * \brief Interpolate cropped values in time obeying the rules of discrete data
 *        and combined parameters
 */
// ----------------------------------------------------------------------

void InterpolateCroppedValues(NFmiDataMatrix<float> &values,
                              const NFmiDataMatrix<float> &values1,
                              const NFmiDataMatrix<float> &values2,
                              float factor,
                              unsigned long param,
                              FmiInterpolationMethod interp,
                              double infoVersion)
{
  auto nx = static_cast<int>(values.NX());
  auto ny = static_cast<int>(values.NY());

  if (param == kFmiTotalWindMS)
  {
    NFmiTotalWind resultWind(infoVersion);
    for (int j = 0; j < ny; j++)
      for (int i = 0; i < nx; i++)
      {
        NFmiTotalWind tempWind1(values1[i][j], kFmiPackedWind, infoVersion);
        NFmiTotalWind tempWind2(values2[i][j], kFmiPackedWind, infoVersion);
        resultWind.SetToWeightedMean(
            &tempWind1, factor, &tempWind2, 1 - factor, &tempWind1, 0, &tempWind1, 0);
        values[i][j] = resultWind.TransformedFloatValue();
      }
  }
  else if (param == kFmiWeatherAndCloudiness)
  {
    NFmiWeatherAndCloudiness resultWeather(infoVersion);
    for (int j = 0; j < ny; j++)
      for (int i = 0; i < nx; i++)
      {
        NFmiWeatherAndCloudiness tempWeather1(
            values1[i][j], kFmiPackedWeather, kFloatMissing, infoVersion);
        NFmiWeatherAndCloudiness tempWeather2(
            values2[i][j], kFmiPackedWeather, kFloatMissing, infoVersion);
        resultWeather.SetToWeightedMean(
            &tempWeather1, factor, &tempWeather2, 1 - factor, &tempWeather1, 0, &tempWeather1, 0);
        values[i][j] = resultWeather.TransformedFloatValue();
      }
  }
  else if (interp != kLinearly)
  {
    if (factor > 0.5)
      values = values1;
    else
      values = values2;
  }
  else
  {
    for (int j = 0; j < ny; j++)
      for (int i = 0; i < nx; i++)
        values[i][j] = InterpolationHelper(values1[i][j], values2[i][j], factor);
  }
}
}  // namespace

NFmiDataMatrix<float> NFmiFastQueryInfo::CroppedValues(const NFmiMetTime &theInterpolatedTime,
                                                       int x1,
                                                       int y1,
                                                       int x2,
                                                       int y2,
                                                       long theTimeRangeInMinutes,
                                                       bool doNearestTimeIfPossible)
{
  try
  {
    TimeInterpolationData timeInterpolationData(
        *this, theInterpolatedTime, theTimeRangeInMinutes, doNearestTimeIfPossible);
    if (!timeInterpolationData.CanGetValues())
    {
      TimeIndex(timeInterpolationData.oldTimeIndex);
      return {};
    }

    // Handle exact existing time
    if (timeInterpolationData.HasWantedTime())
    {
      auto values = CroppedValues(x1, y1, x2, y2);
      TimeIndex(timeInterpolationData.oldTimeIndex);
      return values;
    }

    if (timeInterpolationData.DoNearestTime())
    {
      if (timeInterpolationData.previousTimeIndex != gMissingIndex)
        TimeIndex(timeInterpolationData.previousTimeIndex);
      else
        TimeIndex(timeInterpolationData.nextTimeIndex);
      auto values = CroppedValues(x1, y1, x2, y2);
      TimeIndex(timeInterpolationData.oldTimeIndex);
      return values;
    }

    // Extract leftside and rightside data values

    auto nx = (x2 - x1 + 1);
    auto ny = (y2 - y1 + 1);
    NFmiDataMatrix<float> values(nx, ny, kFloatMissing);

    NFmiDataMatrix<float> values1;
    NFmiDataMatrix<float> values2;

    TimeIndex(timeInterpolationData.previousTimeIndex);
    values1 = CroppedValues(x1, y1, x2, y2);

    TimeIndex(timeInterpolationData.nextTimeIndex);
    values2 = CroppedValues(x1, y1, x2, y2);

    auto diff1 = timeInterpolationData.previousToInterpolatedTimeDifferenceInMinutes;
    auto diff2 = timeInterpolationData.previousToNextTimeDifferenceInMinutes;

    float factor = 1 - diff1 / diff2;

    // Then interpolate the data. We must be careful to obey the interpolation
    // rules of both discrete data and combined parameters

    FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
    unsigned long param = Param().GetParam()->GetIdent();

    InterpolateCroppedValues(values, values1, values2, factor, param, interp, itsInfoVersion);

    TimeIndex(timeInterpolationData.oldTimeIndex);
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Palauttaa kaikki hilan data-arvot annettuun datamatriisiin. Lasketaan tulokset
 * käyttäen haluttua funktiota-datamodifieria (esim. min, max, sum). Laskuissa
 * käytetään annettua aikahaarukkaa (aika +- annetut aikaoffsetit).
 *
 * \param theMatrix The matrix in which to store the values
 * \param theFunction The function to apply to the data
 * \param theTime The desired time
 * \param theBackwardOffsetInMinutes The backward offset from theTime
 * \param theForwardOffsetInMinutes The forward offset from theTime
 * \todo Muuta toiminto käyttämään TimeDescriptoria, ei toimi vaihtuva aikaresoluutioiselle
 * datalle!!!!!!
 */
// ----------------------------------------------------------------------

NFmiDataMatrix<float> NFmiFastQueryInfo::Values(NFmiDataModifier *theFunction,
                                                const NFmiMetTime &theTime,
                                                int theBackwardOffsetInMinutes,
                                                int theForwardOffsetInMinutes)
{
  try
  {
    if (!(IsGrid() && theFunction))
      return {};

    int nx = itsGridXNumber;
    int ny = itsGridYNumber;
    NFmiDataMatrix<float> values(nx, ny, kFloatMissing);

    // **** Rakennetaan laskuja varten timebagi ****
    NFmiTimeBag validTimes(ValidTimes());
    NFmiMetTime tmpTime(
        theTime);  // aikaa pitää pystyä muuttamaan, joten tehdään siitä väliaikainen muuttuja
    tmpTime.ChangeByMinutes(-theBackwardOffsetInMinutes);
    if (!validTimes.IsInside(tmpTime))
      return values;  // offsetaika meni timebagin ohi, voidaan lopettaa
    // Mika: Tästä tulee jostain syystä overflow varoitus
    if (!validTimes.FindNearestTime(tmpTime))
      return values;  // laskettavan aikajakson alkuaikaa ei löytynyt, turha jatkaa
    if (validTimes.CurrentTime() <
        tmpTime)  // löytynyt aika oli pienempi kuin raja, kasvatetaan esaatua aikaa yhdellä
      if (!validTimes.Next())
        return values;  // jos Next epäonnistui, mentiin timebagin ulkopuolelle ja voidaan lopettaa
    NFmiMetTime startTime(validTimes.CurrentTime());

    tmpTime.ChangeByMinutes(
        theBackwardOffsetInMinutes +
        theForwardOffsetInMinutes);  // pitää liikuttaa takaisin nolla pisteeseen ja siitä eteen
    if (!validTimes.IsInside(tmpTime))
      return values;  // offsetaika meni timebagin ohi, voidaan lopettaa

    if (!validTimes.FindNearestTime(tmpTime))
      return values;  // laskettavan aikajakson loppuaikaa ei löytynyt, turha jatkaa
    if (validTimes.CurrentTime() > tmpTime)  // löytynyt aika oli suurempi kuin raja,
      // vähennetään saatua aikaa yhdellä
      // aika-askeleella
      if (!validTimes.Previous())
        return values;  // jos Previous epäonnistui, mentiin timebagin ulkopuolelle ja voidaan
    // lopettaa
    NFmiMetTime endTime(validTimes.CurrentTime());
    NFmiTimeBag calculatedTimes(startTime, endTime, validTimes.Resolution());
    // **** Rakennetaan laskuja varten timebagi ****

    ResetLocation();  // resetoi paikan (= yksi ennen alkua)
    for (int j = 0; j < ny; j++)
      for (int i = 0; i < nx; i++)
      {
        if (NextLocation())  // juoksutetaan  paikkaa ensin!
        {
          theFunction->Clear();  // nollataan datamodifier laskujen välillä
          CalcTimeData(theFunction, &calculatedTimes);
          float tmp =
              theFunction
                  ->CalculationResult();  // otetaan arvo talteen tähän vain debuggausta varten
          values[i][j] = tmp;
        }
      }

    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

NFmiDataMatrix<float> NFmiFastQueryInfo::Values(const Fmi::CoordinateMatrix &theLatlonMatrix,
                                                float P,
                                                float H)
{
  try
  {
    NFmiDataMatrix<float> values(theLatlonMatrix.width(), theLatlonMatrix.height(), kFloatMissing);

    // Cannot interpolate non-gridded data
    if (!HPlaceDescriptor().IsGrid())
      return values;

    bool doNormalInterpolation = (P == kFloatMissing && H == kFloatMissing);

    for (std::size_t j = 0; j < theLatlonMatrix.height(); j++)
      for (std::size_t i = 0; i < theLatlonMatrix.width(); i++)
      {
        const auto latlon = theLatlonMatrix(i, j);
        if (doNormalInterpolation)
          values[i][j] = InterpolatedValue(latlon);
        else if (H != kFloatMissing)
          values[i][j] = HeightValue(H, latlon);
        else
          values[i][j] = PressureLevelValue(P, latlon);
      }

    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

NFmiDataMatrix<float> NFmiFastQueryInfo::Values(const Fmi::CoordinateMatrix &theLatlonMatrix,
                                                const NFmiMetTime &theTime,
                                                float P,
                                                float H)
{
  try
  {
    return Values(theLatlonMatrix, theTime, P, H, kLongMissing, false);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

NFmiDataMatrix<float> NFmiFastQueryInfo::Values(const Fmi::CoordinateMatrix &theLatlonMatrix,
                                                const NFmiMetTime &theTime,
                                                float P,
                                                float H,
                                                long theTimeRangeInMinutes,
                                                bool doNearestTimeIfPossible)
{
  try
  {
    TimeInterpolationData timeInterpolationData(
        *this, theTime, theTimeRangeInMinutes, doNearestTimeIfPossible);
    if (!timeInterpolationData.CanGetValues())
    {
      TimeIndex(timeInterpolationData.oldTimeIndex);
      return {};
    }

    // Handle exact existing time
    if (timeInterpolationData.HasWantedTime())
    {
      auto values = Values(theLatlonMatrix, P, H);
      TimeIndex(timeInterpolationData.oldTimeIndex);
      return values;
    }

    if (timeInterpolationData.DoNearestTime())
    {
      if (timeInterpolationData.previousTimeIndex != gMissingIndex)
        TimeIndex(timeInterpolationData.previousTimeIndex);
      else
        TimeIndex(timeInterpolationData.nextTimeIndex);
      auto values = Values(theLatlonMatrix, P, H);
      TimeIndex(timeInterpolationData.oldTimeIndex);
      return values;
    }

    NFmiDataMatrix<float> values(theLatlonMatrix.width(), theLatlonMatrix.height(), kFloatMissing);

    bool doNormalInterpolation = (P == kFloatMissing && H == kFloatMissing);
    // InterpolatedValue takes an int, for which no limit is zero (kLongMissing would become -1,
    // which rejects all values of time bag data)
    int maxMinuteRange =
        (theTimeRangeInMinutes == kLongMissing ? 0 : static_cast<int>(theTimeRangeInMinutes));
    for (std::size_t j = 0; j < theLatlonMatrix.height(); j++)
    {
      for (std::size_t i = 0; i < theLatlonMatrix.width(); i++)
      {
        const NFmiPoint &latlon = theLatlonMatrix(i, j);
        if (doNormalInterpolation)
          values[i][j] = InterpolatedValue(latlon, theTime, maxMinuteRange);
        else if (H != kFloatMissing)
          values[i][j] =
              HeightValue(H, latlon, theTime, static_cast<unsigned long>(theTimeRangeInMinutes));
        else
          values[i][j] = PressureLevelValue(
              P, latlon, theTime, static_cast<unsigned long>(theTimeRangeInMinutes));
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Asettaa kaikki hilan data-arvot annetusta datamatriisista
 * Pitää olla samankokoinen kuin hilan! Osaa hanskata myös aliparametrit.
 *
 * \param theMatrix Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::SetValues(const NFmiDataMatrix<float> &theMatrix)
{
  try
  {
    if (IsGrid())
    {
      unsigned int nx = itsGridXNumber;
      unsigned int ny = itsGridYNumber;
      if (nx == theMatrix.NX() && ny == theMatrix.NY())
      {
        long long idx = Index(itsParamIndex, 0, itsLevelIndex, itsTimeIndex);
        long long offset = Index(itsParamIndex, 1, itsLevelIndex, itsTimeIndex) - idx;

        // Mika: Must have this loop order so that the offset trick works

        for (unsigned int j = 0; j < ny; j++)
          for (unsigned int i = 0; i < nx; i++)
          {
            PokeValue(idx, theMatrix[i][j]);
            idx += offset;
          }
        return true;
      }
    }
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 * \todo Should return an std::shared_ptr instead
 */
// ----------------------------------------------------------------------

NFmiQueryInfo *NFmiFastQueryInfo::Clone() const
{
  try
  {
    return new NFmiFastQueryInfo(*this);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}
// ----------------------------------------------------------------------
/*!
 * \brief Get the float value at the index, subparam or not
 *
 * \return The value
 */
// ----------------------------------------------------------------------

float NFmiFastQueryInfo::GetFloatValue(size_t theIndex) const
{
  try
  {
    float value = IndexFloatValue(theIndex);

    if (!IsSubParamUsed())
      return value;

    if (!itsCombinedParamParser)
      return kFloatMissing;

    itsCombinedParamParser->TransformFromFloatValue(value);
    return static_cast<float>(itsCombinedParamParser->SubValue(
        FmiParameterName(itsParamDescriptor->Param(false).GetParam()->GetIdent())));
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::LastParam(bool fIgnoreSubParam)
{
  try
  {
    itsParamIndex = itsParamSize - 1;
    fUseSubParam = false;
    if (!fIgnoreSubParam)
    {
      // tämä on viritys, etsitään mahd. viimeinen aliparametreista paramDescriptorista loopissa
      for (; itsParamDescriptor->Next(false);)
        ;
      itsParamIndex = itsParamSize - 1;  // asetetaan indeksi taas viimeiseen
      fUseSubParam = itsParamDescriptor->IsSubParamUsed();

      if (fUseSubParam)
      {
        NFmiDataIdent &param =
            itsParamDescriptor->Param(true);  // huom! tässä pitää pyytää yliparametria (->true)
        ChangeCombinedParamParser(param);
      }
    }
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

namespace
{
// Laskee logaritmisessa asteikossa interpoloidun arvon.
// Käytetään esim. logaritmisen paine asteikon kanssa.
// Palauttaa x:ää vastaavan y:n, kun x1 arvoa vastaa y1 ja x2:n arvoa vastaa y2.
// eli x-parametrit ovat logaritmisella asteikolla (eli paineet ovat x-lukuja).
// Palauttaa x:ää vastaavan luvun y, joka on siis interpoloitu logaritmisesti.
double CalcLogInterpolatedValue(double x1, double x2, double x, double y1, double y2)
{
  try
  {
    double y = kFloatMissing;
    if (x1 != kFloatMissing && x2 != kFloatMissing && x != kFloatMissing)
    {
      if (x1 == x2)
        y = y1 != kFloatMissing ? y1 : y2;
      else if (y1 != kFloatMissing && y2 != kFloatMissing)
      {
        double w = (::log(x) - ::log(x1)) / (::log(x2) - ::log(x1));
        y = (1 - w) * y1 + w * y2;
      }
      else if (y1 != kFloatMissing)  // jos toinen -arvoista puuttuu annetaan arvoksi toinen
        y = y1;
      else if (y2 != kFloatMissing)  // jos toinen -arvoista puuttuu annetaan arvoksi toinen
        y = y2;
    }
    return y;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Laskee logaritmisessa asteikossa interpoloidun arvon.
// Käytetään esim. logaritmisen paine asteikon kanssa.
// Palauttaa x:ää vastaavan y:n, kun x1 arvoa vastaa y1 ja x2:n arvoa vastaa y2.
float CalcLogModLinearInterpolatedValue(
    float x1, float x2, float x, float y1, float y2, unsigned int modulo)
{
  try
  {
    float y = kFloatMissing;
    if (x1 != kFloatMissing && x2 != kFloatMissing && x != kFloatMissing)
    {
      if (x1 == x2)
        y = y1 != kFloatMissing ? y1 : y2;
      else if (y1 != kFloatMissing && y2 != kFloatMissing)
      {
        float w = (::log(x) - ::log(x1)) / (::log(x2) - ::log(x1));
        y = static_cast<float>(NFmiInterpolation::ModLinear(w, y1, y2, modulo));
      }
      else if (y1 != kFloatMissing)  // jos toinen -arvoista puuttuu annetaan arvoksi toinen
        y = y1;
      else if (y2 != kFloatMissing)  // jos toinen -arvoista puuttuu annetaan arvoksi toinen
        y = y2;
    }
    return y;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

float CalcLogInterpolatedWindWectorValue(float x1, float x2, float x, float wv1, float wv2)
{
  try
  {
    float y = kFloatMissing;
    if (wv1 != kFloatMissing && wv2 != kFloatMissing)
    {
      float wd1 = (static_cast<int>(wv1) % 100) * 10.F;
      auto ws1 = static_cast<float>(static_cast<int>(wv1) / 100);
      float wd2 = (static_cast<int>(wv2) % 100) * 10.F;
      auto ws2 = static_cast<float>(static_cast<int>(wv2) / 100);

      float wdInterp = CalcLogModLinearInterpolatedValue(x1, x2, x, wd1, wd2, 360);
      auto wsInterp = static_cast<float>(CalcLogInterpolatedValue(x1, x2, x, ws1, ws2));
      if (wdInterp != kFloatMissing && wsInterp != kFloatMissing)
      {
        y = static_cast<float>(round(wsInterp) * 100 + round(wdInterp / 10.));
      }
    }
    else if (wv1 != kFloatMissing)
      y = wv1;
    else if (wv2 != kFloatMissing)
      y = wv2;
    return y;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

double GetLogarithmicFactor(double x1, double x2, double x)
{
  try
  {
    double w = (::log(x) - ::log(x1)) / (::log(x2) - ::log(x1));
    return w;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}
}  // namespace

bool NFmiFastQueryInfo::GetLocationIndex(const NFmiPoint &theLatlon, double &xInd, double &yInd)
{
  try
  {
    if (Grid())
    {
      if (Grid()->Area()->IsInside(theLatlon))
      {
        NFmiPoint gpoint = Grid()->LatLonToGrid(theLatlon);
        xInd = gpoint.X();
        yInd = gpoint.Y();
        return true;
      }
    }
    xInd = -1;
    yInd = -1;
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

bool NFmiFastQueryInfo::GetTimeIndex(const NFmiMetTime &theTime, double &tInd)
{
  try
  {
    if (Time(theTime))
    {
      tInd = TimeIndex();
      return true;
    }
    if (IsInside(theTime))
    {
      if (FindNearestTime(theTime, kBackward))  // pitäisi löytyä, eikä ole reunalla, koska edellä
                                                // on kokeiltu, löytyykö theTime jo suoraan
      {
        NFmiMetTime time1(Time());
        unsigned long timeIndex = TimeIndex();
        NextTime();  // tämänkin pitää löytyä
        NFmiMetTime time2(Time());

        auto totalDiff = static_cast<float>(time2.DifferenceInMinutes(time1));
        auto diff1 = static_cast<float>(theTime.DifferenceInMinutes(time1));
        if (totalDiff)
        {
          float offset = (diff1 / totalDiff);
          tInd = timeIndex + offset;
          return true;
        }
      }
    }
    tInd = -1;
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Tällä metodilla halutaan sellainen paine arvo ja paine-level-indeksi, joka
// on aina maanpinta levelin ja ylimmän ilmakehä levelin välissä tai niiden rajalla.
bool NFmiFastQueryInfo::GetFixedPressureLevelIndex(const NFmiPoint &theLatlon,
                                                   const NFmiMetTime &theTime,
                                                   double &pressure,
                                                   double &pInd)
{
  auto status = GetLevelIndex(theLatlon, theTime, pressure, pInd);
  if (!status || pInd < 0)
  {
    // Jokin meni pieleen ja nyt halutaan fiksata paine ja paineLevelIndex arvot
    double maxPressureLevelIndex = SizeLevels() - 1.;
    auto P_0 = kFloatMissing;
    auto P_n = kFloatMissing;

    if (fPressureLevelDataAvailable)
    {
      P_0 = itsPressureLevelDataPressures.front();
      P_n = itsPressureLevelDataPressures.back();
    }
    else if (fPressureValueAvailable)
    {
      // Ikävää otetaan originaali parametri asetukset talteen ja laitetaan paine parametri päälle
      unsigned long oldParamIndex = ParamIndex();
      bool oldFSubParamUsed = fUseSubParam;
      ParamIndex(itsPressureParamIndex);
      fUseSubParam = false;

      FirstLevel();
      P_0 = InterpolatedValue(theLatlon, theTime);
      LastLevel();
      P_n = InterpolatedValue(theLatlon, theTime);

      // Ikävää palautetaan originaali parametri asetukset takaisin
      ParamIndex(oldParamIndex);
      fUseSubParam = oldFSubParamUsed;
    }

    // Reuna arvot otetaan sen mukaan kumpaa päätä originaali pressure arvo oli
    if (std::fabs(P_0 - pressure) < std::fabs(P_n - pressure))
    {
      pInd = 0;
      pressure = P_0;
    }
    else
    {
      pInd = maxPressureLevelIndex;
      pressure = P_n;
    }
  }
  return pressure != kFloatMissing;
}

// ----------------------------------------------------------------------
/*!
 * \brief GetLevelIndex for pressure level data
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::GetLevelIndexFromLevelPressures(double pressure, double &pInd)
{
  const double P_epsilon = 0.001;  // joskus interpoloinnit antavat ilmeisesti pieniä heittoja,
  // jotka pitää ottaa huomioon, kun ollaan datan ala/ylä rajalla
  float firstPressureValue = itsPressureLevelDataPressures[0];
  // huom! isUnder on true myös jos P == 1. painearvo
  bool isUnder = (firstPressureValue != kFloatMissing)
                     ? (pressure <= firstPressureValue)
                     : fPressureParamIsRising;  // jos 1. paine oli puuttuvaa, annetaan
                                                // sellainen arvo että voidaan jatkaa etsintöjä
  if (fPressureParamIsRising ^ isUnder)
  {  // jos risingHeight ja isUnder ovat joku molemmat true tai false, voidaan jatkaa, koska
     // haluttu korkeus voi vielä löytyä
    bool isUnderNow = isUnder;
    float lastPressure = firstPressureValue;
    float pressureValue = kFloatMissing;
    bool foundWantedLevels = false;
    int i = 0;
    for (; i < static_cast<int>(itsPressureLevelDataPressures.size());
         i++)  // HUOM! tämän haun voisi optimoida, jos tarpeeksi leveleita (>20 ?) ja käyttäisi
               // binary searchia
    {
      pressureValue = itsPressureLevelDataPressures[i];
      if (pressureValue != kFloatMissing)
        isUnderNow = (pressure - P_epsilon) <
                     pressureValue;  // pieni virhemarginaali (P_epsilon) piti laittaa
      if (isUnderNow !=
          isUnder)  // nyt mentiin kriittisen pisteen ohi, nyt voidaan tehdä laskut
      {
        foundWantedLevels = true;
        break;
      }
      lastPressure = pressureValue;
    }  // end of for loop
    if (foundWantedLevels)
    {
      double w = GetLogarithmicFactor(pressureValue, lastPressure, pressure);
      pInd = i - w;
      return true;
    }
    // The last level itself is never passed: accept it when the pressure is on it
    for (i = static_cast<int>(itsPressureLevelDataPressures.size()) - 1; i >= 0; i--)
    {
      pressureValue = itsPressureLevelDataPressures[i];
      if (pressureValue != kFloatMissing)
      {
        if (std::abs(pressure - pressureValue) <= P_epsilon)
        {
          pInd = i;
          return true;
        }
        break;
      }
    }
  }
  return false;
}

// ----------------------------------------------------------------------
/*!
 * \brief GetLevelIndex for data with a pressure parameter
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::GetLevelIndexFromPressureParam(const NFmiPoint &theLatlon,
                                                       const NFmiMetTime &theTime,
                                                       double pressure,
                                                       double &pInd)
{
  const double P_epsilon = 0.001;  // joskus interpoloinnit antavat ilmeisesti pieniä heittoja,
  // jotka pitää ottaa huomioon, kun ollaan datan ala/ylä rajalla
  // aluksi pitää järjestellä parametrin indeksi paine datan kohdalle ja
  // ottaa currentti paramindex talteen ja oliko
  // vanha parametri aliparametri, koska se nämä asetukset pitää laittaa kohdalleen
  // sitten kun haetaan haluttua parametria oikeilta paine pinnoilta.
  unsigned long oldParamIndex = ParamIndex();
  bool oldFSubParamUsed = fUseSubParam;
  ParamIndex(itsPressureParamIndex);
  fUseSubParam = false;

  FirstLevel();
  float firstPressureValue = InterpolatedValue(theLatlon, theTime);
  // huom! isUnder on true myös jos P == 1. painearvo
  bool isUnder = (firstPressureValue != kFloatMissing)
                     ? (pressure <= firstPressureValue)
                     : !fPressureParamIsRising;  // jos 1. paine oli puuttuvaa, annetaan
                                                 // sellainen arvo että voidaan jatkaa etsintöjä
  if (fPressureParamIsRising ^ isUnder)
  {  // jos risingHeight ja isUnder ovat joku molemmat true tai false, voidaan jatkaa, koska
     // haluttu korkeus voi vielä löytyä
    bool isUnderNow = isUnder;
    float lastPressure = firstPressureValue;
    float pressureValue = kFloatMissing;
    bool foundWantedLevels = false;
    for (ResetLevel(); NextLevel();)  // HUOM! tämän haun voisi optimoida, jos tarpeeksi
                                      // leveleita (>20 ?) ja käyttäisi binary searchia
    {
      pressureValue = InterpolatedValue(theLatlon, theTime);
      if (pressureValue != kFloatMissing)
        isUnderNow = (pressure - P_epsilon) <
                     pressureValue;  // pieni virhemarginaali (P_epsilon) piti laittaa
      if (isUnderNow !=
          isUnder)  // nyt mentiin kriittisen pisteen ohi, nyt voidaan tehdä laskut
      {
        foundWantedLevels = true;
        break;
      }
      lastPressure = pressureValue;
    }  // end of for loop

    if (!foundWantedLevels)
    {
      ParamIndex(oldParamIndex);  // laitetaan haluttu parametri taas 'päälle'
      fUseSubParam = oldFSubParamUsed;
      pInd = -1;
      return false;
    }

    // tee korkeus interpolointi nyt kun tiedetään halutut levelit
    ParamIndex(oldParamIndex);  // laitetaan haluttu parametri taas 'päälle'
    fUseSubParam = oldFSubParamUsed;
    //			if(!fPressureParamIsRising)
    //				PreviousLevel();

    double w = GetLogarithmicFactor(pressureValue, lastPressure, pressure);
    pInd = itsLevelIndex - w;
    return true;
  }
  ParamIndex(oldParamIndex);
  fUseSubParam = oldFSubParamUsed;
  pInd = -1;
  return false;
}

bool NFmiFastQueryInfo::GetLevelIndex(const NFmiPoint &theLatlon,
                                      const NFmiMetTime &theTime,
                                      double pressure,
                                      double &pInd)
{
  try
  {
    if (fPressureLevelDataAvailable)
      return GetLevelIndexFromLevelPressures(pressure, pInd);
    if (fPressureValueAvailable)
      return GetLevelIndexFromPressureParam(theLatlon, theTime, pressure, pInd);
    pInd = -1;
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

static const double kEpsilon = 0.001;  // tälläistä virhe rajaa käytetään kun tarkistellaan ollaanko
// tarpeeksi lähellä kokonaisluku indeksejä FastPressureLevelValue-metodeissa

// TODO kFmiWindDirection tapaus pitää koodata käyttämään NFmiInterpolation::WindInterpolator:ia
float NFmiFastQueryInfo::FastPressureLevelValue(double xInd, double yInd, double tInd, double pInd)
{
  try
  {
    // jos t % 1 == 0 (tarpeeksi lähellä)
    // timeindex = round(tInd)
    // return FastPressureLevelValue(double xInd, double yInd, double pInd)
    // muuten
    // timeindex = int(tInd)
    // T1 = FastPressureLevelValue(double xInd, double yInd, double pInd)
    // timeindex = int(tInd)+1
    // T2 = FastPressureLevelValue(double xInd, double yInd, double pInd)
    // T1 ja T2 interpolointi ajassa
    if (::fabs(tInd - round(tInd)) < kEpsilon)  // jos tarpeeksi lähellä yhtä aikaa
    {
      TimeIndex(static_cast<unsigned long>(round(tInd)));
      return FastPressureLevelValue(xInd, yInd, pInd);
    }

    TimeIndex(static_cast<unsigned long>(tInd));
    float value1 = FastPressureLevelValue(xInd, yInd, pInd);
    NextTime();  // tämänkin pitää löytyä
    float value2 = FastPressureLevelValue(xInd, yInd, pInd);

    double factor = tInd - static_cast<int>(tInd);
    float value = kFloatMissing;
    FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
    if (IsGrid() && interp == kLinearly)
    {  // lineaarinen interpolointi
      auto param = static_cast<FmiParameterName>(Param().GetParamIdent());
      if (param == kFmiWindVectorMS)
        value = static_cast<float>(NFmiInterpolation::WindVector(factor, value1, value2));
      else if (param == kFmiWindDirection || param == kFmiWaveDirection)
        value = static_cast<float>(NFmiInterpolation::ModLinear(factor, value1, value2, 360));
      else
        value = static_cast<float>(NFmiInterpolation::Linear(factor, value1, value2));
    }
    else
    {  // muut tapaukset eli nearest interpolointi
      if (factor < 0.5)
        value = value1;
      else
        value = value2;
    }
    return value;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// TODO kFmiWindDirection tapaus pitää koodata käyttämään NFmiInterpolation::WindInterpolator:ia
float NFmiFastQueryInfo::FastPressureLevelValue(double xInd, double yInd, double pInd)
{
  try
  {
    // jos p % 1 == 0 (tarpeeksi lähellä)
    // levelindex = round(pInd)
    // return FastPressureLevelValue(double xInd, double yInd)
    // muuten
    // levelindex = int(pInd)
    // P1 = FastPressureLevelValue(double xInd, double yInd)
    // levelindex = int(pInd)+1
    // P2 = FastPressureLevelValue(double xInd, double yInd)
    // P1 ja P2 interpolointi logaritmisesti (oikeasti lineaarisesti, koska pInd:issä on jo
    // logaritmien painotus) paineen mukaan
    if (::fabs(pInd - round(pInd)) < kEpsilon)  // jos tarpeeksi lähellä yhtä leveliä
    {
      LevelIndex(static_cast<unsigned long>(round(pInd)));
      return FastPressureLevelValue(xInd, yInd);
    }

    LevelIndex(static_cast<unsigned long>(pInd));
    float value1 = FastPressureLevelValue(xInd, yInd);
    NextLevel();
    float value2 = FastPressureLevelValue(xInd, yInd);
    double factor =
        pInd - static_cast<int>(
                   pInd);  // huom! tässä factorissa on jo otettu huomioon logaritminen kerroin

    float value = kFloatMissing;
    FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
    if (IsGrid() && interp == kLinearly)
    {  // lineaarinen interpolointi
      auto param = static_cast<FmiParameterName>(Param().GetParamIdent());
      if (param == kFmiWindVectorMS)
        value = static_cast<float>(NFmiInterpolation::WindVector(factor, value1, value2));
      else if (param == kFmiWindDirection || param == kFmiWaveDirection)
        value = static_cast<float>(NFmiInterpolation::ModLinear(factor, value1, value2, 360));
      else
        value = static_cast<float>(NFmiInterpolation::Linear(factor, value1, value2));
    }
    else
    {  // muut tapaukset eli nearest interpolointi
      if (factor < 0.5)
        value = value1;
      else
        value = value2;
    }
    return value;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// TODO kFmiWindDirection tapaus pitää koodata käyttämään NFmiInterpolation::WindInterpolator:ia
float NFmiFastQueryInfo::FastPressureLevelValue(double xInd, double yInd)
{
  try
  {
    // jos x % 1 == 0 ja y % 1 == 0 (tarpeeksi lähellä)
    // locationindex = CalcLocIndex(round(xInd), round(yInd))
    // return FloatValue()
    // muuten
    // locationindex = CalcLocIndex(int(xInd), int(yInd))
    // bl = FloatValue()
    // MoveRight()
    // br = FloatValue()
    // MoveUp()
    // tr = FloatValue()
    // MoveLeft()
    // tl = FloatValue()
    // interpoloi paikan suhteen
    int nearestLocIndex = GetGridDataIndex(itsGridXNumber,
                                           static_cast<unsigned long>(round(xInd)),
                                           static_cast<unsigned long>(round(yInd)));
    float value = kFloatMissing;
    FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
    if (interp == kLinearly && IsGrid())  // onko lineaarinen interpolointi ja hila dataa
    {
      // optimointia, jos ollaan tarpeeksi lähellä hilaa, palautetaan suoraan hilan arvo
      if (::fabs(xInd - round(xInd)) < kEpsilon && ::fabs(yInd - round(yInd)) < kEpsilon)
      {
        LocationIndex(nearestLocIndex);
        return FloatValue();
      }

      int bottomLeftLocIndex =
          GetGridDataIndex(itsGridXNumber, static_cast<int>(xInd), static_cast<int>(yInd));
      LocationIndex(bottomLeftLocIndex);
      float bottomLeftValue = FloatValue();
      // The move fails on the east edge, then the move back must be skipped
      bool movedRight = MoveRight();
      float bottomRightValue = FloatValue();
      MoveUp();
      float topRightValue = FloatValue();
      if (movedRight)
        MoveLeft();
      float topLeftValue = FloatValue();

      // The corner of the cell is the grid point truncated towards zero, also for a point
      // slightly outside the west or the south edge of the grid
      auto param = static_cast<FmiParameterName>(Param().GetParamIdent());
      double dx = std::max(0.0, xInd - std::trunc(xInd));
      double dy = std::max(0.0, yInd - std::trunc(yInd));
      if (param == kFmiWindVectorMS)
        value = static_cast<float>(NFmiInterpolation::WindVector(
            dx, dy, topLeftValue, topRightValue, bottomLeftValue, bottomRightValue));
      else if (param == kFmiWindDirection || param == kFmiWaveDirection)
        value = static_cast<float>(NFmiInterpolation::ModBiLinear(
            dx, dy, topLeftValue, topRightValue, bottomLeftValue, bottomRightValue, 360));
      else
        value = static_cast<float>(NFmiInterpolation::BiLinear(
            dx, dy, topLeftValue, topRightValue, bottomLeftValue, bottomRightValue));

      return value;
    }
    LocationIndex(nearestLocIndex);  // tämä hakee nearest paikan jos löytää
    return FloatValue();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Palauttaa PressureLevelValue-metodia varten paineparametrin tai asetetun painepinnan arvon, tai
// palauttaa puuttuvan arvon jos sellaista ei löydy.
float NFmiFastQueryInfo::GetCurrentLevelPressure()
{
  try
  {
    if (!PressureDataAvailable())  // Tarkistetaan että datassa on P parametri tai painepintadataa
      return kFloatMissing;

    if (fPressureValueAvailable)
    {
      // Talletetaan originaali parametrin asetukset
      unsigned long oldParamIndex = ParamIndex();
      bool oldFSubParamUsed = fUseSubParam;
      // Asetetaan paineparametri päälle
      ParamIndex(itsPressureParamIndex);
      fUseSubParam = false;

      float value = FloatValue();

      // Palautetaan originaali parametrin asetukset
      ParamIndex(oldParamIndex);
      fUseSubParam = oldFSubParamUsed;

      return value;
    }
    return itsPressureLevelDataPressures[LevelIndex()];
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

float NFmiFastQueryInfo::GetCurrentLevelPressure(const NFmiPoint &theLatlon)
{
  try
  {
    if (!PressureDataAvailable())  // Tarkistetaan että datassa on P parametri tai painepintadataa
      return kFloatMissing;

    if (fPressureValueAvailable)
    {
      // Talletetaan originaali parametrin asetukset
      unsigned long oldParamIndex = ParamIndex();
      bool oldFSubParamUsed = fUseSubParam;
      // Asetetaan paineparametri päälle
      ParamIndex(itsPressureParamIndex);
      fUseSubParam = false;

      float value = InterpolatedValue(theLatlon);

      // Palautetaan originaali parametrin asetukset
      ParamIndex(oldParamIndex);
      fUseSubParam = oldFSubParamUsed;

      return value;
    }
    return itsPressureLevelDataPressures[LevelIndex()];
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

float NFmiFastQueryInfo::GetCurrentLevelPressure(const NFmiPoint &theLatlon,
                                                 const NFmiMetTime &theTime)
{
  try
  {
    if (!PressureDataAvailable())  // Tarkistetaan että datassa on P parametri tai painepintadataa
      return kFloatMissing;

    if (fPressureValueAvailable)
    {
      // Talletetaan originaali parametrin asetukset
      unsigned long oldParamIndex = ParamIndex();
      bool oldFSubParamUsed = fUseSubParam;
      // Asetetaan paineparametri päälle
      ParamIndex(itsPressureParamIndex);
      fUseSubParam = false;

      float value = InterpolatedValue(theLatlon, theTime);

      // Palautetaan originaali parametrin asetukset
      ParamIndex(oldParamIndex);
      fUseSubParam = oldFSubParamUsed;

      return value;
    }

    return itsPressureLevelDataPressures[LevelIndex()];
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Etsii PressureLevelValue-metodia varten 1. paine arvon, mikä ei ole puuttuvaa, tai
// palauttaa puuttuvan arvon jos sellaista ei löydy.
float NFmiFastQueryInfo::FindFirstPressureValue()
{
  try
  {
    float firstPressureValue = kFloatMissing;
    FirstLevel();
    if (fPressureValueAvailable)
    {
      // aluksi pitää järjestellä parametrin indeksi paine datan kohdalle ja
      // ottaa currentti paramindex talteen ja oliko
      // vanha parametri aliparametri, koska se nämä asetukset pitää laittaa kohdalleen
      // sitten kun haetaan haluttua parametria oikeilta paine pinnoilta.
      unsigned long oldParamIndex = ParamIndex();
      bool oldFSubParamUsed = fUseSubParam;
      ParamIndex(itsPressureParamIndex);
      fUseSubParam = false;

      for (bool more = true; more; more = NextLevel())
      {
        firstPressureValue = FloatValue();
        if (firstPressureValue != kFloatMissing)
          break;
      }

      ParamIndex(oldParamIndex);
      fUseSubParam = oldFSubParamUsed;
    }
    else if (fPressureLevelDataAvailable)
    {  // painepinta data tapauksessa plautetaan vain 1. painpinnan arvo (se ei saisi olla
       // puuttuvaa)
      firstPressureValue = itsPressureLevelDataPressures[0];
    }
    return firstPressureValue;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

float NFmiFastQueryInfo::FindFirstHeightValue()
{
  try
  {
    float firstHeightValue = kFloatMissing;
    FirstLevel();
    if (fHeightValueAvailable)
    {
      for (bool more = true; more; more = NextLevel())
      {
        firstHeightValue = FloatValue();
        if (firstHeightValue != kFloatMissing)
          break;
      }
    }
    else if (fHeightLevelDataAvailable)
    {  // painepinta data tapauksessa plautetaan vain 1. painpinnan arvo (se ei saisi olla
       // puuttuvaa)
      firstHeightValue = itsHeightLevelDataHeights[0];
    }
    return firstHeightValue;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Interpolate the value at pressure P between the current level and the previous level
 */
// ----------------------------------------------------------------------

float NFmiFastQueryInfo::InterpolateBetweenPressureLevels(float P,
                                                          float pressureValue,
                                                          float lastPressure)
{
  // tee korkeus interpolointi nyt kun tiedetään halutut levelit
  float value1 = FloatValue();

  // Quick exit for exact match
  if (pressureValue == P)
    return value1;

  PreviousLevel();
  float value2 = FloatValue();

  // Quick exit for exact match
  if (lastPressure == P)
    return value2;

  FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
  if (IsGrid() && interp == kLinearly)
  {  // lineaarinen interpolointi
    auto param = static_cast<FmiParameterName>(Param().GetParamIdent());
    if (param == kFmiWindVectorMS)
      return CalcLogInterpolatedWindWectorValue(
          pressureValue, lastPressure, P, value1, value2);
    if (param == kFmiWindDirection || param == kFmiWaveDirection)
    {
      float factor = 1. - (::fabs(P - lastPressure) / ::fabs(lastPressure - pressureValue));
      return static_cast<float>(NFmiInterpolation::ModLinear(factor, value1, value2, 360));
    }
    return static_cast<float>(
        CalcLogInterpolatedValue(pressureValue, lastPressure, P, value1, value2));
  }
  // muut tapaukset eli nearest interpolointi
  if (::fabs(P - pressureValue) < ::fabs(P - lastPressure))
    return value1;
  return value2;
}

// TODO kFmiWindDirection tapaus pitää koodata käyttämään NFmiInterpolation::WindInterpolator:ia
float NFmiFastQueryInfo::PressureLevelValue(float P)
{
  try
  {
    float value = kFloatMissing;
    if (PressureDataAvailable())
    {
      float firstPressureValue = FindFirstPressureValue();
      if (firstPressureValue == kFloatMissing)
        return kFloatMissing;  // turha jatkaa, palautetaan puuttuvaa

      // quick exit if we found an exact match
      if (firstPressureValue == P)
        return FloatValue();

      // huom! isUnder on true myös jos P == 1. painearvo
      bool isUnder = (firstPressureValue != kFloatMissing)
                         ? (P <= firstPressureValue)
                         : fPressureParamIsRising;  // jos 1. paine oli puuttuvaa, annetaan
                                                    // sellainen arvo että voidaan jatkaa etsintöjä
      if (fPressureParamIsRising ^ isUnder)
      {  // jos fPressureParamIsRising on true ja isUnder on false (tai toisin päin), voidaan
         // jatkaa, koska haluttu korkeus voi vielä löytyä
        bool isUnderNow = isUnder;
        float lastPressure = firstPressureValue;
        float pressureValue = kFloatMissing;
        bool foundWantedLevels = false;
        for (ResetLevel(); NextLevel();)  // HUOM! tämän haun voisi optimoida, jos tarpeeksi
                                          // leveleita (>20 ?) ja käyttäisi binary searchia
        {
          pressureValue = GetCurrentLevelPressure();
          if (pressureValue != kFloatMissing)
            isUnderNow = P < pressureValue;
          if (isUnderNow !=
              isUnder)  // nyt mentiin kriittisen pisteen ohi, nyt voidaan tehdä laskut
          {
            foundWantedLevels = true;
            break;
          }
          lastPressure = pressureValue;
        }  // end of for loop

        if (!foundWantedLevels)
        {
          return kFloatMissing;
        }

        // tee korkeus interpolointi nyt kun tiedetään halutut levelit
        value = InterpolateBetweenPressureLevels(P, pressureValue, lastPressure);
      }
    }
    return value;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// TODO kFmiWindDirection tapaus pitää koodata käyttämään NFmiInterpolation::WindInterpolator:ia
float NFmiFastQueryInfo::PressureLevelValue(float P, const NFmiPoint &theLatlon)
{
  try
  {
    // The nearest location, which may be between the last and the first column of a global grid
    NFmiPoint gpoint;
    const bool found = (Location(theLatlon, &gpoint) || GlobalSeamLocation(gpoint));

    FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
    if (interp != kLinearly || !IsGrid())
      return PressureLevelValue(P);

    if (!PressureDataAvailable())  // Tarkistetaan että datassa on P parametri tai painepintadataa
      return kFloatMissing;

    if (!found)  // katsotaanko, oliko annettu piste hilan sisällä
      return kFloatMissing;

    float p1 = kFloatMissing;
    float p2 = kFloatMissing;

    for (ResetLevel(); NextLevel();)
    {
      p1 = p2;
      p2 = GetCurrentLevelPressure(theLatlon);

      if (p1 != kFloatMissing && p2 != kFloatMissing && std::min(p1, p2) <= P &&
          P <= std::max(p1, p2))
      {
        float value2 = InterpolatedValue(theLatlon);
        PreviousLevel();
        float value1 = InterpolatedValue(theLatlon);

        auto param = static_cast<FmiParameterName>(Param().GetParamIdent());
        if (param == kFmiWindVectorMS)
          return CalcLogInterpolatedWindWectorValue(p1, p2, P, value1, value2);
        if (param != kFmiWindDirection && param != kFmiWaveDirection)
          return static_cast<float>(CalcLogInterpolatedValue(p1, p2, P, value1, value2));

        float factor = ::fabs(P - p1) / ::fabs(p2 - p1);
        return static_cast<float>(NFmiInterpolation::ModLinear(factor, value1, value2, 360));
      }
    }

    // Failed to find the straddling levels
    return kFloatMissing;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// TODO kFmiWindDirection tapaus pitää koodata käyttämään NFmiInterpolation::WindInterpolator:ia
float NFmiFastQueryInfo::PressureLevelValue(float P,
                                            const NFmiPoint &theLatlon,
                                            const NFmiMetTime &theTime,
                                            unsigned long theTimeRangeInMinutes)
{
  try
  {
    bool isTimeInside = false;

    if (Time(theTime))
      return PressureLevelValue(P, theLatlon);
    if ((isTimeInside = IsInside(theTime)) && (theTimeRangeInMinutes > 0))
    {
      NFmiMetTime refTime(theTime);
      Fmi::DateTime rangeStartTime;
      Fmi::DateTime rangeEndTime;
      float value1 = kFloatMissing;

      if (theTimeRangeInMinutes != kUnsignedLongMissing)
      {
        rangeStartTime = theTime.PosixTime() - Fmi::Minutes(theTimeRangeInMinutes);
        rangeEndTime = theTime.PosixTime() + Fmi::Minutes(theTimeRangeInMinutes);
      }
      else
      {
        FirstTime();
        rangeStartTime = Time().PosixTime();
        LastTime();
        rangeEndTime = Time().PosixTime();
      }

      for (; ((value1 == kFloatMissing) &&
              FindNearestTime(refTime, kBackward, theTimeRangeInMinutes) &&
              (Time().PosixTime() >= rangeStartTime));)
      {
        value1 = PressureLevelValue(P, theLatlon);
        refTime = Time().PosixTime() - Fmi::Seconds(1);
      }

      auto time1 = Time();
      float value2 = kFloatMissing;

      for (refTime = theTime; ((value2 == kFloatMissing) &&
                               FindNearestTime(refTime, kForward, theTimeRangeInMinutes) &&
                               (Time().PosixTime() <= rangeEndTime));)
      {
        // Using minute step forwards because Fmi::Seconds get zeroed when constructing NFmiMetTime

        value2 = PressureLevelValue(P, theLatlon);
        refTime = Time().PosixTime() + Fmi::Minutes(1);
      }

      return Interpolate(Param(), theTime, time1, Time(), value1, value2);
    }
    else if (isTimeInside)
    {
      if (FindNearestTime(theTime, kBackward))  // pitäisi löytyä, eikä ole reunalla, koska edellä
                                                // on kokeiltu, löytyykö theTime jo suoraan
      {
        NFmiMetTime time1(Time());
        float value1 = PressureLevelValue(P, theLatlon);
        NextTime();  // tämänkin pitää löytyä
        NFmiMetTime time2(Time());
        float value2 = PressureLevelValue(P, theLatlon);
        float value = Interpolate(Param(), theTime, time1, time2, value1, value2);
        return value;
      }
    }
    return kFloatMissing;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

float NFmiFastQueryInfo::PressureLevelValue(float P,
                                            const NFmiPoint &theLatlon,
                                            const NFmiMetTime &theTime)
{
  try
  {
    return PressureLevelValue(P, theLatlon, theTime, 0);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// TODO kFmiWindDirection tapaus pitää koodata käyttämään NFmiInterpolation::WindInterpolator:ia
float NFmiFastQueryInfo::PressureLevelValue(float P, const NFmiMetTime &theTime)
{
  try
  {
    if (Time(theTime))
      return PressureLevelValue(P);
    if (IsInside(theTime))
    {
      if (FindNearestTime(theTime, kBackward))  // pitäisi löytyä, eikä ole reunalla, koska edellä
                                                // on kokeiltu, löytyykö theTime jo suoraan
      {
        NFmiMetTime time1(Time());
        float value1 = PressureLevelValue(P);
        NextTime();  // tämänkin pitää löytyä
        NFmiMetTime time2(Time());
        float value2 = PressureLevelValue(P);
        float value = Interpolate(Param(), theTime, time1, time2, value1, value2);
        return value;
      }
    }
    return kFloatMissing;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Interpolate the value at the given height between the current level and the previous
 *        level
 */
// ----------------------------------------------------------------------

float NFmiFastQueryInfo::InterpolateBetweenHeightLevels(float theHeight,
                                                        float heightValue,
                                                        float lastHeight)
{
  float value1 = FloatValue();
  PreviousLevel();
  float value2 = FloatValue();

  FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
  if (IsGrid() && interp == kLinearly)
  {  // lineaarinen interpolointi
    float factor = ::fabs(theHeight - lastHeight) / ::fabs(lastHeight - heightValue);
    auto param = static_cast<FmiParameterName>(Param().GetParamIdent());
    if (param == kFmiWindVectorMS)
      return static_cast<float>(NFmiInterpolation::WindVector((1. - factor), value1, value2));
    if (param == kFmiWindDirection || param == kFmiWaveDirection)
      return static_cast<float>(NFmiInterpolation::ModLinear((1. - factor), value1, value2, 360));
    return static_cast<float>(NFmiInterpolation::Linear((1. - factor), value1, value2));
  }
  // muut tapaukset eli nearest interpolointi
  if (::fabs(theHeight - heightValue) < ::fabs(theHeight - lastHeight))
    return value1;
  return value2;
}

// TODO kFmiWindDirection tapaus pitää koodata käyttämään NFmiInterpolation::WindInterpolator:ia
float NFmiFastQueryInfo::HeightValue(float theHeight)
{
  try
  {
    float value = kFloatMissing;
    if (HeightDataAvailable())
    {
      // aluksi pitää järjestellä parametrin indeksi korkeus datan kohdalle ja
      // ottaa currentti paramindex talteen ja oliko
      // vanha parametri aliparametri, koska se nämä asetukset pitää laittaa kohdalleen
      // sitten kun haetaan haluttua parametria oikeilta korkeuksilta.
      unsigned long oldParamIndex = ParamIndex();
      bool oldFSubParamUsed = fUseSubParam;
      ParamIndex(itsHeightParamIndex);
      fUseSubParam = false;

      float firstHeightValue = FindFirstHeightValue();
      if (theHeight == firstHeightValue && firstHeightValue != kFloatMissing)
      {
        // exactly at the first level
        ParamIndex(oldParamIndex);
        fUseSubParam = oldFSubParamUsed;
        return FloatValue();
      }
      // huom! isUnder on true myös jos P == 1. painearvo
      bool isUnder = theHeight <= firstHeightValue;
      //		if((fHeightParamIsRising && isUnder) || (!(fHeightParamIsRising ||
      // isUnder)))
      if (fHeightParamIsRising ^ isUnder)
      {  // jos risingHeight ja isUnder ovat joku molemmat true tai false, voidaan jatkaa, koska
         // haluttu korkeus voi vielä löytyä
        bool isUnderNow = isUnder;
        float lastHeight = firstHeightValue;
        int i = 0;
        for (ResetLevel(); NextLevel(); i++)  // HUOM! tämän haun voisi optimoida, jos tarpeeksi
                                              // leveleita (>20 ?) ja käyttäisi binary searchia
        {
          float heightValue = fHeightValueAvailable ? FloatValue() : itsHeightLevelDataHeights[i];
          if (heightValue == theHeight && heightValue != kFloatMissing)
          {
            // exactly at a level, the search below does not find the first and the last level
            ParamIndex(oldParamIndex);
            fUseSubParam = oldFSubParamUsed;
            return FloatValue();
          }
          if (heightValue != kFloatMissing)
            isUnderNow = theHeight < heightValue;
          if (isUnderNow !=
              isUnder)  // nyt mentiin kriittisen pisteen ohi, nyt voidaan tehdä laskut
          {             // tee korkeus interpolointi nyt kun tiedetään halutut levelit
            ParamIndex(oldParamIndex);  // laitetaan haluttu parametri taas 'päälle'
            fUseSubParam = oldFSubParamUsed;
            // the height of the previous level may be missing, then the result is unknown
            if (lastHeight != kFloatMissing)
              value = InterpolateBetweenHeightLevels(theHeight, heightValue, lastHeight);
            break;
          }
          lastHeight = heightValue;
        }  // end of for loop
      }
      ParamIndex(oldParamIndex);
      fUseSubParam = oldFSubParamUsed;
    }  // if(fHeightValueAvailable)
    return value;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// TODO kFmiWindDirection tapaus pitää koodata käyttämään NFmiInterpolation::WindInterpolator:ia
float NFmiFastQueryInfo::HeightValue(float theHeight, const NFmiPoint &theLatlon)
{
  try
  {
    float value = kFloatMissing;
    FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();

    // The nearest location, which may be between the last and the first column of a global grid
    NFmiPoint gpoint;
    const bool inside = Location(theLatlon, &gpoint);
    const bool inSeam = (!inside && GlobalSeamLocation(gpoint));

    if (interp == kLinearly && IsGrid())  // onko lineaarinen interpolointi ja hila dataa
    {
      if (inside || inSeam)  // katsotaanko, oliko annettu piste hilan sisällä
      {
        if (inside)
          gpoint = Grid()->LatLonToGrid(theLatlon);

        // optimointia, jos ollaan tarpeeksi lähellä hilaa, palautetaan suoraan hilan arvo
        if (fabs(gpoint.X() - round(gpoint.X())) < 0.00001 &&
            fabs(gpoint.Y() - round(gpoint.Y())) < 0.00001)
          return HeightValue(theHeight);

        float bottomLeftValue = kFloatMissing;
        float bottomRightValue = kFloatMissing;
        float topLeftValue = kFloatMissing;
        float topRightValue = kFloatMissing;
        if (inSeam)
        {
          // The left values are in the last column and the right values in the first column. As
          // inside the grid, the top values are those of the bottom row on the north edge.
          const auto bottom = static_cast<unsigned long>(gpoint.Y());
          const auto top = std::min(bottom + 1, itsGridYNumber - 1);
          LocationIndex(bottom * itsGridXNumber + itsGridXNumber - 1);
          bottomLeftValue = HeightValue(theHeight);
          LocationIndex(bottom * itsGridXNumber);
          bottomRightValue = HeightValue(theHeight);
          LocationIndex(top * itsGridXNumber + itsGridXNumber - 1);
          topLeftValue = HeightValue(theHeight);
          LocationIndex(top * itsGridXNumber);
          topRightValue = HeightValue(theHeight);
        }
        else
        {
          int bottomLeftLocIndex = GetGridDataIndex(
              itsGridXNumber, static_cast<int>(gpoint.X()), static_cast<int>(gpoint.Y()));
          LocationIndex(bottomLeftLocIndex);
          bottomLeftValue = HeightValue(theHeight);
          // The move fails on the east edge, then the move back must be skipped
          bool movedRight = MoveRight();
          bottomRightValue = HeightValue(theHeight);
          MoveUp();
          if (movedRight)
            MoveLeft();
          topLeftValue = HeightValue(theHeight);
          MoveRight();
          topRightValue = HeightValue(theHeight);
        }

        // The corner of the cell is the grid point truncated towards zero, also for a point
        // slightly outside the west or the south edge of the grid
        auto param = static_cast<FmiParameterName>(Param().GetParamIdent());
        double dx = std::max(0.0, gpoint.X() - std::trunc(gpoint.X()));
        double dy = std::max(0.0, gpoint.Y() - std::trunc(gpoint.Y()));

        if (param == kFmiWindVectorMS)
          value = static_cast<float>(NFmiInterpolation::WindVector(
              dx, dy, topLeftValue, topRightValue, bottomLeftValue, bottomRightValue));
        else if (param == kFmiWindDirection || param == kFmiWaveDirection)
          value = static_cast<float>(NFmiInterpolation::ModBiLinear(
              dx, dy, topLeftValue, topRightValue, bottomLeftValue, bottomRightValue, 360));
        else
          value = static_cast<float>(NFmiInterpolation::BiLinear(
              dx, dy, topLeftValue, topRightValue, bottomLeftValue, bottomRightValue));
      }
      return value;
    }
    return HeightValue(theHeight);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// TODO kFmiWindDirection tapaus pitää koodata käyttämään NFmiInterpolation::WindInterpolator:ia
float NFmiFastQueryInfo::HeightValue(float theHeight,
                                     const NFmiPoint &theLatlon,
                                     const NFmiMetTime &theTime,
                                     unsigned long theTimeRangeInMinutes)
{
  try
  {
    bool isTimeInside = false;

    if (Time(theTime))
      return HeightValue(theHeight, theLatlon);
    if ((isTimeInside = IsInside(theTime)) && (theTimeRangeInMinutes > 0))
    {
      NFmiMetTime refTime(theTime);
      Fmi::DateTime rangeStartTime;
      Fmi::DateTime rangeEndTime;
      float value1 = kFloatMissing;

      if (theTimeRangeInMinutes != kUnsignedLongMissing)
      {
        rangeStartTime = theTime.PosixTime() - Fmi::Minutes(theTimeRangeInMinutes);
        rangeEndTime = theTime.PosixTime() + Fmi::Minutes(theTimeRangeInMinutes);
      }
      else
      {
        FirstTime();
        rangeStartTime = Time().PosixTime();
        LastTime();
        rangeEndTime = Time().PosixTime();
      }

      for (; ((value1 == kFloatMissing) &&
              FindNearestTime(refTime, kBackward, theTimeRangeInMinutes) &&
              (Time().PosixTime() >= rangeStartTime));)
      {
        value1 = HeightValue(theHeight, theLatlon);
        refTime = Time().PosixTime() - Fmi::Seconds(1);
      }

      auto time1 = Time();
      float value2 = kFloatMissing;

      for (refTime = theTime; ((value2 == kFloatMissing) &&
                               FindNearestTime(refTime, kForward, theTimeRangeInMinutes) &&
                               (Time().PosixTime() <= rangeEndTime));)
      {
        // Using minute step forwards because Fmi::Seconds get zeroed when constructing NFmiMetTime

        value2 = HeightValue(theHeight, theLatlon);
        refTime = Time().PosixTime() + Fmi::Minutes(1);
      }

      return Interpolate(Param(), theTime, time1, Time(), value1, value2);
    }
    else if (isTimeInside)
    {
      if (FindNearestTime(theTime, kBackward))  // pitäisi löytyä, eikä ole reunalla, koska edellä
                                                // on kokeiltu, löytyykö theTime jo suoraan
      {
        NFmiMetTime time1(Time());
        float value1 = HeightValue(theHeight, theLatlon);
        NextTime();  // tämänkin pitää löytyä
        NFmiMetTime time2(Time());
        float value2 = HeightValue(theHeight, theLatlon);
        float value = Interpolate(Param(), theTime, time1, time2, value1, value2);
        return value;
      }
    }
    return kFloatMissing;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

float NFmiFastQueryInfo::HeightValue(float theHeight,
                                     const NFmiPoint &theLatlon,
                                     const NFmiMetTime &theTime)
{
  try
  {
    return HeightValue(theHeight, theLatlon, theTime, 0);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// TODO kFmiWindDirection tapaus pitää koodata käyttämään NFmiInterpolation::WindInterpolator:ia
float NFmiFastQueryInfo::HeightValue(float theHeight, const NFmiMetTime &theTime)
{
  try
  {
    if (Time(theTime))
      return HeightValue(theHeight);
    if (IsInside(theTime))
    {
      if (FindNearestTime(theTime, kBackward))  // pitäisi löytyä, eikä ole reunalla, koska edellä
                                                // on kokeiltu, löytyykö theTime jo suoraan
      {
        NFmiMetTime time1(Time());
        float value1 = HeightValue(theHeight);
        NextTime();  // tämänkin pitää löytyä
        NFmiMetTime time2(Time());
        float value2 = HeightValue(theHeight);
        float value = Interpolate(Param(), theTime, time1, time2, value1, value2);
        return value;
      }
    }
    return kFloatMissing;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

bool NFmiFastQueryInfo::FindNearestTime(const NFmiMetTime &theTime,
                                        FmiDirection theDirection,
                                        unsigned long theTimeRangeInMinutes)
{
  try
  {
    if (NFmiQueryInfo::FindNearestTime(theTime, theDirection, theTimeRangeInMinutes))
    {
      itsTimeIndex = NFmiQueryInfo::TimeIndex();
      return true;
    }

    itsTimeIndex = static_cast<unsigned long>(-1);  // resetoidaan, kun yritetään mennä rajan yli
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

namespace
{
bool IsInsideRange(std::vector<float> &theLevelValues, float theValue)
{
  try
  {
    if (theValue != kFloatMissing)
    {
      if (!theLevelValues.empty())
      {
        float value1 = theLevelValues[0];
        float value2 = theLevelValues[theLevelValues.size() - 1];
        if (value1 != kFloatMissing && value2 != kFloatMissing)
        {
          if ((value1 <= theValue && theValue <= value2) ||
              (value2 <= theValue && theValue <= value1))
            return true;
        }
      }
    }
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// laskee halutun paramerin arvon haluttuun korkeuteen (korkeus matriisin avulla määritetty)
// halutussa sarakkeessa eli poikkileikkaus pisteessä.
float GetValueAtHeight(NFmiDataMatrix<float> &theParValues,
                              NFmiDataMatrix<float> &theHValues,
                              float theHeight,
                              int theColumn,
                              FmiInterpolationMethod theInterpolationMethod,
                              const NFmiFastQueryInfo &theInfo)
{
  try
  {
    double value = kFloatMissing;
    if (theColumn > static_cast<int>(theHValues.size() - 1))
      return kFloatMissing;
    std::vector<float> &tmpVec = theHValues[theColumn];
    // Teen theHeight:ille range-checkin ensin ja jos ollaan ala ja ylä arvojen ulkopuolella,
    // palautetaan missing arvo.
    if (!::IsInsideRange(tmpVec, theHeight))
      return kFloatMissing;

    // haetaan 1. theHeight:ia suuremman arvon sijainti
    auto pos = std::lower_bound(tmpVec.begin(), tmpVec.end(), theHeight);
    if (pos == tmpVec.end())  // ei voida interpoloida korkeuden mukaan niss tapauksissa
      return kFloatMissing;
    if (pos == tmpVec.begin())  // voidaan palauttaa suoraan 1. kohdan arvo
      return theParValues[theColumn][0];

    int index = static_cast<int>(pos - tmpVec.begin());
    // lasketaan alemman korkeuden kerroin suhteessa haluttuun korkeuteen
    double h1 = tmpVec[index - 1];  // alempi korkeus
    double h2 = tmpVec[index];      // ylempi korkeus
    if (h1 == kFloatMissing || h2 == kFloatMissing)
      return kFloatMissing;
    double ratio = 1. - (theHeight - h1) / (h2 - h1);
    double p1 = theParValues[theColumn][index - 1];  // alempi parametri
    double p2 = theParValues[theColumn][index];      // ylempi parametri
    if (p1 == kFloatMissing || p2 == kFloatMissing)
      return kFloatMissing;
    if (theInterpolationMethod == kLinearly)
    {
      auto param = static_cast<FmiParameterName>(theInfo.Param().GetParamIdent());
      if (param == kFmiWindDirection || param == kFmiWaveDirection)
        value = static_cast<float>(NFmiInterpolation::ModLinear(1 - ratio, p1, p2, 360));
      else if (param == kFmiWindVectorMS)
        value = static_cast<float>(NFmiInterpolation::WindVector(1 - ratio, p1, p2));
      else
        value = ratio * p1 + (1 - ratio) * p2;
    }
    else if (theInterpolationMethod == kNearestPoint)
    {
      if (::fabs(theHeight - h1) < ::fabs(theHeight - h2))
        return static_cast<float>(p1);
      return static_cast<float>(p2);
    }
    return static_cast<float>(value);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// laskee halutun paramerin arvon haluttuun paine kerrokseen (korkeus matriisin avulla mritetty)
// halutussa sarakkeessa eli poikkileikkaus pisteess.
float GetValueAtPressure(NFmiDataMatrix<float> &theParValues,
                                NFmiDataMatrix<float> &thePValues,
                                float theP,
                                int theColumn,
                                FmiInterpolationMethod theInterpolationMethod,
                                FmiParameterName theParamId)
{
  try
  {
    float value = kFloatMissing;
    if (theColumn > static_cast<int>(thePValues.size() - 1))
      return kFloatMissing;
    std::vector<float> &tmpVec = thePValues[theColumn];
    // haetaan 1. theP:a pienemmn arvon sijainti, HUOM! lower_bound-funktioon pit antaa knteiset
    // iteraattorit, koska paine vektori on laskevassa jrjestyksess.
    // HUOM2! lower_bound-funktion palauttaa 1. theP:tä suuremman arvon sijainnin, toisin kuin
    // edellä sanotaan, en tiedä mitä tässä funktiossa loppujen lopuksi pitäisi tehdä, se pitäisi
    // joskus tarkistaa... (teen kuitenkin theP:lle range-checkin ensin ja jos ollaan ala ja ylä
    // arvojen ulkopuolella, palautetaan missing arvo.)
    if (!::IsInsideRange(tmpVec, theP))
      return kFloatMissing;

    auto pos = std::lower_bound(tmpVec.rbegin(), tmpVec.rend(), theP);
    if (pos == tmpVec.rend())  // ei voida interpoloida korkeuden mukaan niss tapauksissa
      return kFloatMissing;
    if (pos == tmpVec.rbegin())  // voidaan palauttaa suoraan viimeisen kohdan arvo
      return theParValues[theColumn][theParValues.NY() - 1];

    size_t index = tmpVec.size() - (pos - tmpVec.rbegin());
    // lasketaan alemman painepinnan kerroin suhteessa haluttuun painepintaan
    float p1 = tmpVec[index - 1];  // lhempn pintaa oleva paine
    float p2 = tmpVec[index];      // kauempana pinnasta oleva paine
    if (p1 == kFloatMissing || p2 == kFloatMissing)
      return kFloatMissing;
    float value1 = theParValues[theColumn][index - 1];  // lhempn pintaa oleva parametri
    float value2 = theParValues[theColumn][index];      // kauempana pinnasta oleva parametri
    if (value1 == kFloatMissing ||
        value2 == kFloatMissing)  // or-tarkistus sen takia ett ei extrapoloida vahingossa
      return kFloatMissing;
    if (theParamId == kFmiWindDirection)
      return CalcLogModLinearInterpolatedValue(p1, p2, theP, value1, value2, 360);
    if (theParamId == kFmiWindVectorMS)
      return CalcLogInterpolatedWindWectorValue(p1, p2, theP, value1, value2);
    if (theInterpolationMethod == kLinearly)
      return static_cast<float>(CalcLogInterpolatedValue(p1, p2, theP, value1, value2));
    else if (theInterpolationMethod == kNearestPoint)
    {
      if (::fabs(theP - p1) < ::fabs(theP - p2))
        return value1;
      else
        return value2;
    }
    return value;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Fill level j of the cross section matrix from the current level of the info
void FillCrossSectionLevel(NFmiFastQueryInfo &theInfo,
                           const std::vector<NFmiPoint> &thePoints,
                           const NFmiMetTime &theTime,
                           bool fTimeFound,
                           unsigned int j,
                           NFmiDataMatrix<float> &values)
{
  float tmpValue = 0.F;
  for (unsigned int i = 0; i < values.NX(); i++)
  {
    if (fTimeFound)
      tmpValue = theInfo.InterpolatedValue(thePoints[i]);
    else
      tmpValue = theInfo.InterpolatedValue(thePoints[i], theTime, 360);
    values[i][j] = tmpValue;
  }
}
}  // namespace

// Täyttää annetun matriisin halutun ajan ja parametrin poikkileikkaus datalla.
// Matriisi on poikkileikkaus pisteiden kokoinen ja data täytetään joka leveliltä.
NFmiDataMatrix<float> NFmiFastQueryInfo::CalcCrossSectionLeveldata(
    NFmiFastQueryInfo &theInfo, const std::vector<NFmiPoint> &thePoints, const NFmiMetTime &theTime)
{
  try
  {
    // matriisin pitää olla siis pisteiden ja leveleiden kokoinen
    NFmiDataMatrix<float> values(thePoints.size(), theInfo.SizeLevels(), kFloatMissing);
    if (theInfo.IsInside(theTime))
    {
      bool fTimeFound = theInfo.Time(theTime);
      theInfo.FirstLevel();  // pitää varmistaa, että voidaan kysyä level tietoa
      if ((theInfo.HeightDataAvailable() && theInfo.HeightParamIsRising()) ||
          ((theInfo.PressureDataAvailable()) && !theInfo.PressureParamIsRising()))
      {  // esim. painepinta data täytetään näin, kun levelit ovat alhaalta ylöspäin
        theInfo.ResetLevel();
        for (unsigned int j = 0; j < values.NY(); j++)
        {
          theInfo.NextLevel();
          FillCrossSectionLevel(theInfo, thePoints, theTime, fTimeFound, j, values);
        }
      }
      else  // yleensä esim. hybridi datassa on levelit ylhäältä als, joten data pitää täyttää
            // toisin päin
      {
        theInfo.LastLevel();  // huom! ei ole ResetLastLevel-metodia, vään tämä on FirstLevel:in
        // vastin pari
        for (unsigned int j = 0; j < values.NY(); j++)
        {
          FillCrossSectionLevel(theInfo, thePoints, theTime, fTimeFound, j, values);
          theInfo.PreviousLevel();  // previous vasta loopin tällä puolella!!!
        }
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

namespace
{
// 05-Oct-2011 PKi
// Tytt annetun matriisin halutun ajan ja parametrin poikkileikkaus datalla.
// Matriisi on poikkileikkaus pisteiden kokoinen ja data tytetn annetuilta mallipinnoilta.
NFmiDataMatrix<float> CalcCrossSectionLeveldataHybrid(
    NFmiFastQueryInfo &theInfo,
    const std::vector<NFmiLevel> &theLevels,
    const std::vector<NFmiPoint> &thePoints,
    const NFmiMetTime &theTime)
{
  try
  {
    // matriisin pit olla siis pisteiden ja leveleiden kokoinen
    NFmiDataMatrix<float> values(thePoints.size(), theLevels.size(), kFloatMissing);
    if (theInfo.IsInside(theTime))
    {
      float tmpValue = 0.F;
      bool fTimeFound = theInfo.Time(theTime);
      for (unsigned int j = 0; (j < theLevels.size()); j++)
        // Asetetaan taso kutsumalla groundille FirstLevel() ja muille Level().
        //
        // HUOM: Tassa ei tarkisteta tuodun/tuotujen taso(je)n tyyppia vaan jos
        // datassa on vain 1 taso (= ground) niin sen data palautetaan automaattisesti.
        // Kutsuja siis huolehtii että kutsuu tata jarkevalla taso/data yhdistelmalla!
        if (((theInfo.SizeLevels() == 1) && theInfo.FirstLevel()) || theInfo.Level(theLevels[j]))
          for (unsigned int i = 0; i < values.NX(); i++)
          {
            if (fTimeFound)
              tmpValue = theInfo.InterpolatedValue(thePoints[i]);
            else
              tmpValue = theInfo.InterpolatedValue(thePoints[i], theTime, 360);
            values[i][j] = tmpValue;
          }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Laskee paine datan painepinta level tietojen avulla. xSize kertoo matriisin x koon ja levelSize y
// koon.
// Jokaiseen columniin siis sijoitetaan vain samat paine arvot uudestaan ja uudestaan.
NFmiDataMatrix<float> CalcCrossSectionLevelValuesFromLevelCache(
    NFmiFastQueryInfo &theInfo, int xSize, const std::vector<float> &theLevelValueCache)
{
  try
  {
    unsigned long oldLevelndex = theInfo.LevelIndex();
    NFmiDataMatrix<float> values(xSize, theInfo.SizeLevels(), kFloatMissing);
    if ((theInfo.HeightDataAvailable() && theInfo.HeightParamIsRising()) ||
        ((theInfo.PressureDataAvailable()) && !theInfo.PressureParamIsRising()))
    {
      for (unsigned int j = 0; j < values.NY(); j++)
      {
        float levelValue = theLevelValueCache[j];
        for (unsigned int i = 0; i < values.NX(); i++)
        {
          values[i][j] = levelValue;
        }
      }
    }
    else
    {
      for (unsigned int j = 0; j < values.NY(); j++)
      {
        float levelValue = theLevelValueCache[values.NY() - j - 1];
        for (unsigned int i = 0; i < values.NX(); i++)
        {
          values[i][j] = levelValue;
        }
      }
    }
    theInfo.LevelIndex(oldLevelndex);
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}
}  // namespace

// Funktio tekee poikkileikkauksen annetuista metri korkeuksista ja latlon pisteistä halutulle
// ajalle.
NFmiDataMatrix<float> NFmiFastQueryInfo::CrossSectionValues(
    const NFmiMetTime &theInterpolatedTime,
    const std::vector<float> &theHeights,
    const std::vector<NFmiPoint> &theLatlonPoints)
{
  try
  {
    NFmiDataMatrix<float> values(theLatlonPoints.size(), theHeights.size(), kFloatMissing);
    if (HeightDataAvailable())
    {
      FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
      // 1. Kerää ensin level data halutulle parametrille (paikka+aika intepolointeineen)
      // väliaikaiseen matriisiin
      NFmiDataMatrix<float> paramValues =
          CalcCrossSectionLeveldata(*this, theLatlonPoints, theInterpolatedTime);

      // 2. Kerää sitten level data korkeus parametrille (paikka+aika intepolointeineen)
      // väliaikaiseen matriisiin
      NFmiDataMatrix<float> heightValues;
      if (fHeightValueAvailable)
      {
        unsigned long oldParamIndex = ParamIndex();
        bool oldFSubParamUsed = fUseSubParam;
        ParamIndex(itsHeightParamIndex);
        fUseSubParam = false;
        heightValues = CalcCrossSectionLeveldata(*this, theLatlonPoints, theInterpolatedTime);
        ParamIndex(oldParamIndex);  // laitetaan data osoittamaan takaisin alkuperäistä parametria
        fUseSubParam = oldFSubParamUsed;
      }
      else if (fHeightLevelDataAvailable)
        heightValues = CalcCrossSectionLevelValuesFromLevelCache(
            *this, static_cast<int>(theLatlonPoints.size()), itsHeightLevelDataHeights);

      // 3. täytetään lopullinen arvo-matriisi eli lasketaan data halutuille korkeuksille
      float tmpValue = 0.F;
      float tmpHeight = 0.F;
      for (unsigned int j = 0; j < values.NY(); j++)
      {
        for (unsigned int i = 0; i < values.NX(); i++)
        {
          tmpHeight = theHeights[j];
          tmpValue = GetValueAtHeight(paramValues, heightValues, tmpHeight, i, interp, *this);
          values[i][j] = tmpValue;
        }
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

std::vector<float> NFmiFastQueryInfo::ConvertPressuresToHeights(
    const std::vector<float> &thePressures)
{
  try
  {
    std::vector<float> heights(thePressures.size(), kFloatMissing);
    for (size_t i = 0; i < thePressures.size(); i++)
    {
      double heightValue =
          ::CalcHeightAtPressure(thePressures[i]) *
          1000.;  // CalcHeightAtPressure palauttaa kilometreissa, jotka muunnetaan metreiksi
      heights[i] = static_cast<float>(heightValue);
    }

    return heights;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

NFmiDataMatrix<float> NFmiFastQueryInfo::CrossSectionValuesLogP(
    const NFmiMetTime &theInterpolatedTime,
    const std::vector<float> &thePressures,
    const std::vector<NFmiPoint> &theLatlonPoints)
{
  try
  {
    if (!PressureDataAvailable() && HeightDataAvailable())  // jos datasta ei löydy
                                                            // paine-dataa, katsotaan
                                                            // löytyykö siitä korkeus dataa
    {
      // Lasketaan paine vektorin avulla korkeus vektori ja lasketaan poikkileikkausarvot
      // korkeus-funktion avulla.
      std::vector<float> heightVector = ConvertPressuresToHeights(thePressures);
      return CrossSectionValues(theInterpolatedTime, heightVector, theLatlonPoints);
    }

    NFmiDataMatrix<float> values(theLatlonPoints.size(), thePressures.size(), kFloatMissing);

    if (!PressureDataAvailable())
      return values;

    FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
    auto paramId = static_cast<FmiParameterName>(Param().GetParam()->GetIdent());
    // 1. Kerää ensin level data halutulle parametrille (paikka+aika intepolointeineen)
    // väliaikaiseen matriisiin
    NFmiDataMatrix<float> paramValues =
        CalcCrossSectionLeveldata(*this, theLatlonPoints, theInterpolatedTime);

    // 2. Kerää sitten level data paine parametrille (paikka+aika intepolointeineen) väliaikaiseen
    // matriisiin
    NFmiDataMatrix<float> pressureValues;
    if (fPressureValueAvailable)
    {
      unsigned long oldParamIndex = ParamIndex();
      bool oldFSubParamUsed = fUseSubParam;
      ParamIndex(itsPressureParamIndex);
      fUseSubParam = false;
      pressureValues = CalcCrossSectionLeveldata(*this, theLatlonPoints, theInterpolatedTime);
      ParamIndex(oldParamIndex);  // laitetaan data osoittamaan takaisin alkuperäistä parametria
      fUseSubParam = oldFSubParamUsed;
    }
    else if (fPressureLevelDataAvailable)
      pressureValues = CalcCrossSectionLevelValuesFromLevelCache(
          *this, static_cast<int>(theLatlonPoints.size()), itsPressureLevelDataPressures);

    // 3. täytetään lopullinen arvo-matriisi eli lasketaan data halutuille korkeuksille
    float tmpValue = 0.F;
    float tmpPressure = 0.F;
    for (unsigned int j = 0; j < values.NY(); j++)
    {
      for (unsigned int i = 0; i < values.NX(); i++)
      {
        tmpPressure = thePressures[j];
        tmpValue = GetValueAtPressure(paramValues, pressureValues, tmpPressure, i, interp, paramId);
        values[i][j] = tmpValue;
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// 05-Oct-2011 PKi
// Funktio tekee pintapoikkileikkauksen annetuista mallipinnoista ja latlon pisteist halutulle
// ajalle.
NFmiDataMatrix<float> NFmiFastQueryInfo::CrossSectionValuesHybrid(
    const NFmiMetTime &theInterpolatedTime,
    const std::vector<NFmiLevel> &theLevels,
    const std::vector<NFmiPoint> &theLatlonPoints)
{
  try
  {
    // Ker data halutulle parametrille (paikka+aika intepolointeineen)
    return CalcCrossSectionLeveldataHybrid(*this, theLevels, theLatlonPoints, theInterpolatedTime);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Täyttää annetun matriisin halutun pisteen ja parametrin aika-poikkileikkaus datalla.
// Matriisi on poikkileikkaus timebagin kokoinen ja data täytetään joka leveliltä.
NFmiDataMatrix<float> NFmiFastQueryInfo::CalcTimeCrossSectionLeveldata(NFmiFastQueryInfo &theInfo,
                                                                       const NFmiPoint &thePoint,
                                                                       NFmiTimeBag &theTimes)
{
  try
  {
    // matriisin pitää olla siis pisteiden ja leveleiden kokoinen
    NFmiDataMatrix<float> values(theTimes.GetSize(), theInfo.SizeLevels(), kFloatMissing);
    float tmpValue = 0.F;
    if ((theInfo.HeightDataAvailable() && theInfo.HeightParamIsRising()) ||
        ((theInfo.PressureDataAvailable()) && !theInfo.PressureParamIsRising()))
    {  // esim. painepinta data täytetään näin, kun levelit ovat alhaalta ylöspäin
      theInfo.ResetLevel();
      for (unsigned int j = 0; j < values.NY(); j++)
      {
        theInfo.NextLevel();
        theTimes.Reset();
        for (unsigned int i = 0; i < values.NX(); i++)
        {
          theTimes.Next();
          tmpValue = theInfo.InterpolatedValue(thePoint, theTimes.CurrentTime(), 360);
          values[i][j] = tmpValue;
        }
      }
    }
    else  // esim. hybridi datassa on levelit usein ylhäältä alas, joten data pitää täyttää toisin
          // päin
    {
      theInfo.LastLevel();  // huom! ei ole ResetLastLevel-metodia, vään tämä on FirstLevel:in
                            // vastin pari
      for (unsigned int j = 0; j < values.NY(); j++)
      {
        theTimes.Reset();
        for (unsigned int i = 0; i < values.NX(); i++)
        {
          theTimes.Next();
          tmpValue = theInfo.InterpolatedValue(thePoint, theTimes.CurrentTime(), 360);
          values[i][j] = tmpValue;
        }
        theInfo.PreviousLevel();  // previous vasta loopin tällä puolella!!!
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

namespace
{
// 05-Oct-2011 PKi
// Tytt annetun matriisin halutun pisteen ja parametrin aika-poikkileikkaus datalla.
// Matriisi on poikkileikkaus timebagin kokoinen ja data tytetn annetuilta leveleilt.
NFmiDataMatrix<float> CalcTimeCrossSectionLeveldataHybrid(
    NFmiFastQueryInfo &theInfo,
    const std::vector<NFmiLevel> &theLevels,
    const NFmiPoint &thePoint,
    NFmiTimeBag &theTimes)
{
  try
  {
    // matriisin pit olla siis pisteiden ja leveleiden kokoinen
    NFmiDataMatrix<float> values(theTimes.GetSize(), theLevels.size(), kFloatMissing);
    float tmpValue = 0.F;
    for (unsigned int j = 0; (j < theLevels.size()); j++)
    {
      // Asetetaan taso kutsumalla groundille FirstLevel() ja muille Level().
      //
      // HUOM: Tassa ei tarkisteta tuodun/tuotujen taso(je)n tyyppia vaan jos
      // datassa on vain 1 taso (= ground) niin sen data palautetaan automaattisesti.
      // Kutsuja siis huolehtii että kutsuu tata jarkevalla taso/data yhdistelmalla!
      if (((theInfo.SizeLevels() == 1) && theInfo.FirstLevel()) || theInfo.Level(theLevels[j]))
      {
        theTimes.Reset();
        for (unsigned int i = 0; i < values.NX(); i++)
        {
          theTimes.Next();
          tmpValue = theInfo.InterpolatedValue(thePoint, theTimes.CurrentTime(), 360);
          values[i][j] = tmpValue;
        }
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}
}  // namespace

NFmiDataMatrix<float> NFmiFastQueryInfo::TimeCrossSectionValues(std::vector<float> &theHeights,
                                                                const NFmiPoint &thePoint,
                                                                NFmiTimeBag &theWantedTimes)
{
  try
  {
    // kerää dataa matriisiin siten, että alhaalla (pinnalla) olevat datat ovat
    // matriisin y-akselin alapäässä.
    // x-akseli täytetään timebagistä tulevilla ajoilla

    NFmiDataMatrix<float> values(
        theWantedTimes.GetSize(), theHeights.size(), kFloatMissing);  // xnumberissa pitäisi olla
    // poikkileikkaus pisteiden
    // määrä ja ynumberissa
    // haluttujen korkeuksien määrä
    if (HeightDataAvailable())
    {
      FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
      // 1. Kerää ensin level data halutulle parametrille (paikka+aika intepolointeineen)
      // väliaikaiseen matriisiin
      NFmiDataMatrix<float> paramValues =
          CalcTimeCrossSectionLeveldata(*this, thePoint, theWantedTimes);

      // 2. Kerää sitten level data korkeus parametrille (paikka+aika intepolointeineen)
      // väliaikaiseen matriisiin
      NFmiDataMatrix<float> heightValues;
      if (fHeightValueAvailable)
      {
        unsigned long oldParamIndex = ParamIndex();
        bool oldFSubParamUsed = fUseSubParam;
        ParamIndex(itsHeightParamIndex);
        fUseSubParam = false;
        heightValues = CalcTimeCrossSectionLeveldata(*this, thePoint, theWantedTimes);
        ParamIndex(oldParamIndex);  // laitetaan data osoittamaan takaisin alkuperäistä parametria
        fUseSubParam = oldFSubParamUsed;
      }
      else if (fHeightLevelDataAvailable)
        heightValues = CalcCrossSectionLevelValuesFromLevelCache(
            *this, theWantedTimes.GetSize(), itsHeightLevelDataHeights);

      // 3. täytetään lopullinen arvo-matriisi eli lasketaan data halutuille korkeuksille
      float tmpValue = 0.F;
      float tmpHeight = 0.F;
      for (unsigned int j = 0; j < values.NY(); j++)
      {
        for (unsigned int i = 0; i < values.NX(); i++)
        {
          tmpHeight = theHeights[j];
          tmpValue = GetValueAtHeight(paramValues, heightValues, tmpHeight, i, interp, *this);
          values[i][j] = tmpValue;
        }
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

NFmiDataMatrix<float> NFmiFastQueryInfo::TimeCrossSectionValuesLogP(
    std::vector<float> &thePressures,
    const NFmiPoint &thePoint,
    NFmiTimeBag &theWantedTimes,
    unsigned int theStartTimeIndex)
{
  try
  {
    // kerää dataa matriisiin siten, että alhaalla (pinnalla) olevat datat ovat
    // matriisin y-akselin alapäässä.
    // x-akseli täytetään timebagistä tulevilla ajoilla

    if (!PressureDataAvailable() && HeightDataAvailable())  // jos datasta ei löydy
                                                            // paine-dataa, katsotaan
                                                            // löytyykö siitä korkeus dataa
    {
      // Lasketaan paine vektorin avulla korkeus vektori ja lasketaan poikkileikkausarvot
      // korkeus-funktion avulla.
      std::vector<float> heightVector = ConvertPressuresToHeights(thePressures);
      return TimeCrossSectionValues(heightVector, thePoint, theWantedTimes);
    }

    NFmiDataMatrix<float> values(
        theWantedTimes.GetSize(),
        thePressures.size(),
        kFloatMissing);  // xnumberissa pitäisi olla poikkileikkaus pisteiden
    // määrä ja ynumberissa haluttujen korkeuksien määrä

    if (!PressureDataAvailable())
      return values;

    FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
    auto paramId = static_cast<FmiParameterName>(Param().GetParam()->GetIdent());
    // 1. Kerää ensin level data halutulle parametrille (paikka+aika intepolointeineen)
    // väliaikaiseen matriisiin
    NFmiDataMatrix<float> paramValues =
        CalcTimeCrossSectionLeveldata(*this, thePoint, theWantedTimes);

    // 2. Kerää sitten level data korkeus parametrille (paikka+aika intepolointeineen) väliaikaiseen
    // matriisiin
    NFmiDataMatrix<float> pressureValues;
    if (fPressureValueAvailable)
    {
      unsigned long oldParamIndex = ParamIndex();
      bool oldFSubParamUsed = fUseSubParam;
      ParamIndex(itsPressureParamIndex);
      fUseSubParam = false;
      pressureValues = CalcTimeCrossSectionLeveldata(*this, thePoint, theWantedTimes);
      ParamIndex(oldParamIndex);  // laitetaan data osoittamaan takaisin alkuperäistä parametria
      fUseSubParam = oldFSubParamUsed;
    }
    else if (fPressureLevelDataAvailable)
      pressureValues = CalcCrossSectionLevelValuesFromLevelCache(
          *this, theWantedTimes.GetSize(), itsPressureLevelDataPressures);

    // 3. täytetään lopullinen arvo-matriisi eli lasketaan data halutuille korkeuksille
    float tmpValue = 0.F;
    float tmpPressure = 0.F;
    for (unsigned int j = 0; j < values.NY(); j++)
    {
      for (unsigned int i = theStartTimeIndex; i < values.NX(); i++)
      {
        tmpPressure = thePressures[j];
        tmpValue = GetValueAtPressure(paramValues, pressureValues, tmpPressure, i, interp, paramId);
        values[i][j] = tmpValue;
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

NFmiDataMatrix<float> NFmiFastQueryInfo::TimeCrossSectionValuesHybrid(
    const std::vector<NFmiLevel> &theLevels, const NFmiPoint &thePoint, NFmiTimeBag &theWantedTimes)
{
  try
  {
    // ker mallipintadataa (mys ground) matriisiin timebagist tulevilla ajoilla
    // Ker data halutulle parametrille (paikka+aika intepolointeineen)
    return CalcTimeCrossSectionLeveldataHybrid(*this, theLevels, thePoint, theWantedTimes);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Täyttää annetun matriisin reitti poikkileikkaus datalla.
// data täytetään joka leveliltä.
NFmiDataMatrix<float> NFmiFastQueryInfo::CalcRouteCrossSectionLeveldata(
    NFmiFastQueryInfo &theInfo,
    const std::vector<NFmiPoint> &theLatlonPoints,
    const std::vector<NFmiMetTime> &thePointTimes)
{
  try
  {
    // matriisin pitää olla siis pisteiden ja leveleiden kokoinen
    NFmiDataMatrix<float> values(theLatlonPoints.size(), theInfo.SizeLevels(), kFloatMissing);
    float tmpValue = 0.F;
    if ((theInfo.HeightDataAvailable() && theInfo.HeightParamIsRising()) ||
        ((theInfo.PressureDataAvailable()) && !theInfo.PressureParamIsRising()))
    {  // esim. painepinta data täytetään näin, kun levelit ovat alhaalta ylöspäin
      theInfo.ResetLevel();
      for (unsigned int j = 0; j < values.NY(); j++)
      {
        theInfo.NextLevel();
        for (unsigned int i = 0; i < values.NX(); i++)
        {
          tmpValue = theInfo.InterpolatedValue(theLatlonPoints[i], thePointTimes[i], 360);
          values[i][j] = tmpValue;
        }
      }
    }
    else  // esim. hybridi datassa on levelit usein ylhäältä alas, joten data pitää täyttää toisin
          // päin
    {
      theInfo
          .LastLevel();  // huom! ei ole ResetLastLevel-metodia, vään tämä on FirstLevel:in vastin
      // pari
      for (unsigned int j = 0; j < values.NY(); j++)
      {
        for (unsigned int i = 0; i < values.NX(); i++)
        {
          tmpValue = theInfo.InterpolatedValue(theLatlonPoints[i], thePointTimes[i], 360);
          values[i][j] = tmpValue;
        }
        theInfo.PreviousLevel();  // previous vasta loopin tällä puolella!!!
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

namespace
{
// 05-Oct-2011 PKi
// Tytt annetun matriisin reitti poikkileikkaus datalla.
// data tytetn annetuilta leveleilt.
NFmiDataMatrix<float> CalcRouteCrossSectionLeveldataHybrid(
    NFmiFastQueryInfo &theInfo,
    const std::vector<NFmiLevel> &theLevels,
    const std::vector<NFmiPoint> &theLatlonPoints,
    const std::vector<NFmiMetTime> &thePointTimes)
{
  try
  {
    // matriisin pit olla siis pisteiden ja leveleiden kokoinen
    NFmiDataMatrix<float> values(theLatlonPoints.size(), theLevels.size(), kFloatMissing);
    float tmpValue = 0.F;
    for (unsigned int j = 0; (j < theLevels.size()); j++)
    {
      // Asetetaan taso kutsumalla groundille FirstLevel() ja muille Level().
      //
      // HUOM: Tassa ei tarkisteta tuodun/tuotujen taso(je)n tyyppia vaan jos
      // datassa on vain 1 taso (= ground) niin sen data palautetaan automaattisesti.
      // Kutsuja siis huolehtii että kutsuu tata jarkevalla taso/data yhdistelmalla!
      if (((theInfo.SizeLevels() == 1) && theInfo.FirstLevel()) || theInfo.Level(theLevels[j]))
      {
        for (unsigned int i = 0; i < values.NX(); i++)
        {
          tmpValue = theInfo.InterpolatedValue(theLatlonPoints[i], thePointTimes[i], 360);
          values[i][j] = tmpValue;
        }
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// 09-Mar-2015 PKi
// Palauttaa suurimman arvon. Kunkin arvon tulee olla 1 tai sama N, muuten palautetaan 0.
//
size_t MaxValueOf_1_Or_N(size_t n1, size_t n2, size_t n3)
{
  try
  {
    size_t n = std::max(std::max(n1, n2), n3);

    if (((n1 == 1) || (n1 == n)) && ((n2 == 1) || (n2 == n)) && ((n3 == 1) || (n3 == n)))
      return n;

    return 0;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// 09-Mar-2015 PKi
// Lentoreittihaku. Tayttaa matriisin ([N,1]) annetuille pisteille/mallipinnoille/ajoille.
//
// Levelina voi olla myos ground level
//
NFmiDataMatrix<float> CalcFlightRouteDataHybrid(
    NFmiFastQueryInfo &theInfo,
    const std::vector<NFmiLevel> &theLevels,
    const std::vector<NFmiPoint> &theLatlonPoints,
    const std::vector<NFmiMetTime> &thePointTimes)
{
  try
  {
    // Pisteita/leveleita/aikoja pitaa olla 1 tai sama N kpl, muuten palautetaan tyhja tulos
    //
    size_t N = MaxValueOf_1_Or_N(theLevels.size(), theLatlonPoints.size(), thePointTimes.size());

    if (N == 0)
      return NFmiDataMatrix<float>();

    NFmiDataMatrix<float> values(N, 1, kFloatMissing);

    // Piste/level/aika -vektoreiden indeksi-inkrementit; 1 (jos N alkiota) tai 0 jos (1 alkio)
    //
    size_t incL = (theLevels.size() > 1) ? 1 : 0;
    size_t incP = (theLatlonPoints.size() > 1) ? 1 : 0;
    size_t incT = (thePointTimes.size() > 1) ? 1 : 0;

    // Haetaan tulosarvo yksi piste/level/aika -indeksi kerrallaan
    //
    for (size_t n = 0, iL = 0, iP = 0, iT = 0; (n < N); n++, iL += incL, iP += incP, iT += incT)
    {
      // Asetetaan taso kutsumalla groundille FirstLevel() ja muille Level().
      //
      // HUOM: Tassa ei tarkisteta tuodun/tuotujen taso(je)n tyyppia vaan jos
      // datassa on vain 1 taso (= ground) niin sen data palautetaan automaattisesti.
      // Kutsuja siis huolehtii ettï¿½ kutsuu tata jarkevalla taso/data yhdistelmalla!
      if (((theInfo.SizeLevels() == 1) && theInfo.FirstLevel()) || theInfo.Level(theLevels[iL]))
        values[n][0] = theInfo.InterpolatedValue(theLatlonPoints[iP], thePointTimes[iT], 360);
    }

    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}
}  // namespace

// kerää dataa matriisiin siten, että alhaalla (pinnalla) olevat datat ovat
// matriisin y-akselin alapäässä.
// Reittipoikkileikkaus eli on alku ja loppu paikat ja ajat. Jokaista paikkaa vastaa oma aika.
// aikoja ja paikkoja pitää olla yhtä paljon.
NFmiDataMatrix<float> NFmiFastQueryInfo::RouteCrossSectionValues(
    const std::vector<float> &theHeights,
    const std::vector<NFmiPoint> &theLatlonPoints,
    const std::vector<NFmiMetTime> &thePointTimes)
{
  try
  {
    NFmiDataMatrix<float> values(
        theLatlonPoints.size(), theHeights.size(), kFloatMissing);  // xnumberissa pitäisi olla
    // poikkileikkaus pisteiden määrä
    // ja ynumberissa haluttujen
    // korkeuksien määrä

    if (HeightDataAvailable())
    {
      FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
      // 1. Kerää ensin level data halutulle parametrille (paikka+aika intepolointeineen)
      // väliaikaiseen matriisiin
      NFmiDataMatrix<float> paramValues =
          CalcRouteCrossSectionLeveldata(*this, theLatlonPoints, thePointTimes);

      // 2. Kerää sitten level data korkeus parametrille (paikka+aika intepolointeineen)
      // väliaikaiseen matriisiin
      NFmiDataMatrix<float> heightValues;
      if (fHeightValueAvailable)
      {
        unsigned long oldParamIndex = ParamIndex();
        bool oldFSubParamUsed = fUseSubParam;
        ParamIndex(itsHeightParamIndex);
        fUseSubParam = false;
        heightValues = CalcRouteCrossSectionLeveldata(*this, theLatlonPoints, thePointTimes);
        ParamIndex(oldParamIndex);  // laitetaan data osoittamaan takaisin alkuperäistä parametria
        fUseSubParam = oldFSubParamUsed;
      }
      else if (fHeightLevelDataAvailable)
        heightValues = CalcCrossSectionLevelValuesFromLevelCache(
            *this, static_cast<int>(theLatlonPoints.size()), itsHeightLevelDataHeights);

      // 3. täytetään lopullinen arvo-matriisi eli lasketaan data halutuille korkeuksille
      float tmpValue = 0.F;
      float tmpHeight = 0.F;
      for (unsigned int j = 0; j < values.NY(); j++)
      {
        for (unsigned int i = 0; i < values.NX(); i++)
        {
          tmpHeight = theHeights[j];
          tmpValue = GetValueAtHeight(paramValues, heightValues, tmpHeight, i, interp, *this);
          values[i][j] = tmpValue;
        }
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// 09-Mar-2015 PKi
// Lentoreittihaku. Tayttaa matriisin ([N,1]) annetuille pisteille/korkeuksille/ajoille.
//
NFmiDataMatrix<float> NFmiFastQueryInfo::FlightRouteValues(
    const std::vector<float> &theHeights,
    const std::vector<NFmiPoint> &theLatlonPoints,
    const std::vector<NFmiMetTime> &thePointTimes)
{
  try
  {
    if (!HeightDataAvailable())
      return NFmiDataMatrix<float>();

    // Pisteita/korkeuksia/aikoja pitaa olla 1 tai sama N kpl, muuten palautetaan tyhja tulos.
    //
    size_t N = MaxValueOf_1_Or_N(theHeights.size(), theLatlonPoints.size(), thePointTimes.size());

    if (N == 0)
      return NFmiDataMatrix<float>();

    NFmiDataMatrix<float> values(N, 1, kFloatMissing);

    // Ao. koodi vaatii samanpituiset paikka- ja aikavektorit, taytetaan toinen niista tarvittaessa.
    //
    std::vector<NFmiPoint> latlonPoints;
    std::vector<NFmiMetTime> pointTimes;
    bool localPoints = false;
    bool localTimes = false;

    if (theLatlonPoints.size() != N)
    {
      latlonPoints.resize(N, theLatlonPoints[0]);
      localPoints = true;
    }
    if (thePointTimes.size() != N)
    {
      pointTimes.resize(N, thePointTimes[0]);
      localTimes = true;
    }

    const std::vector<NFmiPoint> &points = localPoints ? latlonPoints : theLatlonPoints;
    const std::vector<NFmiMetTime> &times = localTimes ? pointTimes : thePointTimes;

    FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
    // 1. Kerï¿½ï¿½ ensin level data halutulle parametrille (paikka+aika intepolointeineen)
    // vï¿½liaikaiseen matriisiin
    NFmiDataMatrix<float> paramValues = CalcRouteCrossSectionLeveldata(*this, points, times);

    // 2. Kerï¿½ï¿½ sitten level data korkeus parametrille (paikka+aika intepolointeineen)
    // vï¿½liaikaiseen matriisiin
    NFmiDataMatrix<float> heightValues;
    if (fHeightValueAvailable)
    {
      unsigned long oldParamIndex = ParamIndex();
      bool oldFSubParamUsed = fUseSubParam;
      ParamIndex(itsHeightParamIndex);
      fUseSubParam = false;
      heightValues = CalcRouteCrossSectionLeveldata(*this, points, times);
      ParamIndex(oldParamIndex);  // laitetaan data osoittamaan takaisin alkuperï¿½istï¿½ parametria
      fUseSubParam = oldFSubParamUsed;
    }
    else if (fHeightLevelDataAvailable)
      heightValues = CalcCrossSectionLevelValuesFromLevelCache(
          *this, static_cast<int>(N), itsHeightLevelDataHeights);

    // 3. tï¿½ytetï¿½ï¿½n lopullinen arvo-matriisi eli lasketaan data halutuille korkeuksille
    float tmpValue = 0.F;
    float tmpHeight = 0.F;
    for (unsigned int i = 0; i < values.NX(); i++)
    {
      // There may be only one height for all the points
      tmpHeight = theHeights[theHeights.size() == 1 ? 0 : i];
      tmpValue = GetValueAtHeight(paramValues, heightValues, tmpHeight, i, interp, *this);
      values[i][0] = tmpValue;
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

NFmiDataMatrix<float> NFmiFastQueryInfo::RouteCrossSectionValuesLogP(
    const std::vector<float> &thePressures,
    const std::vector<NFmiPoint> &theLatlonPoints,
    const std::vector<NFmiMetTime> &thePointTimes)
{
  try
  {
    // määrä ja ynumberissa
    // haluttujen korkeuksien määrä
    if (!PressureDataAvailable() && HeightDataAvailable())  // jos datasta ei löydy
                                                            // paine-dataa, katsotaan
                                                            // löytyykö siitä korkeus dataa
    {
      // Lasketaan paine vektorin avulla korkeus vektori ja lasketaan poikkileikkausarvot
      // korkeus-funktion avulla.
      std::vector<float> heightVector = ConvertPressuresToHeights(thePressures);
      return RouteCrossSectionValues(heightVector, theLatlonPoints, thePointTimes);
    }

    if (!PressureDataAvailable())
      return NFmiDataMatrix<float>();

    NFmiDataMatrix<float> values(
        theLatlonPoints.size(), thePressures.size(), kFloatMissing);  // xnumberissa pitäisi olla
    // poikkileikkaus pisteiden

    FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
    auto paramId = static_cast<FmiParameterName>(Param().GetParam()->GetIdent());
    // 1. Kerää ensin level data halutulle parametrille (paikka+aika intepolointeineen)
    // väliaikaiseen matriisiin
    NFmiDataMatrix<float> paramValues =
        CalcRouteCrossSectionLeveldata(*this, theLatlonPoints, thePointTimes);

    // 2. Kerää sitten level data korkeus parametrille (paikka+aika intepolointeineen) väliaikaiseen
    // matriisiin
    NFmiDataMatrix<float> pressureValues;
    if (fPressureValueAvailable)
    {
      unsigned long oldParamIndex = ParamIndex();
      bool oldFSubParamUsed = fUseSubParam;
      ParamIndex(itsPressureParamIndex);
      fUseSubParam = false;
      pressureValues = CalcRouteCrossSectionLeveldata(*this, theLatlonPoints, thePointTimes);
      ParamIndex(oldParamIndex);  // laitetaan data osoittamaan takaisin alkuperäistä parametria
      fUseSubParam = oldFSubParamUsed;
    }
    else if (fPressureLevelDataAvailable)
      pressureValues = CalcCrossSectionLevelValuesFromLevelCache(
          *this, static_cast<int>(theLatlonPoints.size()), itsPressureLevelDataPressures);

    // 3. täytetään lopullinen arvo-matriisi eli lasketaan data halutuille korkeuksille
    float tmpValue = 0.F;
    float tmpPressure = 0.F;
    for (unsigned int j = 0; j < values.NY(); j++)
    {
      for (unsigned int i = 0; i < values.NX(); i++)
      {
        tmpPressure = thePressures[j];
        tmpValue = GetValueAtPressure(paramValues, pressureValues, tmpPressure, i, interp, paramId);
        values[i][j] = tmpValue;
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// 09-Mar-2015 PKi
// Lentoreittihaku. Tayttaa matriisin ([N,1]) annetuille pisteille/paineille/ajoille.
//
NFmiDataMatrix<float> NFmiFastQueryInfo::FlightRouteValuesLogP(
    const std::vector<float> &thePressures,
    const std::vector<NFmiPoint> &theLatlonPoints,
    const std::vector<NFmiMetTime> &thePointTimes)
{
  try
  {
    if (!PressureDataAvailable() && HeightDataAvailable())  // jos datasta ei lï¿½ydy
                                                            // paine-dataa, katsotaan
                                                            // lï¿½ytyykï¿½ siitï¿½ korkeus
                                                            // dataa
    {
      // Lasketaan paine vektorin avulla korkeus vektori ja lasketaan poikkileikkausarvot
      // korkeus-funktion avulla.
      std::vector<float> heightVector = ConvertPressuresToHeights(thePressures);
      return FlightRouteValues(heightVector, theLatlonPoints, thePointTimes);
    }

    if (!PressureDataAvailable())
      return NFmiDataMatrix<float>();

    // Pisteita/leveleita/aikoja pitaa olla 1 tai sama N kpl, muuten palautetaan tyhja tulos.
    //
    size_t N = MaxValueOf_1_Or_N(thePressures.size(), theLatlonPoints.size(), thePointTimes.size());

    if (N == 0)
      return NFmiDataMatrix<float>();

    NFmiDataMatrix<float> values(N, 1, kFloatMissing);

    // Ao. koodi vaatii samanpituiset paikka- ja aikavektorit, taytetaan toinen vektori
    // tarvittaessa.
    //
    std::vector<NFmiPoint> latlonPoints;
    std::vector<NFmiMetTime> pointTimes;
    bool localPoints = false;
    bool localTimes = false;

    if (theLatlonPoints.size() != N)
    {
      latlonPoints.resize(N, theLatlonPoints[0]);
      localPoints = true;
    }
    if (thePointTimes.size() != N)
    {
      pointTimes.resize(N, thePointTimes[0]);
      localTimes = true;
    }

    const std::vector<NFmiPoint> &points = localPoints ? latlonPoints : theLatlonPoints;
    const std::vector<NFmiMetTime> &times = localTimes ? pointTimes : thePointTimes;

    FmiInterpolationMethod interp = Param().GetParam()->InterpolationMethod();
    auto paramId = static_cast<FmiParameterName>(Param().GetParam()->GetIdent());
    // 1. Kerï¿½ï¿½ ensin level data halutulle parametrille (paikka+aika intepolointeineen)
    // vï¿½liaikaiseen matriisiin
    NFmiDataMatrix<float> paramValues = CalcRouteCrossSectionLeveldata(*this, points, times);

    // 2. Kerï¿½ï¿½ sitten level data korkeus parametrille (paikka+aika intepolointeineen)
    // vï¿½liaikaiseen matriisiin
    NFmiDataMatrix<float> pressureValues;
    if (fPressureValueAvailable)
    {
      unsigned long oldParamIndex = ParamIndex();
      bool oldFSubParamUsed = fUseSubParam;
      ParamIndex(itsPressureParamIndex);
      fUseSubParam = false;
      pressureValues = CalcRouteCrossSectionLeveldata(*this, points, times);
      ParamIndex(oldParamIndex);  // laitetaan data osoittamaan takaisin alkuperï¿½istï¿½ parametria
      fUseSubParam = oldFSubParamUsed;
    }
    else if (fPressureLevelDataAvailable)
      pressureValues = CalcCrossSectionLevelValuesFromLevelCache(
          *this, static_cast<int>(N), itsPressureLevelDataPressures);

    // 3. tï¿½ytetï¿½ï¿½n lopullinen arvo-matriisi eli lasketaan data halutuille korkeuksille
    float tmpValue = 0.F;
    float tmpPressure = 0.F;
    for (unsigned int i = 0; i < values.NX(); i++)
    {
      // There may be only one pressure for all the points
      tmpPressure = thePressures[thePressures.size() == 1 ? 0 : i];
      tmpValue = GetValueAtPressure(paramValues, pressureValues, tmpPressure, i, interp, paramId);
      values[i][0] = tmpValue;
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// 05-Oct-2011 PKi
// ker dataa matriisiin
// Reittipoikkileikkaus eli on alku ja loppu paikat ja ajat. Jokaista paikkaa vastaa oma aika.
// aikoja ja paikkoja pit olla yht paljon.

NFmiDataMatrix<float> NFmiFastQueryInfo::RouteCrossSectionValuesHybrid(
    const std::vector<NFmiLevel> &theLevels,
    const std::vector<NFmiPoint> &theLatlonPoints,
    const std::vector<NFmiMetTime> &thePointTimes)
{
  try
  {
    // Ker data halutulle parametrille (paikka+aika intepolointeineen)
    return CalcRouteCrossSectionLeveldataHybrid(*this, theLevels, theLatlonPoints, thePointTimes);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// 09-Mar-2015 PKi
// Lentoreittihaku. Tayttaa matriisin ([N,1]) annetuille pisteille/mallipinnoille/ajoille.
//
// Levelina voi olla myos ground level
//
NFmiDataMatrix<float> NFmiFastQueryInfo::FlightRouteValuesHybrid(
    const std::vector<NFmiLevel> &theLevels,
    const std::vector<NFmiPoint> &theLatlonPoints,
    const std::vector<NFmiMetTime> &thePointTimes)
{
  try
  {
    // Ker data halutulle parametrille (paikka+aika intepolointeineen)
    return CalcFlightRouteDataHybrid(*this, theLevels, theLatlonPoints, thePointTimes);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Tämä hakee hilan sellaisenaan (datan originaali hila ja alue) halutulle painepinnalle.
NFmiDataMatrix<float> NFmiFastQueryInfo::PressureValues(const NFmiMetTime &theInterpolatedTime,
                                                        float wantedPressureLevel)
{
  try
  {
    if (!PressureDataAvailable())
      throw Fmi::Exception(
          BCP,
          "Error: NFmiFastQueryInfo::PressureValues - Can't calculate pressure values, data "
          "unsuitable.");
    NFmiDataMatrix<float> values(GridXNumber(), GridYNumber(), kFloatMissing);
    for (ResetLocation(); NextLocation();)
    {
      float value = PressureLevelValue(wantedPressureLevel, theInterpolatedTime);
      values[LocationIndex() % GridXNumber()][LocationIndex() / GridXNumber()] = value;
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

void NFmiFastQueryInfo::DoWindComponentFix(const NFmiGrid &usedGrid,
                                           float u,
                                           float v,
                                           FmiParameterName id,
                                           NFmiDataMatrix<float> &theValues)
{
  try
  {
    float value = kFloatMissing;

    if ((u != kFloatMissing) && (v != kFloatMissing))
    {
      double azimuth1 = Grid()->Area()->TrueNorthAzimuth(usedGrid.LatLon()).ToRad();
      double azimuth2 = usedGrid.Area()->TrueNorthAzimuth(usedGrid.LatLon()).ToRad();
      double da = azimuth2 - azimuth1;

      float uu = u * cos(da) + v * sin(da);
      float vv = v * cos(da) - u * sin(da);

      value = (id == kFmiWindUMS ? uu : vv);
    }

    theValues[usedGrid.Index() % usedGrid.XNumber()][usedGrid.Index() / usedGrid.XNumber()] = value;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

namespace
{
void valBufDeleter(float *ptr)
{
  try
  {
      delete[] ptr;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}
}  // namespace

// Tämä hakee haluttuun hilaan ja alueeseen dataa.
NFmiDataMatrix<float> NFmiFastQueryInfo::PressureValues(const NFmiGrid &theWantedGrid,
                                                        const NFmiMetTime &theInterpolatedTime,
                                                        float wantedPressureLevel)
{
  try
  {
    if (!PressureDataAvailable())
      throw Fmi::Exception(
          BCP,
          "Error: NFmiFastQueryInfo::PressureValues - Can't calculate pressure values, data "
          "unsuitable.");
    NFmiGrid usedGrid(theWantedGrid);

    NFmiDataMatrix<float> values(usedGrid.XNumber(), usedGrid.YNumber(), kFloatMissing);

    auto id = FmiParameterName(Param().GetParam()->GetIdent());

    if (id == kFmiWindUMS || id == kFmiWindVMS)
    {
      // Rotate U- and V-components by the difference of the true north azimuthal angles.
      //
      // Note: getting/setting isSubParamUsed flag is obsolete when no more setting the parameter
      // index;
      //           for now keeping it.

      bool isSubParamUsed = IsSubParamUsed();

      if (!Param(kFmiWindUMS))
        throw Fmi::Exception(BCP, "Data does not contain Wind U-component");
      if (!Param(kFmiWindVMS))
        throw Fmi::Exception(BCP, "Data does not contain Wind V-component");

      SetIsSubParamUsed(isSubParamUsed);

      // Get V values

      using valBuf = std::unique_ptr<float, void (*)(float*)>;

      valBuf vValues(new float[usedGrid.XNumber() * usedGrid.YNumber()], valBufDeleter);
      float *vPtr = vValues.get();

      for (usedGrid.Reset(); usedGrid.Next(); vPtr++)
        *vPtr = PressureLevelValue(wantedPressureLevel, usedGrid.LatLon(), theInterpolatedTime);

      // Get U values

      if (!Param(kFmiWindUMS))
        throw Fmi::Exception(BCP, "Internal error: could not switch to parameter U");
      SetIsSubParamUsed(isSubParamUsed);

      valBuf uValues(new float[usedGrid.XNumber() * usedGrid.YNumber()], valBufDeleter);
      float *uPtr = uValues.get();

      for (usedGrid.Reset(); usedGrid.Next(); uPtr++)
        *uPtr = PressureLevelValue(wantedPressureLevel, usedGrid.LatLon(), theInterpolatedTime);

      // Rotate

      uPtr = uValues.get();
      vPtr = vValues.get();

      for (usedGrid.Reset(); usedGrid.Next(); uPtr++, vPtr++)
        // codechecker_false_positive [core.CallAndMessage] both buffers are filled by an identical
        // loop over the same grid
        DoWindComponentFix(usedGrid, *uPtr, *vPtr, id, values);

      if (!Param(id))
        throw Fmi::Exception(BCP,
                             "Internal error: could not switch to parameter " + Fmi::to_string(id));
      SetIsSubParamUsed(isSubParamUsed);
    }

    else
    {
      // Normal access

      for (usedGrid.Reset(); usedGrid.Next();)
      {
        float value =
            PressureLevelValue(wantedPressureLevel, usedGrid.LatLon(), theInterpolatedTime);
        values[usedGrid.Index() % usedGrid.XNumber()][usedGrid.Index() / usedGrid.XNumber()] =
            value;
      }
    }

    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

NFmiDataMatrix<float> NFmiFastQueryInfo::PressureValues(const NFmiGrid &theWantedGrid,
                                                        const NFmiMetTime &theInterpolatedTime,
                                                        float wantedPressureLevel,
                                                        bool relative_uv)
{
  try
  {
    if (relative_uv)
      return PressureValues(theWantedGrid, theInterpolatedTime, wantedPressureLevel);

    if (!PressureDataAvailable())
      throw Fmi::Exception(
          BCP,
          "Error: NFmiFastQueryInfo::PressureValues - Can't calculate pressure values, data "
          "unsuitable.");

    NFmiGrid usedGrid(theWantedGrid);
    NFmiDataMatrix<float> values(usedGrid.XNumber(), usedGrid.YNumber(), kFloatMissing);

    for (usedGrid.Reset(); usedGrid.Next();)
    {
      float value = PressureLevelValue(wantedPressureLevel, usedGrid.LatLon(), theInterpolatedTime);
      values[usedGrid.Index() % usedGrid.XNumber()][usedGrid.Index() / usedGrid.XNumber()] = value;
    }

    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Interpolated value at the given point, interpolated in time too if requested
 */
// ----------------------------------------------------------------------

float NFmiFastQueryInfo::GridPointValue(const NFmiPoint &theLatLon,
                                        const NFmiMetTime &theInterpolatedTime,
                                        bool timeInterpolationNeeded)
{
  if (timeInterpolationNeeded)
    return InterpolatedValue(theLatLon, theInterpolatedTime, 180);
  return InterpolatedValue(theLatLon);
}

NFmiDataMatrix<float> NFmiFastQueryInfo::GridValues(const NFmiGrid &theWantedGrid,
                                                    const NFmiMetTime &theInterpolatedTime)
{
  try
  {
    NFmiGrid usedGrid(theWantedGrid);

    NFmiDataMatrix<float> values(usedGrid.XNumber(), usedGrid.YNumber(), kFloatMissing);
    bool timeInterpolationNeeded = (!Time(theInterpolatedTime));

    auto id = FmiParameterName(Param().GetParam()->GetIdent());

    if (id == kFmiWindUMS || id == kFmiWindVMS)
    {
      // Rotate U- and V-components by the difference of the true north azimuthal angles.
      //
      // Note: getting/setting isSubParamUsed flag is obsolete when no more setting the parameter
      // index;
      //           for now keeping it.

      bool isSubParamUsed = IsSubParamUsed();

      if (!Param(kFmiWindUMS))
        throw Fmi::Exception(BCP, "Data does not contain Wind U-component");
      if (!Param(kFmiWindVMS))
        throw Fmi::Exception(BCP, "Data does not contain Wind V-component");

      SetIsSubParamUsed(isSubParamUsed);

      // Get V values

      using valBuf = std::unique_ptr<float, void (*)(float*)>;

      valBuf vValues(new float[usedGrid.XNumber() * usedGrid.YNumber()], valBufDeleter);
      float *vPtr = vValues.get();

      for (usedGrid.Reset(); usedGrid.Next(); vPtr++)
        *vPtr = GridPointValue(usedGrid.LatLon(), theInterpolatedTime, timeInterpolationNeeded);

      // Get U values

      if (!Param(kFmiWindUMS))
        throw Fmi::Exception(BCP, "Internal error: could not switch to parameter U");
      SetIsSubParamUsed(isSubParamUsed);

      valBuf uValues(new float[usedGrid.XNumber() * usedGrid.YNumber()], valBufDeleter);
      float *uPtr = uValues.get();

      for (usedGrid.Reset(); usedGrid.Next(); uPtr++)
        *uPtr = GridPointValue(usedGrid.LatLon(), theInterpolatedTime, timeInterpolationNeeded);

      // Rotate

      uPtr = uValues.get();
      vPtr = vValues.get();

      for (usedGrid.Reset(); usedGrid.Next(); uPtr++, vPtr++)
        // codechecker_false_positive [core.CallAndMessage] both buffers are filled by an identical
        // loop over the same grid
        DoWindComponentFix(usedGrid, *uPtr, *vPtr, id, values);

      if (!Param(id))
        throw Fmi::Exception(BCP,
                             "Internal error: could not switch to parameter " + Fmi::to_string(id));
      SetIsSubParamUsed(isSubParamUsed);
    }

    else
    {
      // Normal access

      for (usedGrid.Reset(); usedGrid.Next();)
      {
        float value =
            GridPointValue(usedGrid.LatLon(), theInterpolatedTime, timeInterpolationNeeded);
        values[usedGrid.Index() % usedGrid.XNumber()][usedGrid.Index() / usedGrid.XNumber()] =
            value;
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

NFmiDataMatrix<float> NFmiFastQueryInfo::GridValues(const NFmiGrid &theWantedGrid,
                                                    const NFmiMetTime &theInterpolatedTime,
                                                    bool relative_uv)
{
  try
  {
    if (relative_uv)
      return GridValues(theWantedGrid, theInterpolatedTime);

    NFmiGrid usedGrid(theWantedGrid);
    NFmiDataMatrix<float> values(usedGrid.XNumber(), usedGrid.YNumber(), kFloatMissing);
    bool timeInterpolationNeeded = (!Time(theInterpolatedTime));

    for (usedGrid.Reset(); usedGrid.Next();)
    {
      float value = timeInterpolationNeeded
                        ? InterpolatedValue(usedGrid.LatLon(), theInterpolatedTime, 180)
                        : InterpolatedValue(usedGrid.LatLon());
      values[usedGrid.Index() % usedGrid.XNumber()][usedGrid.Index() / usedGrid.XNumber()] = value;
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Tämä hakee hilan sellaisenaan (datan originaali hila ja alue) halutulle korkeudelle [m].
// Jos haluat lentopinnoille dataa (Flight Level) on lentopinta -> metri kerroin = 30.5
// eli esim. lentopinta 50 saadaan laskulla 50 * 30.5 eli 1525 [m].
NFmiDataMatrix<float> NFmiFastQueryInfo::HeightValues(const NFmiMetTime &theInterpolatedTime,
                                                      float wantedHeightLevel)
{
  try
  {
    if (!HeightDataAvailable())
      throw Fmi::Exception(BCP,
                           "Error: NFmiFastQueryInfo::HeightValues - Can't calculate height "
                           "values, data unsuitable.");

    NFmiDataMatrix<float> values(GridXNumber(), GridYNumber(), kFloatMissing);

    for (ResetLocation(); NextLocation();)
    {
      float value = HeightValue(wantedHeightLevel, theInterpolatedTime);
      values[LocationIndex() % GridXNumber()][LocationIndex() / GridXNumber()] = value;
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Sama korkeus haku, mutta haluttuun hilaan ja projektioon.
NFmiDataMatrix<float> NFmiFastQueryInfo::HeightValues(const NFmiGrid &theWantedGrid,
                                                      const NFmiMetTime &theInterpolatedTime,
                                                      float wantedHeightLevel)
{
  try
  {
    if (!HeightDataAvailable())
      throw Fmi::Exception(BCP,
                           "Error: NFmiFastQueryInfo::HeightValues - Can't calculate height "
                           "values, data unsuitable.");
    NFmiGrid usedGrid(theWantedGrid);
    NFmiDataMatrix<float> values(usedGrid.XNumber(), usedGrid.YNumber(), kFloatMissing);

    auto id = FmiParameterName(Param().GetParam()->GetIdent());

    if (id == kFmiWindUMS || id == kFmiWindVMS)
    {
      // Rotate U- and V-components by the difference of the true north azimuthal angles.
      //
      // Note: getting/setting isSubParamUsed flag is obsolete when no more setting the parameter
      // index;
      //           for now keeping it.

      bool isSubParamUsed = IsSubParamUsed();

      if (!Param(kFmiWindUMS))
        throw Fmi::Exception(BCP, "Data does not contain Wind U-component");
      if (!Param(kFmiWindVMS))
        throw Fmi::Exception(BCP, "Data does not contain Wind V-component");

      SetIsSubParamUsed(isSubParamUsed);

      // Get V values

      using valBuf = std::unique_ptr<float, void (*)(float*)>;

      valBuf vValues(new float[usedGrid.XNumber() * usedGrid.YNumber()], valBufDeleter);
      float *vPtr = vValues.get();

      for (usedGrid.Reset(); usedGrid.Next(); vPtr++)
        *vPtr = HeightValue(wantedHeightLevel, usedGrid.LatLon(), theInterpolatedTime);

      // Get U values

      if (!Param(kFmiWindUMS))
        throw Fmi::Exception(BCP, "Internal error: could not switch to parameter U");
      SetIsSubParamUsed(isSubParamUsed);

      valBuf uValues(new float[usedGrid.XNumber() * usedGrid.YNumber()], valBufDeleter);
      float *uPtr = uValues.get();

      for (usedGrid.Reset(); usedGrid.Next(); uPtr++)
        *uPtr = HeightValue(wantedHeightLevel, usedGrid.LatLon(), theInterpolatedTime);

      // Rotate

      uPtr = uValues.get();
      vPtr = vValues.get();

      for (usedGrid.Reset(); usedGrid.Next(); uPtr++, vPtr++)
        // codechecker_false_positive [core.CallAndMessage] both buffers are filled by an identical
        // loop over the same grid
        DoWindComponentFix(usedGrid, *uPtr, *vPtr, id, values);

      if (!Param(id))
        throw Fmi::Exception(BCP,
                             "Internal error: could not switch to parameter " + Fmi::to_string(id));
      SetIsSubParamUsed(isSubParamUsed);
    }

    else
    {
      // Normal access

      for (usedGrid.Reset(); usedGrid.Next();)
      {
        float value = HeightValue(wantedHeightLevel, usedGrid.LatLon(), theInterpolatedTime);
        values[usedGrid.Index() % usedGrid.XNumber()][usedGrid.Index() / usedGrid.XNumber()] =
            value;
      }
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

NFmiDataMatrix<float> NFmiFastQueryInfo::HeightValues(const NFmiGrid &theWantedGrid,
                                                      const NFmiMetTime &theInterpolatedTime,
                                                      float wantedHeightLevel,
                                                      bool relative_uv)
{
  try
  {
    if (relative_uv)
      return HeightValues(theWantedGrid, theInterpolatedTime, wantedHeightLevel);

    if (!HeightDataAvailable())
      throw Fmi::Exception(BCP,
                           "Error: NFmiFastQueryInfo::HeightValues - Can't calculate height "
                           "values, data unsuitable.");

    NFmiGrid usedGrid(theWantedGrid);
    NFmiDataMatrix<float> values(usedGrid.XNumber(), usedGrid.YNumber(), kFloatMissing);

    for (usedGrid.Reset(); usedGrid.Next();)
    {
      float value = HeightValue(wantedHeightLevel, usedGrid.LatLon(), theInterpolatedTime);
      values[usedGrid.Index() % usedGrid.XNumber()][usedGrid.Index() / usedGrid.XNumber()] = value;
    }
    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Data pitää sisällään lokaatio tietoja datassaan, jos se on asemadataa ja sille löytyy
// kFmiLongitude ja kFmiLatitude parametrit
bool NFmiFastQueryInfo::HasLatlonInfoInData() const
{
  try
  {
    if (!Grid())
    {
      if (itsLongitudeParamIndex != gMissingIndex && itsLatitudeParamIndex != gMissingIndex)
        return true;
    }
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// jos datassa on kFmiLongitude ja kFmiLatitude parametrit, lasketaan sijanti asetetun ajan ja
// paikan suhteen niiden avulla
NFmiPoint NFmiFastQueryInfo::GetLatlonFromData()
{
  try
  {
    double lon = PeekParamValue(itsLongitudeParamIndex);
    double lat = PeekParamValue(itsLatitudeParamIndex);
    return NFmiPoint(lon, lat);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// jos tiedetään jonkin parametrin indeksi, tämän avulla voidaan kurkata sen parametrin arvoa
// (aika,paikka ja leveli jo asetettuja)
// HUOM! Ei toimi aliparametrien (TotalWind ja WeatherAndCloudiness) kanssa!!!!
float NFmiFastQueryInfo::PeekParamValue(unsigned long theParamIndex)
{
  try
  {
    if (theParamIndex < SizeParams())
    {
      if (IsSubParamUsed())
      {  // Jos ali parametri on käytössä, ei voida optimoida
        auto oldParam = static_cast<FmiParameterName>(Param().GetParamIdent());
        ParamIndex(theParamIndex);
        SetIsSubParamUsed(false);
        float value = FloatValue();
        Param(oldParam);
        return value;
      }

      size_t idx = Index(theParamIndex, itsLocationIndex, itsLevelIndex, itsTimeIndex);
      return NFmiQueryInfo::PeekValue(idx);
    }
    return kFloatMissing;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Näillä Start/Restore -funktioilla otetaan nykyinen parametri tila talteen ja otetaan käyttöön
// 'erikois' korkeus-parametri.
// Palauttaa true, jos muutos oli mahdollinen. Jos kyseistä parametria ei voi käyttää, palauttaa
// false:n.
// HUOM! jos tämän kutsu palauttaa true:n, voidaan korkeus parametria käyttää ja käytön jälkeen
// pitää kutsua vastaavaa RestoreAfterUsingPressureParam -funktiota.
bool NFmiFastQueryInfo::StartUsingPressureParam()
{
  try
  {
    if (fPressureValueAvailable)  // pitää tarkistaa onko tälle datalle paineparametria tarjolla
                                  // ollenkaan.
    {
      itsOldParamIndex = ParamIndex();  // otetaan talteen originaali parametri indeksi
      fOldFSubParamUsed =
          fUseSubParam;  // otetaan talteen tieto oliko originaali parametri ali-parametri vai ei
      ParamIndex(itsPressureParamIndex);
      fUseSubParam = false;
      return true;
    }
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Ja käytön jälkeen palautus.
void NFmiFastQueryInfo::RestoreAfterUsingPressureParam()
{
  try
  {
    if (itsOldParamIndex !=
        gMissingIndex)  // ei tehdä palautusta, jos vanha indeksi on missing-arvossa
    {
      ParamIndex(itsOldParamIndex);
      fUseSubParam = fOldFSubParamUsed;

      // asetetaan vielä old-valuet missing-tilaan
      itsOldParamIndex = gMissingIndex;
      fOldFSubParamUsed = false;
    }
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

bool NFmiFastQueryInfo::StartUsingHeightParam()
{
  try
  {
    if (fHeightValueAvailable)  // pitää tarkistaa onko tälle datalle korkeusparametria tarjolla
                                // ollenkaan.
    {
      itsOldParamIndex = ParamIndex();  // otetaan talteen originaali parametri indeksi
      fOldFSubParamUsed =
          fUseSubParam;  // otetaan talteen tieto oliko originaali parametri ali-parametri vai ei
      ParamIndex(itsHeightParamIndex);
      fUseSubParam = false;
      return true;
    }
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

void NFmiFastQueryInfo::RestoreAfterUsingHeightParam()
{
  try
  {
    RestoreAfterUsingPressureParam();  // tämä tekee tarvittavat asetukset
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// Universaali funktio, jolla saa halutunlaisen korkeus parametrin kyseiseltä leveliltä haluttuun
// kohtaan ja aikaa interpoloituna
float NFmiFastQueryInfo::GetLevelHeightValue(FmiParameterName theParId,
                                             const NFmiPoint &theLatlon,
                                             const NFmiMetTime &theTime)
{
  try
  {
    float heightValue = kFloatMissing;
    if (theParId == kFmiPressure)
    {
      if (StartUsingPressureParam())
      {
        heightValue = InterpolatedValue(theLatlon, theTime);
        RestoreAfterUsingPressureParam();
      }
      else if (fPressureLevelDataAvailable)
        heightValue = itsPressureLevelDataPressures[itsLevelIndex];
    }
    if (theParId == kFmiGeomHeight || theParId == kFmiGeopHeight)
    {
      if (StartUsingHeightParam())
      {
        heightValue = InterpolatedValue(theLatlon, theTime);
        RestoreAfterUsingHeightParam();
      }
    }

    return heightValue;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

float NFmiFastQueryInfo::GetLevelHeightValue(FmiParameterName theParId,
                                             const NFmiLocationCache &theLocationCache,
                                             const NFmiTimeCache &theTimeCache)
{
  try
  {
    float heightValue = kFloatMissing;
    if (theParId == kFmiPressure)
    {
      if (StartUsingPressureParam())
      {
        heightValue = CachedInterpolation(theLocationCache, theTimeCache);
        RestoreAfterUsingPressureParam();
      }
      else if (fPressureLevelDataAvailable)
        heightValue = itsPressureLevelDataPressures[itsLevelIndex];
    }
    else if (theParId == kFmiGeomHeight || theParId == kFmiGeopHeight)
    {
      if (StartUsingHeightParam())
      {
        heightValue = CachedInterpolation(theLocationCache, theTimeCache);
        RestoreAfterUsingHeightParam();
      }
      else if (fHeightLevelDataAvailable)
        heightValue = itsHeightLevelDataHeights[itsLevelIndex];
    }

    return heightValue;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Return native coordinates in a 2D matrix
 *
 * Note: NFmiDataMatrix is deprecated
 */
// ----------------------------------------------------------------------

Fmi::CoordinateMatrix NFmiFastQueryInfo::CoordinateMatrix(bool wrapped) const
{
  try
  {
    return itsHPlaceDescriptor->CoordinateMatrix(wrapped);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Test whether the data is global apart from needing a wrap around
 */
// ----------------------------------------------------------------------

bool NFmiFastQueryInfo::NeedsGlobeWrap() const
{
  try
  {
    return itsHPlaceDescriptor->NeedsGlobeWrap();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Palauttaa kaikki hilan data-arvot
 * Muutettu siten että hiladata menee kuten ennenkin, mutta
 * asemadata ladataankin 'yksiulotteiseen'-matriisiin (eli 1 x N).
 * Huom! x-dimension pitää olla 1 ja y-dimensioon laitetaan paikkojen
 * määrä ja sen pitää tapahtua näin jolloin matrix-luokka tekee
 * vain 1 + 1 vector-luokan instanssia (toisin päin tekisi 1 + N kpl).
 *
 * \param theMatrix The matrix in which to store the values
 */
// ----------------------------------------------------------------------

NFmiDataMatrix<float> NFmiFastQueryInfo::Values() const
{
  try
  {
    bool fIsGrid = IsGrid();
    unsigned long nx = fIsGrid ? itsGridXNumber : 1;
    unsigned long ny = fIsGrid ? itsGridYNumber : itsLocationSize;

    NFmiDataMatrix<float> values(nx, ny, kFloatMissing);

    size_t idx = Index(itsParamIndex, 0, itsLevelIndex, itsTimeIndex);
    size_t offset = Index(itsParamIndex, 1, itsLevelIndex, itsTimeIndex) - idx;

    // Mika: Must have this loop order so that the offset trick works

    for (unsigned long j = 0; j < ny; j++)
    {
      for (unsigned long i = 0; i < nx; i++)
      {
        values[i][j] = NFmiQueryInfo::PeekValue(idx);
        idx += offset;
      }
    }

    return values;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}
