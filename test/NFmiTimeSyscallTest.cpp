// ======================================================================
/*!
 * \file
 * \brief Counts the system calls NFmiTime constructions make
 *
 * glibc mktime() stats /etc/localtime on every call when TZ is unset, and
 * NFmiTime::SetZoneDifferenceHour() runs in nearly every constructor. The
 * test runs this program again under strace with TZ unset and checks that
 * the constructions make almost no stat-family system calls. It is skipped
 * if strace is not installed or cannot trace (no ptrace permission).
 */
// ======================================================================

#include "NFmiTime.h"
#include <regression/tframe.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unistd.h>
#include <vector>

using namespace std;

namespace NFmiTimeSyscallTest
{
const char* constructOption = "--construct";

// Make the given number of NFmiTime constructions, each of which resolves the local zone
int construct(long n)
{
  long sum = 0;
  for (long i = 0; i < n; i++)
  {
    NFmiTime t(static_cast<short>(2020 + i % 7),
               static_cast<short>(1 + i % 12),
               static_cast<short>(1 + i % 28),
               static_cast<short>(i % 24));
    sum += t.GetZoneDifferenceHour();
  }
  return sum == 12345678 ? 1 : 0;  // use the result so that nothing is optimized away
}

string findStrace()
{
  const char* path = getenv("PATH");
  string dirs = (path != nullptr ? path : "/usr/bin:/bin");
  dirs += ":/usr/bin";
  stringstream ss(dirs);
  string dir;
  while (getline(ss, dir, ':'))
  {
    if (dir.empty())
      continue;
    string file = dir + "/strace";
    if (access(file.c_str(), X_OK) == 0)
      return file;
  }
  return "";
}

string selfPath()
{
  vector<char> buffer(4096);
  ssize_t n = readlink("/proc/self/exe", buffer.data(), buffer.size() - 1);
  if (n <= 0)
    return "";
  return string(buffer.data(), static_cast<size_t>(n));
}

// Run this program under strace -c with TZ unset and return the number of stat-family calls,
// or -1 if strace failed
long statCalls(const string& strace, const string& self, long n)
{
  char tmpl[] = "/tmp/NFmiTimeSyscallTest.XXXXXX";
  int fd = mkstemp(tmpl);
  if (fd < 0)
    return -1;
  close(fd);
  string cmd = "env -u TZ " + strace + " -f -c -e trace=%%stat -o " + tmpl + " " + self + " " +
               constructOption + " " + to_string(n) + " >/dev/null 2>&1";
  int status = system(cmd.c_str());
  long calls = -1;
  if (status == 0)
  {
    // The summary ends with "100.00 <seconds> <usecs/call> <calls> [<errors>] total"
    ifstream in(tmpl);
    string line;
    calls = 0;
    while (getline(in, line))
    {
      stringstream ls(line);
      vector<string> words;
      string word;
      while (ls >> word)
        words.push_back(word);
      if (words.size() >= 5 && words.back() == "total")
        calls = atol(words[3].c_str());
    }
  }
  unlink(tmpl);
  return calls;
}

void constructions_do_not_stat_the_zone_file()
{
  const string strace = findStrace();
  if (strace.empty())
  {
    cout << "\n\tSKIPPED: strace is not installed";
    TEST_PASSED();
  }
  const string self = selfPath();
  if (self.empty())
  {
    cout << "\n\tSKIPPED: cannot find the test program for strace";
    TEST_PASSED();
  }
  if (system((strace + " -f -o /dev/null /bin/true >/dev/null 2>&1").c_str()) != 0)
  {
    cout << "\n\tSKIPPED: strace cannot trace here (no ptrace permission?)";
    TEST_PASSED();
  }

  // %%stat is every stat-family call (stat, newfstatat, statx...), the startup ones included
  const long n = 100000;
  const long base = statCalls(strace, self, 0);
  if (base < 0)
  {
    cout << "\n\tSKIPPED: strace -c -e trace=%%stat failed (strace too old?)";
    TEST_PASSED();
  }
  const long calls = statCalls(strace, self, n);
  if (calls < 0)
    TEST_FAILED("Running the constructions under strace failed");

  // mktime made one stat of /etc/localtime per construction
  const long extra = calls - base;
  if (extra >= 100)
    TEST_FAILED(to_string(n) + " NFmiTime constructions with TZ unset made " + to_string(extra) +
                " stat calls, expected fewer than 100");
  TEST_PASSED();
}

class tests : public tframe::tests
{
  virtual const char* error_message_prefix() const { return "\n\t"; }
  void test(void) { TEST(constructions_do_not_stat_the_zone_file); }
};

}  // namespace NFmiTimeSyscallTest

int main(int argc, char* argv[])
{
  if (argc == 3 && strcmp(argv[1], NFmiTimeSyscallTest::constructOption) == 0)
    return NFmiTimeSyscallTest::construct(atol(argv[2]));

  cout << endl << "NFmiTime system call tester" << endl << "===========================" << endl;
  NFmiTimeSyscallTest::tests t;
  return t.run();
}

// ======================================================================
