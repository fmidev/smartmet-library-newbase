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
/*!
 * \brief 2D interpolation with a different number of s and t nodes
 */
// ----------------------------------------------------------------------

void interpolate2d()
{
  // y[i][j] = s[j] + 10 * t[i] with 3 s nodes and 2 t nodes
  const double s[] = {0, 1, 2};
  const double t[] = {0, 1};
  double y[6];
  for (int i = 0; i < 2; i++)
    for (int j = 0; j < 3; j++)
      y[3 * i + j] = s[j] + 10 * t[i];
  NFmiLagrange lagrange(s, t, y, 3, 2);

  double v = lagrange.Interpolate(1.5, 0.5);
  if (std::abs(v - 6.5) > 1e-9)
    TEST_FAILED("Value at 1.5,0.5 should be 6.5, got " + to_string(v));
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char *error_message_prefix() const { return "\n\t"; }
  void test(void)
  {
    TEST(interpolate1d);
    TEST(interpolate2d);
  }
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
