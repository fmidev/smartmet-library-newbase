// ======================================================================
/*!
 * \file NFmiDataModifierMin.cpp
 * \brief Implementation of class NFmiDataModifierMin
 */
// ======================================================================
/*!
 * \class NFmiDataModifierMin
 *
 * Undocumented
 *
 */
// ======================================================================

#include "NFmiDataModifierMin.h"
#include "NFmiGlobals.h"

// ----------------------------------------------------------------------
/*!
 * Destructor does nothing special
 */
// ----------------------------------------------------------------------

NFmiDataModifierMin::~NFmiDataModifierMin() = default;
// ----------------------------------------------------------------------
/*!
 * Void constructor
 */
// ----------------------------------------------------------------------

NFmiDataModifierMin::NFmiDataModifierMin()
{
  itsExtremeValue = 3.4E+38F;
}
NFmiDataModifierMin::NFmiDataModifierMin(const NFmiDataModifierMin& theOther)

    = default;

NFmiDataModifier* NFmiDataModifierMin::Clone() const
{
  return new NFmiDataModifierMin(*this);
}
// ----------------------------------------------------------------------
/*!
 * \param theValue Undocumented
 */
// ----------------------------------------------------------------------
/*
void NFmiDataModifierMin::Calculate(float theValue)
{
  if(theValue != kFloatMissing)
        if(itsExtremeValue > theValue)
          itsExtremeValue = theValue;
}
*/
// ----------------------------------------------------------------------
/*!
 *
 */
// ----------------------------------------------------------------------

void NFmiDataModifierMin::Clear()
{
  NFmiDataModifier::Clear();  // the number of missing values
  itsExtremeValue = 3.4E+38F;
}
// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

float NFmiDataModifierMin::CalculationResult()
{
  return itsExtremeValue != 3.4E+38F && (fMissingValuesAllowed || itsNumberOfMissingValues <= 0)
             ? itsExtremeValue
             : kFloatMissing;
}

// ----------------------------------------------------------------------
/*!
 * \param value Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiDataModifierMin::IsNewExtreme(float value)
{
  return value < itsExtremeValue;
}
// ======================================================================
