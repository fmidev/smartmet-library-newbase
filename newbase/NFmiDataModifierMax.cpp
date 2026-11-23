// ======================================================================
/*!
 * \file NFmiDataModifierMax.cpp
 * \brief Implementation of class NFmiDataModifierMax
 */
// ======================================================================

#include "NFmiDataModifierMax.h"
#include "NFmiGlobals.h"

// ----------------------------------------------------------------------
/*!
 * Destructor does nothing special
 */
// ----------------------------------------------------------------------

NFmiDataModifierMax::~NFmiDataModifierMax() = default;
// ----------------------------------------------------------------------
/*!
 * Void constructor
 */
// ----------------------------------------------------------------------

NFmiDataModifierMax::NFmiDataModifierMax()
{
  itsExtremeValue = -3.4E+38F;
}
NFmiDataModifierMax::NFmiDataModifierMax(const NFmiDataModifierMax& theOther)

    = default;

NFmiDataModifier* NFmiDataModifierMax::Clone() const
{
  return new NFmiDataModifierMax(*this);
}
// ----------------------------------------------------------------------
/*!
 * \param theValue Undocumented
 */
// ----------------------------------------------------------------------
/*
void NFmiDataModifierMax::Calculate(float theValue)
{
  if(theValue != kFloatMissing)
        if(itsExtremeValue < theValue)
          itsExtremeValue = theValue;
}
*/
// ----------------------------------------------------------------------
/*!
 *
 */
// ----------------------------------------------------------------------

void NFmiDataModifierMax::Clear()
{
  NFmiDataModifier::Clear();  // the number of missing values
  itsExtremeValue = -3.4E+38F;
}
// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

float NFmiDataModifierMax::CalculationResult()
{
  return itsExtremeValue != -3.4E+38F && (fMissingValuesAllowed || itsNumberOfMissingValues <= 0)
             ? itsExtremeValue
             : kFloatMissing;
}

// ----------------------------------------------------------------------
/*!
 * \param value Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiDataModifierMax::IsNewExtreme(float value)
{
  return value > itsExtremeValue;
}
// ======================================================================
