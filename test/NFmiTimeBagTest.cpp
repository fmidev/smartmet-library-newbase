// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiTimeBag
 */
// ======================================================================

#include "NFmiGlobals.h"
#include "NFmiMetTime.h"
#include "NFmiStaticTime.h"
#include "NFmiString.h"
#include "NFmiTimeBag.h"
#include "NFmiTimeDescriptor.h"
#include "NFmiTimeList.h"
#include "NFmiTimePeriod.h"
#include <regression/tframe.h>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

namespace NFmiTimeBagTest
{
NFmiMetTime t(int day, int hour, int minute = 0)
{
  return NFmiMetTime(2008, 8, day, hour, minute, 0, 1);
}

std::string str(const NFmiMetTime& time)
{
  return std::string(time.ToStr(kYYYYMMDDHHMM).CharPtr());
}

// 2008-08-05 00:00 ... 2008-08-06 00:00 every 3 hours = 9 times
NFmiTimeBag bag()
{
  return NFmiTimeBag(t(5, 0), t(6, 0), NFmiTimePerioid(180));
}

// ----------------------------------------------------------------------

void size_and_iteration()
{
  auto b = bag();
  if (b.GetSize() != 9)
    TEST_FAILED("Size should be 9, got " + std::to_string(b.GetSize()));
  if (b.IsEmpty())
    TEST_FAILED("Bag should not be empty");

  int count = 0;
  NFmiMetTime previous;
  for (b.Reset(); b.Next();)
  {
    if (count > 0 && b.CurrentTime().DifferenceInMinutes(previous) != 180)
      TEST_FAILED("Times should be 180 minutes apart at " + str(b.CurrentTime()));
    previous = b.CurrentTime();
    ++count;
  }
  if (count != 9)
    TEST_FAILED("Iteration should visit 9 times, got " + std::to_string(count));
  if (previous != t(6, 0))
    TEST_FAILED("Last iterated time should be the last time, got " + str(previous));

  // Backward iteration
  count = 0;
  for (b.Reset(kBackward); b.Previous();)
  {
    if (count == 0 && b.CurrentTime() != t(6, 0))
      TEST_FAILED("Backward iteration should start from the last time, got " +
                  str(b.CurrentTime()));
    ++count;
  }
  if (count != 9)
    TEST_FAILED("Backward iteration should visit 9 times, got " + std::to_string(count));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void inside_and_current()
{
  auto b = bag();
  if (!b.IsInside(t(5, 4)))
    TEST_FAILED("05 04:00 should be inside");
  if (!b.IsInside(t(5, 0)) || !b.IsInside(t(6, 0)))
    TEST_FAILED("The end points should be inside");
  if (b.IsInside(t(6, 3)))
    TEST_FAILED("06 03:00 should not be inside");

  if (!b.SetCurrent(t(5, 9)))
    TEST_FAILED("Setting an existing time should succeed");
  if (b.CurrentTime() != t(5, 9))
    TEST_FAILED("Current time should be 05 09:00, got " + str(b.CurrentTime()));
  if (b.SetCurrent(t(5, 10)))
    TEST_FAILED("Setting a time between the timesteps should fail");

  if (!b.SetTime(2) || b.CurrentTime() != t(5, 6))
    TEST_FAILED("Time index 2 should be 05 06:00, got " + str(b.CurrentTime()));
  if (b.SetTime(9))
    TEST_FAILED("Time index 9 should be out of range");

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void nearest_time()
{
  auto b = bag();

  if (!b.FindNearestTime(t(5, 4)) || b.CurrentTime() != t(5, 3))
    TEST_FAILED("Nearest time to 04:00 should be 03:00, got " + str(b.CurrentTime()));
  if (!b.FindNearestTime(t(5, 5)) || b.CurrentTime() != t(5, 6))
    TEST_FAILED("Nearest time to 05:00 should be 06:00, got " + str(b.CurrentTime()));

  if (!b.FindNearestTime(t(5, 5), kBackward) || b.CurrentTime() != t(5, 3))
    TEST_FAILED("Nearest earlier time to 05:00 should be 03:00, got " + str(b.CurrentTime()));
  if (!b.FindNearestTime(t(5, 4), kForward) || b.CurrentTime() != t(5, 6))
    TEST_FAILED("Nearest later time to 04:00 should be 06:00, got " + str(b.CurrentTime()));

  // A time range limit
  if (b.FindNearestTime(t(5, 4, 30), kCenter, 60))
    TEST_FAILED("No time should be within 60 minutes of 04:30");
  if (!b.FindNearestTime(t(5, 4, 30), kCenter, 90))
    TEST_FAILED("03:00 and 06:00 are within 90 minutes of 04:30");

  // Outside the bag
  if (!b.FindNearestTime(t(7, 0)) || b.CurrentTime() != t(6, 0))
    TEST_FAILED("Nearest time after the bag should be the last time, got " +
                str(b.CurrentTime()));
  if (b.FindNearestTime(t(7, 0), kForward))
    TEST_FAILED("No later time should exist after the bag");

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void intersection_and_prune()
{
  auto b = bag();
  NFmiTimeBag other(t(5, 12), t(6, 12), NFmiTimePerioid(180));
  NFmiTimeBag result;
  if (!b.CalcIntersection(other, result))
    TEST_FAILED("The bags should intersect");
  if (result.FirstTime() != t(5, 12) || result.LastTime() != t(6, 0))
    TEST_FAILED("Intersection should be 05 12:00-06 00:00, got " + str(result.FirstTime()) +
                "-" + str(result.LastTime()));

  NFmiTimeBag disjoint(t(7, 0), t(7, 12), NFmiTimePerioid(180));
  if (b.CalcIntersection(disjoint, result))
    TEST_FAILED("Disjoint bags should not intersect");

  auto pruned = bag();
  pruned.PruneTimes(4);
  if (pruned.GetSize() != 4 || pruned.FirstTime() != t(5, 0))
    TEST_FAILED("Pruning from the end should keep the 4 first times, got " +
                std::to_string(pruned.GetSize()) + " from " + str(pruned.FirstTime()));

  auto pruned2 = bag();
  pruned2.PruneTimes(4, false);
  if (pruned2.GetSize() != 4 || pruned2.LastTime() != t(6, 0))
    TEST_FAILED("Pruning from the start should keep the 4 last times, got " +
                std::to_string(pruned2.GetSize()) + " until " + str(pruned2.LastTime()));

  auto moved = bag();
  moved.MoveByMinutes(60);
  if (moved.FirstTime() != t(5, 1) || moved.LastTime() != t(6, 1) || moved.GetSize() != 9)
    TEST_FAILED("Moving by 60 minutes should shift the whole bag");

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void timelist_equality()
{
  NFmiTimeList two, three, other, empty1, empty2;
  two.Add(new NFmiMetTime(t(5, 0)));
  two.Add(new NFmiMetTime(t(5, 1)));
  three.Add(new NFmiMetTime(t(5, 0)));
  three.Add(new NFmiMetTime(t(5, 1)));
  three.Add(new NFmiMetTime(t(5, 2)));
  other.Add(new NFmiMetTime(t(5, 0)));
  other.Add(new NFmiMetTime(t(5, 2)));

  NFmiTimeList copy(two);
  if (!(two == copy))
    TEST_FAILED("A time list should be equal to its copy");
  if (two == other)
    TEST_FAILED("Time lists with different times should not be equal");
  if (two == three || three == two)
    TEST_FAILED("A time list should not be equal to a longer list starting with the same times");
  if (!(empty1 == empty2))
    TEST_FAILED("Two empty time lists should be equal");
  if (empty1 == two || two == empty1)
    TEST_FAILED("An empty time list should not be equal to a list with times");

  // Time descriptors follow
  NFmiTimeDescriptor desc2(t(5, 0), two);
  NFmiTimeDescriptor desc3(t(5, 0), three);
  NFmiTimeDescriptor desc2b(t(5, 0), copy);
  NFmiTimeDescriptor bagdesc(t(5, 0), NFmiTimeBag(t(5, 0), t(5, 1), 60));
  if (!(desc2 == desc2b))
    TEST_FAILED("Time descriptors with the same time list should be equal");
  if (desc2 == desc3)
    TEST_FAILED("Time descriptors with 2 and 3 times should not be equal");
  if (desc2 == bagdesc || bagdesc == desc2)
    TEST_FAILED("A time descriptor with a time list should not be equal to one with a time bag");

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// A zero resolution used to end in a division by zero

void zero_resolution()
{
  // In a file: different first and last times with resolution 0
  {
    std::istringstream input("2020 1 1 12 0 0\n2020 1 1 18 0 0\n0 0 0 0 0 0 0\n");
    NFmiTimeBag bag;
    try
    {
      input >> bag;
      TEST_FAILED("Reading a time bag with resolution 0 should throw");
    }
    catch (const std::exception&)
    {
    }
  }

  // The same first and last time is a valid bag of one time
  {
    std::istringstream input("2020 1 1 12 0 0\n2020 1 1 12 0 0\n0 0 0 0 0 0 0\n");
    NFmiTimeBag bag;
    input >> bag;
    if (bag.GetSize() != 1)
      TEST_FAILED("A time bag with one time should have size 1");
  }

  // A bag of one time may have the resolution 0: Next() gives the time once
  {
    NFmiTimeBag bag(t(5, 0), t(5, 0), NFmiTimePerioid(0));
    if (!bag.Next() || bag.CurrentTime() != t(5, 0))
      TEST_FAILED("Next should give the only time of the bag");
    if (bag.SetCurrent(t(5, 3)))
      TEST_FAILED("SetCurrent should fail for a time which is not in a bag of one time");
    if (!bag.SetCurrent(t(5, 0)))
      TEST_FAILED("SetCurrent should succeed for the only time of the bag");
    if (bag.CurrentTime() != t(5, 0) || bag.CurrentIndex() != 0)
      TEST_FAILED("The current time should be the only time of the bag");
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// SizeActive and SetActivePeriod used the time bag of a descriptor made of a time list

void timelist_activity()
{
  NFmiTimeList list;
  list.Add(new NFmiMetTime(t(5, 0)));
  list.Add(new NFmiMetTime(t(5, 3)));
  list.Add(new NFmiMetTime(t(5, 6)));
  NFmiTimeDescriptor desc(t(5, 0), list);
  if (desc.SizeActive() != 3)
    TEST_FAILED("All 3 times should be active, got " + std::to_string(desc.SizeActive()));
  desc.Time(t(5, 0));
  if (!desc.SetActivePeriod(true, NFmiTimeBag(t(5, 3), t(5, 6), 180)))
    TEST_FAILED("SetActivePeriod should find the times of the period");
  if (desc.SizeActive() != 2)
    TEST_FAILED("2 times should be active, got " + std::to_string(desc.SizeActive()));
  TEST_PASSED();
}

// ----------------------------------------------------------------------

// The assignment operator did not copy the flags the copy constructor copies

void descriptor_assignment()
{
  NFmiTimeDescriptor source(t(5, 0), bag(), kLongitude, true);
  source.OriginLatest(true);
  NFmiTimeDescriptor target(t(5, 0), bag());
  target = source;
  if (target.TimeLocalization() != kLongitude)
    TEST_FAILED("Assignment should copy the time localization");
  if (!target.IsInterpolation())
    TEST_FAILED("Assignment should copy the interpolation flag");
  if (!target.IsOriginLatest())
    TEST_FAILED("Assignment should copy the origin latest flag");
  TEST_PASSED();
}

// ----------------------------------------------------------------------

// Next and Previous after Find, FindNearestTime or Index of a reset list

void timelist_next_after_find()
{
  NFmiTimeList list;
  list.Add(new NFmiMetTime(t(5, 0)));
  list.Add(new NFmiMetTime(t(5, 3)));
  list.Add(new NFmiMetTime(t(5, 6)));

  list.Reset();
  if (!list.Find(t(5, 3)) || !list.Next() || *list.Current() != t(5, 6))
    TEST_FAILED("Reset, Find(03:00), Next should give 06:00");
  list.Reset();
  if (!list.Find(t(5, 3)) || !list.Previous() || *list.Current() != t(5, 0))
    TEST_FAILED("Reset, Find(03:00), Previous should give 00:00");
  list.Reset();
  if (!list.FindNearestTime(t(5, 4), kCenter) || !list.Next() || *list.Current() != t(5, 6))
    TEST_FAILED("Reset, FindNearestTime(04:00), Next should give 06:00");
  list.Reset();
  if (!list.Index(1) || !list.Next() || *list.Current() != t(5, 6))
    TEST_FAILED("Reset, Index(1), Next should give 06:00");
  TEST_PASSED();
}

// ----------------------------------------------------------------------

// A 36 hour resolution is normalised to 1 day 12 hours, the hours must not be lost

void resolution_over_a_day()
{
  // The assignment normalises the resolution
  NFmiTimeBag b;
  b = NFmiTimeBag(t(1, 0), t(5, 12), NFmiTimePerioid(36 * 60));
  if (b.Resolution() != 36 * 60)
    TEST_FAILED("Resolution should be 2160 minutes, got " + std::to_string(b.Resolution()));
  if (b.GetSize() != 4)
    TEST_FAILED("Size should be 4, got " + std::to_string(b.GetSize()));

  const NFmiMetTime expected[] = {t(1, 0), t(2, 12), t(4, 0), t(5, 12)};
  int count = 0;
  for (b.Reset(); b.Next();)
  {
    if (count < 4 && b.CurrentTime() != expected[count])
      TEST_FAILED("Time " + std::to_string(count) + " should be " + str(expected[count]) +
                  ", got " + str(b.CurrentTime()));
    ++count;
  }
  if (count != 4)
    TEST_FAILED("Iteration should visit 4 times, got " + std::to_string(count));

  count = 0;
  for (b.Reset(kBackward); b.Previous();)
  {
    if (count < 4 && b.CurrentTime() != expected[3 - count])
      TEST_FAILED("Backward time " + std::to_string(count) + " should be " +
                  str(expected[3 - count]) + ", got " + str(b.CurrentTime()));
    ++count;
  }
  if (count != 4)
    TEST_FAILED("Backward iteration should visit 4 times, got " + std::to_string(count));

  if (!b.SetTime(2) || b.CurrentTime() != t(4, 0))
    TEST_FAILED("Time index 2 should be " + str(t(4, 0)) + ", got " + str(b.CurrentTime()));

  NFmiMetTime time = t(1, 0);
  time.NextMetTime(NFmiTimePerioid(0, 1, 1, 12, 0, 0));
  if (time != NFmiMetTime(2008, 9, 2, 12, 0, 0, 1))
    TEST_FAILED("One month, a day and 12 hours from " + str(t(1, 0)) +
                " should be 200809021200, got " + str(time));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  const char* error_message_prefix() const override { return "\n\t"; }
  void test() override
  {
    TEST(size_and_iteration);
    TEST(inside_and_current);
    TEST(nearest_time);
    TEST(intersection_and_prune);
    TEST(timelist_equality);
    TEST(zero_resolution);
    TEST(timelist_activity);
    TEST(descriptor_assignment);
    TEST(timelist_next_after_find);
    TEST(resolution_over_a_day);
  }
};

}  // namespace NFmiTimeBagTest

int main()
{
  cout << endl << "NFmiTimeBag tester" << endl << "==================" << endl;
  NFmiTimeBagTest::tests t;
  return t.run();
}
