// ======================================================================
/*!
 * \file NFmiDataModifierAvg.cpp
 * \brief Implementation of class NFmiDataModifierAvg
 */
// ======================================================================
/*!
 * \class NFmiDataModifierAvg
 *
 * Undocumented
 *
 */
// ======================================================================

#include "NFmiDataModifierAvg.h"
#include "NFmiGlobals.h"
#include "NFmiQueryInfo.h"

// ----------------------------------------------------------------------
/*!
 * Destructor does nothing special
 */
// ----------------------------------------------------------------------

NFmiDataModifierAvg::~NFmiDataModifierAvg() = default;
// ----------------------------------------------------------------------
/*!
 * Void constructor
 */
// ----------------------------------------------------------------------

NFmiDataModifierAvg::NFmiDataModifierAvg()
{
  fCalculationResultOk = false;
}

NFmiDataModifierAvg::NFmiDataModifierAvg(const NFmiDataModifierAvg& theOther)

    = default;

NFmiDataModifier* NFmiDataModifierAvg::Clone() const
{
  return new NFmiDataModifierAvg(*this);
}
// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

float NFmiDataModifierAvg::Avg() const
{
  return itsAverage;
}
// ----------------------------------------------------------------------
/*!
 * \param theValue Undocumented
 */
// ----------------------------------------------------------------------

void NFmiDataModifierAvg::Calculate(float theValue)
{
  if (CheckMissingValues(theValue))
  {
    itsCounter++;
    itsAverage -= ((itsAverage - theValue) / itsCounter);
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theQI Undocumented
 */
// ----------------------------------------------------------------------

void NFmiDataModifierAvg::Calculate(NFmiQueryInfo* theQI)
{
  Calculate(theQI->FloatValue());
}
// ----------------------------------------------------------------------
/*!
 *
 */
// ----------------------------------------------------------------------

void NFmiDataModifierAvg::Clear()
{
  NFmiDataModifier::Clear();  // the number of missing values
  itsCounter = 0;
  itsAverage = 0;
  fCalculationResultOk = false;
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

float NFmiDataModifierAvg::CalculationResult()
{
  if (fCalculationResultOk)
    return itsAverage;
  return kFloatMissing;
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

long NFmiDataModifierAvg::Counter() const
{
  return itsCounter;
}
// ======================================================================
