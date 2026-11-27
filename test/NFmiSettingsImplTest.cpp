// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiSettingsImpl
 */
// ======================================================================

#include "NFmiFileSystem.h"
#include "NFmiSettingsImpl.h"
#include "NFmiStringTools.h"
#include <regression/tframe.h>
#include <fstream>
#include <iostream>
#include <string>

//! Protection against conflicts with global functions
namespace NFmiSettingsImplTest
{
// ----------------------------------------------------------------------
/*!
 * \brief Test the set() method
 */
// ----------------------------------------------------------------------

void set(void)
{
  NFmiSettingsImpl::Instance().Clear();

  NFmiSettingsImpl::Instance().Set("foo", "bar", false);
  if (!NFmiSettingsImpl::Instance().IsSet("foo"))
    TEST_FAILED("set(foo,bar) failed to create variable");

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test the value() method
 */
// ----------------------------------------------------------------------

void value(void)
{
  NFmiSettingsImpl::Instance().Clear();

  NFmiSettingsImpl::Instance().Set("foo", "bar", false);
  if (!NFmiSettingsImpl::Instance().IsSet("foo"))
    TEST_FAILED("set(foo,bar) failed to create variable");

  NFmiSettingsImpl::Instance().Set("foo2", "${foo}", false);
  if (NFmiSettingsImpl::Instance().Value("foo2") != "bar")
    TEST_FAILED("Failed to expand foo2 = ${foo}");

  NFmiSettingsImpl::Instance().Set("foo3", "${foo2}/${foo}", false);
  if (NFmiSettingsImpl::Instance().Value("foo3") != "bar/bar")
    TEST_FAILED("Failed to expand ${foo2}/${foo}");

  NFmiSettingsImpl::Instance().Set("foo4", "$(foo)/foo", false);
  if (NFmiSettingsImpl::Instance().Value("foo4") != "bar/foo")
    TEST_FAILED("Failed to expand $(foo)/bar");

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Recursive definitions must throw instead of looping forever
 */
// ----------------------------------------------------------------------

void recursion()
{
  NFmiSettingsImpl::Instance().Clear();

  NFmiSettingsImpl::Instance().Set("r1", "${r2}", false);
  NFmiSettingsImpl::Instance().Set("r2", "${r1}", false);

  try
  {
    NFmiSettingsImpl::Instance().Value("r1");
    TEST_FAILED("Value(r1) should throw for r1 = ${r2}, r2 = ${r1}");
  }
  catch (...)
  {
  }

  // A long chain of expansions is not a recursion
  NFmiSettingsImpl::Instance().Set("c0", "x", false);
  for (int i = 1; i <= 50; i++)
    NFmiSettingsImpl::Instance().Set(
        "c" + std::to_string(i), "${c" + std::to_string(i - 1) + "}", false);
  if (NFmiSettingsImpl::Instance().Value("c50") != "x")
    TEST_FAILED("Failed to expand a chain of 50 variables");

  NFmiSettingsImpl::Instance().Clear();

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test the read() method
 */
// ----------------------------------------------------------------------

void read()
{
  {
    NFmiSettingsImpl::Instance().Clear();

    if (!NFmiSettingsImpl::Instance().Read("data/settings.cnf"))
      TEST_FAILED("read(settings.conf) failed");

    if (!NFmiSettingsImpl::Instance().IsSet("var1"))
      TEST_FAILED("var1 should be set after reading settings.conf");

    if (!NFmiSettingsImpl::Instance().IsSet("var2"))
      TEST_FAILED("var2 should be set after reading settings.conf");

    if (!NFmiSettingsImpl::Instance().IsSet("var3"))
      TEST_FAILED("var3 should be set after reading settings.conf");

    if (!NFmiSettingsImpl::Instance().IsSet("var4"))
      TEST_FAILED("var4 should be set after reading settings.conf");

    if (!NFmiSettingsImpl::Instance().IsSet("space1::x1"))
      TEST_FAILED("space1::x1 should be set after reading settings.conf");

    if (!NFmiSettingsImpl::Instance().IsSet("space1::x2"))
      TEST_FAILED("space1::x2 should be set after reading settings.conf");

    if (!NFmiSettingsImpl::Instance().IsSet("space2::y1"))
      TEST_FAILED("space2::y1 should be set after reading settings.conf");

    if (!NFmiSettingsImpl::Instance().IsSet("space2::y2"))
      TEST_FAILED("space2::y2 should be set after reading settings.conf");

    if (!NFmiSettingsImpl::Instance().IsSet("space3::space4::z1"))
      TEST_FAILED("space3::space4::z1 should be set after reading settings.conf");

    if (!NFmiSettingsImpl::Instance().IsSet("space3::space4::z2"))
      TEST_FAILED("space3::space4::z2 should be set after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("var1") != "1")
      TEST_FAILED("var1 should be 1 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("var2") != "2")
      TEST_FAILED("var2 should be 2 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("var3") != "1")
      TEST_FAILED("var3 should be 1 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("var4") != "2")
      TEST_FAILED("var4 should be 2 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space1::x1") != "1")
      TEST_FAILED("space1::x1 should be 1 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space1::x2") != "2")
      TEST_FAILED("space1::x2 should be 2 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space2::y1") != "1")
      TEST_FAILED("space2::y1 should be 1 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space2::y2") != "2")
      TEST_FAILED("space2::y2 should be 2 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space3::space4::z1") != "1")
      TEST_FAILED("space3::space4::z1 should be 1 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space3::space4::z2") != "2")
      TEST_FAILED("space3::space4::z2 should be 2 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space5::y1") != "1")
      TEST_FAILED("space5::y1 be 1 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space5::y2") != "2")
      TEST_FAILED("space5::y2 be 2 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space5::z1") != "1")
      TEST_FAILED("space5::z1 be 1 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space5::z2") != "2")
      TEST_FAILED("space5::z2 be 2 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space6::space7::y1") != "1")
      TEST_FAILED("space6::space7::y1 be 1 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space6::space7::y2") != "2")
      TEST_FAILED("space6::space7::y2 be 2 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space6::space7::z1") != "1")
      TEST_FAILED("space6::space7::z1 be 1 after reading settings.conf");

    if (NFmiSettingsImpl::Instance().Value("space6::space7::z2") != "2")
      TEST_FAILED("space6::space7::z2 be 2 after reading settings.conf");
  }

  {
    NFmiSettingsImpl::Instance().Clear();

    if (!NFmiSettingsImpl::Instance().Read("data/settings_spaces.cnf"))
      TEST_FAILED("read(settings_spaces.conf) failed");
  }

  // The text "include" inside a name or a value is not an include directive
  {
    NFmiSettingsImpl::Instance().Clear();

    const std::string incfile = "test_included.conf";
    const std::string conffile = "test_include.conf";
    {
      std::ofstream out(incfile.c_str());
      out << "inc = 3" << std::endl;
    }
    {
      std::ofstream out(conffile.c_str());
      out << "a = 1" << std::endl
          << "cpath = /usr/include/foo" << std::endl
          << "include_stations = true" << std::endl
          << "include " << incfile << std::endl
          << "last = include" << std::endl;
    }

    bool ok = NFmiSettingsImpl::Instance().Read(conffile);
    NFmiFileSystem::RemoveFile(conffile);
    NFmiFileSystem::RemoveFile(incfile);

    if (!ok)
      TEST_FAILED("Failed to read a file with the text include in a name and in a value");
    if (NFmiSettingsImpl::Instance().Value("a") != "1")
      TEST_FAILED("a should be 1");
    if (NFmiSettingsImpl::Instance().Value("cpath") != "/usr/include/foo")
      TEST_FAILED("cpath should be /usr/include/foo");
    if (NFmiSettingsImpl::Instance().Value("include_stations") != "true")
      TEST_FAILED("include_stations should be true");
    if (NFmiSettingsImpl::Instance().Value("inc") != "3")
      TEST_FAILED("inc should be 3 from the included file");
    if (NFmiSettingsImpl::Instance().Value("last") != "include")
      TEST_FAILED("last should be include");
  }

  try
  {
    NFmiSettingsImpl::Instance().Clear();

    if (NFmiSettingsImpl::Instance().Read("data/settings_newline.cnf"))
      TEST_FAILED("read(settings_newline.conf) should have failed");
  }
  catch (...)
  {
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// A namespace left open at the end of a file used to become the prefix of the next file

void read_unclosed_namespace()
{
  NFmiSettingsImpl::Instance().Clear();

  if (!NFmiSettingsImpl::Instance().Read("data/settings_unclosed.cnf"))
    TEST_FAILED("read(settings_unclosed.cnf) failed");
  if (NFmiSettingsImpl::Instance().Value("space9::a", "") != "1")
    TEST_FAILED("space9::a should be 1 after reading settings_unclosed.cnf");

  if (!NFmiSettingsImpl::Instance().Read("data/settings.cnf"))
    TEST_FAILED("read(settings.cnf) failed");
  if (NFmiSettingsImpl::Instance().IsSet("space9::var1"))
    TEST_FAILED("var1 of settings.cnf should not be in the namespace of the previous file");
  if (!NFmiSettingsImpl::Instance().IsSet("var1"))
    TEST_FAILED("var1 should be set after reading settings.cnf");
  if (!NFmiSettingsImpl::Instance().IsSet("space1::x1"))
    TEST_FAILED("space1::x1 should be set after reading settings.cnf");

  NFmiSettingsImpl::Instance().Clear();
  TEST_PASSED();
}

// ----------------------------------------------------------------------

// #define lines must work on Linux, they used to be removed as comments

void read_define()
{
  NFmiSettingsImpl::Instance().Clear();

  if (!NFmiSettingsImpl::Instance().Read("data/settings_define.cnf"))
    TEST_FAILED("read(settings_define.cnf) failed");
  if (NFmiSettingsImpl::Instance().Value("color", "") != "red")
    TEST_FAILED("color should be red, not '" + NFmiSettingsImpl::Instance().Value("color", "") +
                "'");
  if (NFmiSettingsImpl::Instance().Value("size", "") != "12")
    TEST_FAILED("size should be 12, not '" + NFmiSettingsImpl::Instance().Value("size", "") + "'");

  NFmiSettingsImpl::Instance().Clear();
  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * Test NFmiSettingsImpl::save()
 */
// ----------------------------------------------------------------------

void save()
{
  using namespace std;

  NFmiSettingsImpl::Instance().Clear();

  // create the dummy configuration files
  const string conffile1 = "test1.conf";
  const string conffile2 = "test2.conf";

  {
    ofstream out1(conffile1.c_str(), ios::out);
    if (!out1)
      TEST_FAILED("Failed to open " + conffile1 + " for writing");
    out1 << "a = a" << endl << "b = b" << endl << "c\t=\tc" << endl;
    out1.close();
  }

  {
    ofstream out2(conffile2.c_str(), ios::out);
    if (!out2)
      TEST_FAILED("Failed to open " + conffile2 + " for writing");
    out2 << "A = A" << endl << "B = B" << endl << "c\t=\tc" << endl;
    out2.close();
  }

  if (!NFmiSettingsImpl::Instance().Read(conffile1))
    TEST_FAILED("Failed to read settings from " + conffile1);
  if (!NFmiSettingsImpl::Instance().Read(conffile2))
    TEST_FAILED("Failed to read settings from " + conffile2);

  NFmiSettingsImpl::Instance().Set("a", "new a", false);
  NFmiSettingsImpl::Instance().Set("b", "new b", false);
  NFmiSettingsImpl::Instance().Set("c", "new c", false);

  NFmiSettingsImpl::Instance().Set("A", "new A", false);
  NFmiSettingsImpl::Instance().Set("B", "new B", false);
  NFmiSettingsImpl::Instance().Set("C", "new C", false);

  NFmiSettingsImpl::Instance().Save();

  // now test the saved values
  NFmiSettingsImpl::Instance().Clear();
  if (!NFmiSettingsImpl::Instance().Read(conffile1))
    TEST_FAILED("Failed to read settings from " + conffile1);
  if (NFmiSettingsImpl::Instance().Value("a") != "new a")
    TEST_FAILED("Failed to change 'a' to 'new a'");
  if (NFmiSettingsImpl::Instance().Value("b") != "new b")
    TEST_FAILED("Failed to change 'b' to 'new b'");
  if (NFmiSettingsImpl::Instance().Value("c") != "c")
    TEST_FAILED("Failed to keep 'c' as 'c'");

  NFmiSettingsImpl::Instance().Clear();
  if (!NFmiSettingsImpl::Instance().Read(conffile2))
    TEST_FAILED("Failed to read settings from " + conffile2);
  if (NFmiSettingsImpl::Instance().Value("A") != "new A")
    TEST_FAILED("Failed to change 'A' to 'new A'");
  if (NFmiSettingsImpl::Instance().Value("B") != "new B")
    TEST_FAILED("Failed to change 'b' to 'new b'");
  if (NFmiSettingsImpl::Instance().Value("c") != "new c")
    TEST_FAILED("Failed to change 'c' to 'new c'");

  NFmiFileSystem::RemoveFile(conffile1);
  NFmiFileSystem::RemoveFile(conffile2);

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * Save() must change the variable itself, not the first text ending with its name
 */
// ----------------------------------------------------------------------

void save_exact_name()
{
  using namespace std;

  NFmiSettingsImpl::Instance().Clear();

  const string conffile = "test3.conf";
  {
    ofstream out(conffile.c_str(), ios::out);
    if (!out)
      TEST_FAILED("Failed to open " + conffile + " for writing");
    out << "beta = 5" << endl << "# a = 0" << endl << "  a = 1" << endl << "ab = 3" << endl;
  }

  if (!NFmiSettingsImpl::Instance().Read(conffile))
    TEST_FAILED("Failed to read settings from " + conffile);

  NFmiSettingsImpl::Instance().Set("a", "2", false);
  NFmiSettingsImpl::Instance().Save();

  string contents;
  {
    ifstream in(conffile.c_str());
    contents = NFmiStringTools::ReadFile(in);
  }
  NFmiFileSystem::RemoveFile(conffile);
  NFmiSettingsImpl::Instance().Clear();

  const string expected = "beta = 5\n# a = 0\n  a = 2\nab = 3\n";
  if (contents != expected)
    TEST_FAILED("Saved file should be\n" + expected + "not\n" + contents);

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * Test NFmiSettingsImpl::ToString()
 */
// ----------------------------------------------------------------------

void tostring()
{
  using namespace std;

  NFmiSettingsImpl::Instance().Clear();

  NFmiSettingsImpl::Instance().Set("foo", "bar", false);
  if (NFmiSettingsImpl::Instance().ToString() != "foo = bar\n")
    TEST_FAILED("Failed to convert settings to string after foo=bar");

  NFmiSettingsImpl::Instance().Set("foo2", "bar2", false);
  if (NFmiSettingsImpl::Instance().ToString() != "foo = bar\nfoo2 = bar2\n")
    TEST_FAILED("Failed to convert settings to string after foo2=bar2");

  NFmiSettingsImpl::Instance().Set("foo", "bar2", false);
  if (NFmiSettingsImpl::Instance().ToString() != "foo = bar2\nfoo2 = bar2\n")
    TEST_FAILED("Failed to convert settings to string after foo=bar2");

  NFmiSettingsImpl::Instance().Set("bar", "foo", false);

  if (NFmiSettingsImpl::Instance().ToString("foo") != "foo = bar2\nfoo2 = bar2\n")
    TEST_FAILED("Failed to filter out foo* settings");
  if (NFmiSettingsImpl::Instance().ToString("bar") != "bar = foo\n")
    TEST_FAILED("Failed to filter out bar* settings");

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
    TEST(set);
    TEST(value);
    TEST(recursion);
    TEST(read);
    TEST(read_unclosed_namespace);
    TEST(read_define);
    TEST(save);
    TEST(save_exact_name);
    TEST(tostring);
  }
};

}  // namespace NFmiSettingsImplTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiSettingsImpl tester" << endl << "=======================" << endl;
  NFmiSettingsImplTest::tests t;
  return t.run();
}

// ======================================================================
