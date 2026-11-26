// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiLagrange
 */
// ======================================================================

#include "NFmiLagrange.h"
#include <regression/tframe.h>
#include <cmath>
#include <iostream>
#include <string>

using namespace std;

//! Protection against conflicts with global functions
namespace NFmiLagrangeTest
{
// ----------------------------------------------------------------------
/*!
 * \brief 1D interpolation at and between the nodes
 */
// ----------------------------------------------------------------------

void interpolate1d()
{
  // y = s^2 is reproduced exactly by a second order polynomial
  const double s[] = {1, 2, 4};
  const double y[] = {1, 4, 16};
  NFmiLagrange lagrange(s, y, 3);

  double v = lagrange.Interpolate(3.0);
  if (std::abs(v - 9) > 1e-9)
    TEST_FAILED("Value at 3 should be 9, got " + to_string(v));
  for (int i = 0; i < 3; i++)
  {
    v = lagrange.Interpolate(s[i]);
    if (std::abs(v - y[i]) > 1e-9)
      TEST_FAILED("Value at node " + to_string(s[i]) + " should be " + to_string(y[i]) +
                  ", got " + to_string(v));
  }
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char *error_message_prefix() const { return "\n\t"; }
  void test(void) { TEST(interpolate1d); }
};

}  // namespace NFmiLagrangeTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiLagrange tester" << endl << "===================" << endl;
  NFmiLagrangeTest::tests t;
  return t.run();
}

// ======================================================================
