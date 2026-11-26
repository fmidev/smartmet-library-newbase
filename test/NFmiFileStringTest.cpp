// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiFileString
 */
// ======================================================================

#include "NFmiFileString.h"
#include <regression/tframe.h>
#include <iostream>
#include <string>

using namespace std;

//! Protection against conflicts with global functions
namespace NFmiFileStringTest
{
// ----------------------------------------------------------------------
/*!
 * \brief Test ChangeScandinavian()
 */
// ----------------------------------------------------------------------

void changescandinavian()
{
  // Latin-1 input as in press product files
  NFmiFileString str(NFmiString("/tmp/\xe4\xf6\xe5\xc4\xd6\xc5x.ps"));
  try
  {
    str.ChangeScandinavian();
  }
  catch (...)
  {
    TEST_FAILED("ChangeScandinavian threw");
  }
  if (string(str.CharPtr()) != "/tmp/aoaAOAx.ps")
    TEST_FAILED("Expected /tmp/aoaAOAx.ps, got " + string(str.CharPtr()));
  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test ReplaceDirectory() for relative and absolute paths
 */
// ----------------------------------------------------------------------

void replacedirectory()
{
  const char *cases[][2] = {{"/a/b/f.txt", "/a/c/f.txt"},
                            {"a/b/f.txt", "a/c/f.txt"},
                            {"x/a/b/f.txt", "x/a/c/f.txt"},
                            {"./b/f.txt", "./c/f.txt"},
                            {"b/f.txt", "c/f.txt"}};
  for (const auto &c : cases)
  {
    NFmiFileString str{NFmiString(c[0])};
    str.ReplaceDirectory(NFmiString("c"));
    if (string(str.CharPtr()) != c[1])
      TEST_FAILED("ReplaceDirectory(c) of " + string(c[0]) + " should be " + c[1] + ", not " +
                  string(str.CharPtr()));
  }
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char *error_message_prefix() const { return "\n\t"; }
  void test(void)
  {
    TEST(changescandinavian);
    TEST(replacedirectory);
  }
};

}  // namespace NFmiFileStringTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiFileString tester" << endl << "=====================" << endl;
  NFmiFileStringTest::tests t;
  return t.run();
}

// ======================================================================
