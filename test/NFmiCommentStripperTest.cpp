// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiCommentStripper
 */
// ======================================================================

#include "NFmiCommentStripper.h"
#include "NFmiPreProcessor.h"
#include <regression/tframe.h>
#include <iostream>
#include <string>

//! Protection against conflicts with global functions
namespace NFmiCommentStripperTest
{
// ----------------------------------------------------------------------
/*!
 * \brief Test nested block comments
 */
// ----------------------------------------------------------------------

void nested()
{
  // no #, no //, block comments, nested, keep spaces
  NFmiCommentStripper stripper(false, false, true, true, false);

  if (!stripper.Strip("a /* b /* c */ d */ e\n"))
    TEST_FAILED("Failed to strip nested comments: " + stripper.GetMessage());
  if (stripper.GetString() != "a  e\n")
    TEST_FAILED("Nested comments should leave 'a  e', not " + stripper.GetString());

  if (stripper.Strip("a /* b\n"))
    TEST_FAILED("An unterminated comment should fail");

  if (stripper.Strip("a */ b\n"))
    TEST_FAILED("A comment end without a start should fail");

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test comments which are far from the start of the text
 */
// ----------------------------------------------------------------------

void nested_long_text()
{
  NFmiCommentStripper stripper(false, false, true, true, false);

  // The comment is after position 32700 (kShortMissing)
  const std::string text(40000, 'x');

  if (!stripper.Strip(text + "/* c */\n"))
    TEST_FAILED("Failed to strip a comment after 40000 characters: " + stripper.GetMessage());
  if (stripper.GetString() != text + "\n")
    TEST_FAILED("Incorrect result for a comment after 40000 characters, size is " +
                std::to_string(stripper.GetString().size()));

  if (!stripper.Strip("/* a */" + text + "/* b /* c */ d */\n"))
    TEST_FAILED("Failed to strip comments around 40000 characters: " + stripper.GetMessage());
  if (stripper.GetString() != text + "\n")
    TEST_FAILED("Incorrect result for comments around 40000 characters, size is " +
                std::to_string(stripper.GetString().size()));

  if (stripper.Strip(text + "/* c\n"))
    TEST_FAILED("An unterminated comment after 40000 characters should fail");

  if (stripper.Strip(text + " c */\n"))
    TEST_FAILED("A comment end without a start after 40000 characters should fail");

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// A replacement which contains the replaced text used to be replaced again forever

void replace_containing_key()
{
  NFmiPreProcessor processor;
  processor.AddReplaceString("$dir", "/data/$dir/in");
  processor.AddReplaceString("5vrk", "9vrk");
  processor.SetString("path $dir and $dir, 5vrk");
  if (!processor.ReplaceAll())
    TEST_FAILED("ReplaceAll failed");
  if (processor.GetString() != "path /data/$dir/in and /data/$dir/in, 9vrk")
    TEST_FAILED("Got '" + processor.GetString() + "'");
  if (processor.NumOfReplacesDone() != 3)
    TEST_FAILED("Three replacements should have been done, not " +
                std::to_string(processor.NumOfReplacesDone()));

  // Text which forms the replaced text again after a replacement is still replaced
  NFmiPreProcessor processor2;
  processor2.AddReplaceString("ab", "");
  processor2.SetString("xaabby");
  processor2.ReplaceAll();
  if (processor2.GetString() != "xy")
    TEST_FAILED("Got '" + processor2.GetString() + "' instead of 'xy'");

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
    TEST(nested);
    TEST(nested_long_text);
    TEST(replace_containing_key);
  }
};

}  // namespace NFmiCommentStripperTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiCommentStripper tester" << endl << "==========================" << endl;
  NFmiCommentStripperTest::tests t;
  return t.run();
}

// ======================================================================
