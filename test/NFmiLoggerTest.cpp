// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiLogger
 */
// ======================================================================

#include "NFmiLogger.h"
#include <regression/tframe.h>
#include <iostream>
#include <string>

using namespace std;

//! Protection against conflicts with global functions
namespace NFmiLoggerTest
{
// ----------------------------------------------------------------------
/*!
 * \brief An absolute log path is used as is
 */
// ----------------------------------------------------------------------

void absolutepath()
{
  NFmiLogger logger("/nonexistent/logs", "test.log", false, false, NFmiLogger::kNoPeriod);
  if (logger.CurrentLogFileName() != "/nonexistent/logs/test.log")
    TEST_FAILED("Expected /nonexistent/logs/test.log, got " + logger.CurrentLogFileName());
  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Removing a level that is not in use keeps it unused
 */
// ----------------------------------------------------------------------

void removelevel()
{
  NFmiLogger logger("/nonexistent/logs", "test.log", false, false, NFmiLogger::kNoPeriod);
  logger.UsedLoggingLevels(NFmiLogger::kError);
  logger.RemoveLevel(NFmiLogger::kInfo);
  if (logger.UsedLoggingLevels() != NFmiLogger::kError)
    TEST_FAILED("Removing kInfo should leave only kError (32), got " +
                to_string(logger.UsedLoggingLevels()));
  logger.RemoveLevel(NFmiLogger::kError);
  if (logger.UsedLoggingLevels() != 0)
    TEST_FAILED("Removing kError should leave 0, got " + to_string(logger.UsedLoggingLevels()));
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char *error_message_prefix() const { return "\n\t"; }
  void test(void)
  {
    TEST(absolutepath);
    TEST(removelevel);
  }
};

}  // namespace NFmiLoggerTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiLogger tester" << endl << "=================" << endl;
  NFmiLoggerTest::tests t;
  return t.run();
}

// ======================================================================
