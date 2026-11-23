// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiParamBag
 */
// ======================================================================

#include "NFmiDataIdent.h"
#include "NFmiParam.h"
#include "NFmiParamBag.h"
#include "NFmiParameterName.h"
#include <regression/tframe.h>
#include <iostream>
#include <string>

using namespace std;

//! Protection against conflicts with global functions
namespace NFmiParamBagTest
{
// ----------------------------------------------------------------------
/*!
 * \brief A bag with Temperature and TotalWind, which has two sub parameters
 */
// ----------------------------------------------------------------------

NFmiParamBag makebag()
{
  NFmiParamBag subbag;
  subbag.Add(NFmiDataIdent(NFmiParam(kFmiWindDirection, "WindDirection")));
  subbag.Add(NFmiDataIdent(NFmiParam(kFmiWindSpeedMS, "WindSpeedMS")));

  NFmiParamBag bag;
  bag.Add(NFmiDataIdent(NFmiParam(kFmiTemperature, "Temperature")));
  bag.Add(NFmiDataIdent(NFmiParam(kFmiTotalWindMS, "TotalWind"),
                        NFmiProducer(),
                        kContinuousParam,
                        true,
                        true,
                        false,
                        true,
                        true,
                        &subbag));
  return bag;
}

// ----------------------------------------------------------------------
/*!
 * \brief A copy positioned at a sub parameter must use its own sub parameter
 */
// ----------------------------------------------------------------------

void copysubparam()
{
  NFmiParamBag a = makebag();
  if (!a.SetCurrent(kFmiWindSpeedMS, false))
    TEST_FAILED("Failed to set the sub parameter WindSpeedMS");
  if (a.Current(false)->GetParamIdent() != kFmiWindSpeedMS)
    TEST_FAILED("The current parameter should be WindSpeedMS");

  {
    NFmiParamBag b(a);
    if (b.Current(false) == nullptr)
      TEST_FAILED("The current sub parameter of a copied bag is null");
    if (b.Current(false) == a.Current(false))
      TEST_FAILED("The current sub parameter of a copied bag points into the original bag");
    if (b.Current(false)->GetParamIdent() != kFmiWindSpeedMS)
      TEST_FAILED("The current parameter of a copied bag should be WindSpeedMS");

    b.SetCurrentActive(false, false);
    if (b.Current(false)->IsActive())
      TEST_FAILED("The sub parameter of the copy should be inactive after SetCurrentActive");
    if (!a.Current(false)->IsActive())
      TEST_FAILED("Deactivating the sub parameter of a copy deactivated it in the original bag");
  }

  {
    NFmiParamBag c;
    c = a;
    if (c.Current(false) == nullptr)
      TEST_FAILED("The current sub parameter of an assigned bag is null");
    if (c.Current(false) == a.Current(false))
      TEST_FAILED("The current sub parameter of an assigned bag points into the original bag");
    if (c.Current(false)->GetParamIdent() != kFmiWindSpeedMS)
      TEST_FAILED("The current parameter of an assigned bag should be WindSpeedMS");
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * The actual test suite
 */
// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char* error_message_prefix() const { return "\n\t"; }
  void test(void)
  {
    TEST(copysubparam);
  }
};

}  // namespace NFmiParamBagTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiParamBag tester" << endl << "===================" << endl;
  NFmiParamBagTest::tests t;
  return t.run();
}

// ======================================================================
