// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiHPlaceDescriptor
 */
// ======================================================================

#include "NFmiAreaFactory.h"
#include "NFmiGrid.h"
#include "NFmiHPlaceDescriptor.h"
#include "NFmiLocation.h"
#include "NFmiPoint.h"
#include "NFmiQueryData.h"
#include "NFmiQueryInfo.h"
#include "NFmiString.h"
#include <regression/tframe.h>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// The test data

NFmiQueryData qd;
NFmiHPlaceDescriptor qi;

//! Protection against conflicts with global functions
namespace NFmiHPlaceDescriptorTest
{
// ----------------------------------------------------------------------

void nearestpoint()
{
  NFmiQueryData qd("data/pistedata.fqd");
  const NFmiHPlaceDescriptor& hdesc = qd.Info()->HPlaceDescriptor();
  NFmiHPlaceDescriptor h(hdesc);

  if (!h.NearestPoint(NFmiPoint(25, 60)))
    TEST_FAILED("Failed to set Harmaja coordinates");
  if (h.Location()->GetName() != NFmiString("Harmaja"))
    TEST_FAILED("Wrong name for coordinates 25,60: " +
                std::string(h.Location()->GetName().CharPtr()));

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void nearestlocation()
{
  NFmiQueryData qd("data/pistedata.fqd");
  const NFmiHPlaceDescriptor& hdesc = qd.Info()->HPlaceDescriptor();
  NFmiHPlaceDescriptor h(hdesc);

  NFmiLocation harmaja(25, 60);
  if (!h.NearestLocation(harmaja))
    TEST_FAILED("Failed to set Harmaja coordinates");
  if (h.Location()->GetName() != NFmiString("Harmaja"))
    TEST_FAILED("Wrong name for coordinates 25,60: " +
                std::string(h.Location()->GetName().CharPtr()));

  if (h.NearestLocation(harmaja, 10 * 1000))
    TEST_FAILED("Should fail to set Harmaja coordinates with 10 km max radius");

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void nearestlocations()
{
  NFmiQueryData qd("data/pistedata.fqd");
  const NFmiHPlaceDescriptor& h = qd.Info()->HPlaceDescriptor();

  NFmiLocation harmaja(25, 60);

  {
    // Search max 10 locations with unlimited radius
    auto res = h.NearestLocations(harmaja, 10);

    if (res.size() != 10)
      TEST_FAILED("Should have found 10 locations since there was no search radius");

    if (res[0].first != 142)
      TEST_FAILED("Should have found Harmaja (id=142) first");
  }

  {
    // Search max 10 locations with limited radius
    auto res = h.NearestLocations(harmaja, 10, 50 * 1000);

    if (res.size() != 8)
      TEST_FAILED("Should have found 8 locations with search radius 50 km")

    if (res[0].first != 142)
      TEST_FAILED("Should have found Harmaja (id=142) first");
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void isinside()
{
  // Test point data first
  {
    NFmiQueryData qd("data/pistedata.fqd");
    const NFmiHPlaceDescriptor& h = qd.Info()->HPlaceDescriptor();

    if (h.IsInside(NFmiPoint(25, 60), 10 * 1000))
      TEST_FAILED("Should not have found Harmaja with a 10 km radius");
    if (!h.IsInside(NFmiPoint(25, 60), 20 * 1000))
      TEST_FAILED("Should have found Harmaja with a 20 km radius");
  }

  // Test grid data

  {
    NFmiQueryData qd("data/hiladata.sqd");

    const NFmiHPlaceDescriptor& h = qd.Info()->HPlaceDescriptor();

    if (!h.IsInside(NFmiPoint(25, 60), 10 * 1000))
      TEST_FAILED("Should have found coordinate 25,60 with a 10 km radius");
    if (h.IsInside(NFmiPoint(0, 0), 10 * 1000))
      TEST_FAILED("Should not have found 0,0 from the grid data");
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// The copy constructor must copy the location activity like operator= does

void copyactivity()
{
  NFmiQueryData qd("data/pistedata.fqd");
  NFmiHPlaceDescriptor h(qd.Info()->HPlaceDescriptor());
  if (h.Size() < 3)
    TEST_FAILED("The test data should have at least 3 locations");
  h.Index(1);
  h.SetActivity(false);

  NFmiHPlaceDescriptor copy(h);
  copy.Index(1);
  if (copy.IsActive())
    TEST_FAILED("Location 1 of a copy constructed descriptor should be inactive");
  copy.Index(2);
  if (!copy.IsActive())
    TEST_FAILED("Location 2 of a copy constructed descriptor should be active");

  NFmiHPlaceDescriptor assigned;
  assigned = h;
  assigned.Index(1);
  if (assigned.IsActive())
    TEST_FAILED("Location 1 of an assigned descriptor should be inactive");

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * The actual test suite
 */
// ----------------------------------------------------------------------

// ----------------------------------------------------------------------

// A grid goes around the globe if one more column at the same intervals would be the first
// column again. A grid of at most 600 columns was not recognized.

void needsglobewrap()
{
  struct Case
  {
    const char* area;
    unsigned long nx;
    unsigned long ny;
    bool wrap;
  };

  const std::vector<Case> cases = {
      // Around the globe in steps of 0.25, 0.5, 1 and 2.5 degrees from Greenwich
      {"latlon:0,-90,359.75,90", 1440, 721, true},
      {"latlon:0,-90,359.5,90", 720, 361, true},
      {"latlon:0,-90,359,90", 360, 181, true},
      {"latlon:0,-90,357.5,90", 144, 73, true},
      // and from the antimeridian
      {"latlon:-180,-90,179.75,90", 1440, 721, true},
      {"latlon:-180,-90,179,90", 360, 181, true},
      {"latlon:-180,-90,177.5,90", 144, 73, true},
      // The first meridian is also the last column of the grid
      {"latlon:-180,-90,180,90", 361, 181, false},
      // The column of 359E is missing too
      {"latlon:0,-90,358,90", 359, 181, false},
      // Not global
      {"latlon:0,-90,180,90", 181, 181, false},
      {"latlon:10,50,40,70", 31, 21, false}};

  std::string msg;
  for (const auto& c : cases)
  {
    std::shared_ptr<NFmiArea> area(NFmiAreaFactory::Create(c.area));
    NFmiGrid grid(area.get(), c.nx, c.ny);
    NFmiHPlaceDescriptor hdesc(grid);
    if (hdesc.NeedsGlobeWrap() != c.wrap)
      msg += std::string("\n\t") + c.area + " with " + std::to_string(c.nx) + " columns " +
             (c.wrap ? "should need" : "should not need") + " a column to go around the globe";
  }

  if (!msg.empty())
    TEST_FAILED(msg);

  TEST_PASSED();
}

class tests : public tframe::tests
{
  virtual const char* error_message_prefix() const { return "\n\t"; }
  void test(void)
  {
    TEST(nearestpoint);
    TEST(nearestlocation);
    TEST(nearestlocations);
    TEST(isinside);
    TEST(copyactivity);
    TEST(needsglobewrap);
  }
};

}  // namespace NFmiHPlaceDescriptorTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiHPlaceDescriptor tester" << endl << "===========================" << endl;
  NFmiHPlaceDescriptorTest::tests t;
  return t.run();
}

// ======================================================================
