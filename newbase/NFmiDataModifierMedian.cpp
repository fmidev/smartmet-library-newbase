// ======================================================================
/*!
 * \file NFmiDataModifierMedian.cpp
 * \brief Implementation of class NFmiDataModifierMedian (8.10.03/EL)
 */
// ======================================================================

#include "NFmiDataModifierMedian.h"
#include "NFmiGlobals.h"
#include "NFmiQueryInfo.h"
#include <algorithm>

// ----------------------------------------------------------------------
/*!
 * Destructor does nothing special
 */
// ----------------------------------------------------------------------

NFmiDataModifierMedian::~NFmiDataModifierMedian() = default;
// ----------------------------------------------------------------------
/*!
 * Void constructor
 */
// ----------------------------------------------------------------------

NFmiDataModifierMedian::NFmiDataModifierMedian(float theLimitProsent)
    : itsLimitProsent(theLimitProsent)
{
  fCalculationResultOk = false;
}

NFmiDataModifierMedian::NFmiDataModifierMedian(const NFmiDataModifierMedian& theOther)
    : NFmiDataModifier(theOther), itsLimitProsent(theOther.itsLimitProsent)
{
}

NFmiDataModifier* NFmiDataModifierMedian::Clone() const
{
  return new NFmiDataModifierMedian(*this);
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

// ----------------------------------------------------------------------

float NFmiDataModifierMedian::Median()
{
  if (itsMedianArray.empty())
    return kFloatMissing;  // mielestäni tämän pitää palauttaa missing value eikä heittää poikkeusta
                           // (Marko)
  std::sort(itsMedianArray.begin(), itsMedianArray.end());
  //  return itsMedianArray[itsMedianArray.size()/2];
  // Clamp the index, the 100% fractile would otherwise read past the end of the array
  const auto n = itsMedianArray.size();
  const auto pos = static_cast<long>(n * itsLimitProsent / 100.F);
  const auto index = std::clamp(pos, 0L, static_cast<long>(n - 1));
  return itsMedianArray[index];
}

// ----------------------------------------------------------------------
/*!
 * \param theValue Undocumented
 */
// ----------------------------------------------------------------------

void NFmiDataModifierMedian::Calculate(float theValue)
{
  if (CheckMissingValues(theValue))
  {
    // Just add the input value into median kernel window array.
    // Do not (re)compute median until in method 'Median()'.

    itsMedianArray.push_back(theValue);
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theQI Undocumented
 */
// ----------------------------------------------------------------------

void NFmiDataModifierMedian::Calculate(NFmiQueryInfo* theQI)
{
  Calculate(theQI->FloatValue());
}
// ----------------------------------------------------------------------
/*!
 *
 */
// ----------------------------------------------------------------------

void NFmiDataModifierMedian::Clear()
{
  NFmiDataModifier::Clear();  // the number of missing values
  itsMedianArray.resize(0);
  fCalculationResultOk = false;
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

float NFmiDataModifierMedian::CalculationResult()
{
  if (fCalculationResultOk)
    return Median();

  return kFloatMissing;
}

void NFmiDataModifierMedian::LimitProsent(float newValue)
{
  if (newValue < 0.F)
    itsLimitProsent = 0.F;
  else if (newValue > 100.F)
    itsLimitProsent = 100.F;
  else
    itsLimitProsent = newValue;
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

// ======================================================================
