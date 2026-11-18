// ======================================================================
/*!
 * \file
 * \brief Implementation of namespace NFmiIndexMaskTools
 *
 * \section sec_NFmiIndexMaskTools_details Implementation details
 *
 * Most mask creation operations need to find the points closest
 * to some given point or path. For this purpose it is useful
 * not to iterate through the entire grid, querying the distances
 * for each point, but to iterate the nearest points first, until
 * at some point we can decide that no more points can be as near.
 *
 * Note that for complicated SVG paths the point inside polygon
 * test may be quite inefficient (linear). To speed up for example
 * MaskInside, we may calculate the insidedness and distance from
 * the mask for a fixed point. Any point within the radius established
 * by the distance of the fixed point to the edge of the polygon
 * must belong to the same region as the fixed point. We may update
 * the fixed point whenever we have to calculate the distance and
 * insidedness again to move the fixed point closer to the points
 * being investigated. Most mask operations can be optimized
 * similarly.
 */
// ======================================================================
/*!
 * \namespace NFmiIndexMaskTools
 *
 * \brief Tools for creating and analyzing NFmiIndexMask objects
 *
 * One can create masks from paths and points:
 * \code
 * using namespace NFmiIndexMaskTools;
 * NFmiIndexMask mask = MaskInside(grid,path);
 * NFmiIndexMask mask = MaskOutside(grid,path);
 * NFmiIndexMask mask = MaskExpand(grid,path,distance);
 * NFmiIndexMask mask = MaskShrink(grid,path,distance);
 * NFmiIndexMask mask = MaskDistance(grid,path,distance);
 * NFmiIndexMask mask = MaskDistance(grid,point,distance);
 * \endcode
 * or one can create masks from the grid values themselves
 * \code
 * NFmiIndexMask mask = MaskBelow(grid,limit);
 * NFmiIndexMask mask = MaskAbove(grid,limit);
 * NFmiIndexMask mask = MaskRange(grid,lolimit,hilimit);
 * \endcode
 * The above calls are especially useful when used with
 * the NFmiSvgTools to create NFmiSvgPath distance grids.
 *
 * The regression test directory contains two sample files,
 * suomi.svg and vesiraja.svg. Below are sample results
 * for various function calls, as visualized by MaskString.
 *
 * \htmlonly
 * <font size="1">
 * \endhtmlonly
 * \code
 * MaskInside(grid,suomi):
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............XX..............
 * ..............XXXX............
 * ..............XXXX............
 * .............XXXX.............
 * .......XX....XXXX.............
 * .......XX....XXXX.............
 * ........XXXX.XXXX.............
 * .........XXXXXXXX.............
 * ..........XXXXXXX.............
 * ..........XXXXXXXX............
 * ...........XXXXXXXX...........
 * ..........XXXXXXXXX...........
 * ..........XXXXXXXXX...........
 * ...........XXXXXXX............
 * ...........XXXXXXX............
 * ...........XXXXXXX............
 * ...........XXXXXXXX...........
 * ...........XXXXXXXX...........
 * ...........XXXXXXXX...........
 * ...........XXXXXXXXX..........
 * ...........XXXXXXXXX..........
 * ............XXXXXXX...........
 * .............XXXXXX...........
 * .............XXXXXXX..........
 * .............XXXXXX...........
 * .............XXXXXXX..........
 * ............XXXXXXXX..........
 * ...........XXXXXXXXX..........
 * ...........XXXXXXXXXX.........
 * ..........XXXXXXXXXXX.........
 * ..........XXXXXXXXXX..........
 * .........XXXXXXXXXXXX.........
 * ........XXXXXXXXXXXXX.........
 * ......X.XXXXXXXXXXXXXX........
 * .......XXXXXXXXXXXXXXXX.......
 * ......XXXXXXXXXXXXXXXXX.......
 * ......XXXXXXXXXXXXXXXXX.......
 * ......XXXXXXXXXXXXXXXXX.......
 * ......XXXXXXXXXXXXXXXX........
 * ......XXXXXXXXXXXXXXXX........
 * ......XXXXXXXXXXXXXXX.........
 * ......XXXXXXXXXXXXXXX.........
 * .......XXXXXXXXXXXXX..........
 * ......XXXXXXXXXXXXXX..........
 * ......XXXXXXXXXXXXX...........
 * ......XXXXXXXXXXXXX...........
 * ......XXXXXXXXXXXX............
 * ......XXXXXXXXXXX.............
 * ...X...XXXXXXXX...............
 * ...X..X.XXXXX.................
 * ........XXXX..................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * \endcode
 *
 * \code
 * MaskOutside(grid,suomi):
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXX..XXXXXXXXXXXXXX
 * XXXXXXXXXXXXXX....XXXXXXXXXXXX
 * XXXXXXXXXXXXXX....XXXXXXXXXXXX
 * XXXXXXXXXXXXX....XXXXXXXXXXXXX
 * XXXXXXX..XXXX....XXXXXXXXXXXXX
 * XXXXXXX..XXXX....XXXXXXXXXXXXX
 * XXXXXXXX....X....XXXXXXXXXXXXX
 * XXXXXXXXX........XXXXXXXXXXXXX
 * XXXXXXXXXX.......XXXXXXXXXXXXX
 * XXXXXXXXXX........XXXXXXXXXXXX
 * XXXXXXXXXXX........XXXXXXXXXXX
 * XXXXXXXXXX.........XXXXXXXXXXX
 * XXXXXXXXXX.........XXXXXXXXXXX
 * XXXXXXXXXXX.......XXXXXXXXXXXX
 * XXXXXXXXXXX.......XXXXXXXXXXXX
 * XXXXXXXXXXX.......XXXXXXXXXXXX
 * XXXXXXXXXXX........XXXXXXXXXXX
 * XXXXXXXXXXX........XXXXXXXXXXX
 * XXXXXXXXXXX........XXXXXXXXXXX
 * XXXXXXXXXXX.........XXXXXXXXXX
 * XXXXXXXXXXX.........XXXXXXXXXX
 * XXXXXXXXXXXX.......XXXXXXXXXXX
 * XXXXXXXXXXXXX......XXXXXXXXXXX
 * XXXXXXXXXXXXX.......XXXXXXXXXX
 * XXXXXXXXXXXXX......XXXXXXXXXXX
 * XXXXXXXXXXXXX.......XXXXXXXXXX
 * XXXXXXXXXXXX........XXXXXXXXXX
 * XXXXXXXXXXX.........XXXXXXXXXX
 * XXXXXXXXXXX..........XXXXXXXXX
 * XXXXXXXXXX...........XXXXXXXXX
 * XXXXXXXXXX..........XXXXXXXXXX
 * XXXXXXXXX............XXXXXXXXX
 * XXXXXXXX.............XXXXXXXXX
 * XXXXXX.X..............XXXXXXXX
 * XXXXXXX................XXXXXXX
 * XXXXXX.................XXXXXXX
 * XXXXXX.................XXXXXXX
 * XXXXXX.................XXXXXXX
 * XXXXXX................XXXXXXXX
 * XXXXXX................XXXXXXXX
 * XXXXXX...............XXXXXXXXX
 * XXXXXX...............XXXXXXXXX
 * XXXXXXX.............XXXXXXXXXX
 * XXXXXX..............XXXXXXXXXX
 * XXXXXX.............XXXXXXXXXXX
 * XXXXXX.............XXXXXXXXXXX
 * XXXXXX............XXXXXXXXXXXX
 * XXXXXX...........XXXXXXXXXXXXX
 * XXX.XXX........XXXXXXXXXXXXXXX
 * XXX.XX.X.....XXXXXXXXXXXXXXXXX
 * XXXXXXXX....XXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
 * \endcode
 *
 * \code
 * MaskExpand(grid,suomi,50):
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ...............XX.............
 * .............XXXXX............
 * ............XXXXXXX...........
 * ............XXXXXXX...........
 * ......XXX...XXXXXXX...........
 * ......XXXX..XXXXXXX...........
 * .....XXXXXXXXXXXXXX...........
 * .....XXXXXXXXXXXXXX...........
 * .....XXXXXXXXXXXXXX...........
 * ......XXXXXXXXXXXXX...........
 * .......XXXXXXXXXXXX...........
 * .......XXXXXXXXXXXXX..........
 * ........XXXXXXXXXXXX..........
 * .........XXXXXXXXXXXX.........
 * .........XXXXXXXXXXXX.........
 * .........XXXXXXXXXXXX.........
 * .........XXXXXXXXXXX..........
 * .........XXXXXXXXXXX..........
 * .........XXXXXXXXXXX..........
 * .........XXXXXXXXXXX..........
 * .........XXXXXXXXXXXX.........
 * .........XXXXXXXXXXXX.........
 * .........XXXXXXXXXXXX.........
 * .........XXXXXXXXXXXXX........
 * .........XXXXXXXXXXXXX........
 * ..........XXXXXXXXXXX.........
 * ..........XXXXXXXXXXX.........
 * ..........XXXXXXXXXXXX........
 * ..........XXXXXXXXXXXX........
 * ..........XXXXXXXXXXXX........
 * .........XXXXXXXXXXXXX........
 * ........XXXXXXXXXXXXXXX.......
 * .......XXXXXXXXXXXXXXXX.......
 * .......XXXXXXXXXXXXXXX........
 * .....XXXXXXXXXXXXXXXXXX.......
 * .....XXXXXXXXXXXXXXXXXXX......
 * ....XXXXXXXXXXXXXXXXXXXXX.....
 * .....XXXXXXXXXXXXXXXXXXXX.....
 * ....XXXXXXXXXXXXXXXXXXXXX.....
 * ....XXXXXXXXXXXXXXXXXXXXX.....
 * ....XXXXXXXXXXXXXXXXXXXX......
 * ....XXXXXXXXXXXXXXXXXXXX......
 * ....XXXXXXXXXXXXXXXXXXXX......
 * ....XXXXXXXXXXXXXXXXXXX.......
 * .....XXXXXXXXXXXXXXXXXX.......
 * .....XXXXXXXXXXXXXXXXX........
 * .....XXXXXXXXXXXXXXXXX........
 * ....XXXXXXXXXXXXXXXXX.........
 * ...XXXXXXXXXXXXXXXXXX.........
 * ..XXXXXXXXXXXXXXXXXX..........
 * .XXXXXXXXXXXXXXXXXXX..........
 * .XXXXXXXXXXXXXXXXXX...........
 * .XXXXXXXXXXXXXXXXXX...........
 * .XXXXXXXXXXXXXXX..............
 * ..XXXXXXXXXXXXX...............
 * ...XX..XXXXXX.................
 * ........XX....................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * \endcode
 *
 * \code
 * MaskShrink(grid,suomi,25):
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ...............X..............
 * ..............XXX.............
 * ..............XX..............
 * ..............XX..............
 * ..............XX..............
 * ..............XX..............
 * ...........X.XXX..............
 * ...........XXXXX..............
 * ...........XXXXXX.............
 * ...........XXXXXXX............
 * ...........XXXXXXX............
 * ...........XXXXXXX............
 * ...........XXXXXXX............
 * ...........XXXXXX.............
 * ............XXXXX.............
 * ............XXXXXX............
 * ...........XXXXXXX............
 * ...........XXXXXXX............
 * ............XXXXXXX...........
 * .............XXXXXX...........
 * .............XXXXXX...........
 * ..............XXXXX...........
 * ..............XXXXX...........
 * ..............XXXX............
 * ..............XXXXX...........
 * ..............XXXXX...........
 * ............XXXXXXX...........
 * ............XXXXXXXX..........
 * ...........XXXXXXXXX..........
 * ...........XXXXXXXXX..........
 * ..........XXXXXXXXXX..........
 * .........XXXXXXXXXXX..........
 * .........XXXXXXXXXXXX.........
 * ........XXXXXXXXXXXXXX........
 * .......XXXXXXXXXXXXXXX........
 * .......XXXXXXXXXXXXXXX........
 * .......XXXXXXXXXXXXXXX........
 * .......XXXXXXXXXXXXXX.........
 * .......XXXXXXXXXXXXXX.........
 * .......XXXXXXXXXXXXX..........
 * .......XXXXXXXXXXXXX..........
 * .......XXXXXXXXXXXX...........
 * .......XXXXXXXXXXXX...........
 * .......XXXXXXXXXXX............
 * .......XXXXXXXXXXX............
 * .......XXXXXXXXXX.............
 * .......XXXXXXX................
 * ........XXXX..................
 * .........X....................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * \endcode
 *
 * \code
 * MaskDistance(grid,suomi,25):
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ...............XX.............
 * ..............XXX.............
 * .............XXXXX............
 * .............XX.XXX...........
 * .......XX....X...XX...........
 * ......XXX....X..XX............
 * ......XXXX.XXX..XX............
 * ......XXXXXXXX..XX............
 * .......XXXXXXX..XX............
 * ........XXX.X...XX............
 * .........XX.....XXX...........
 * .........XX......XX...........
 * ..........X.......XX..........
 * ..........X.......XX..........
 * .........XX.......XX..........
 * ..........X.......X...........
 * ..........X......XX...........
 * ..........XX.....XX...........
 * ..........XX......XX..........
 * ..........X.......XX..........
 * ..........X.......XX..........
 * ..........XX.......XX.........
 * ..........XXX......XX.........
 * ..........XXX......XX.........
 * ...........XXX.....X..........
 * ...........XXX.....XX.........
 * ...........XXX....XXX.........
 * ...........XXX.....XX.........
 * ...........XXX.....XX.........
 * ..........XX.......XX.........
 * ..........XX........XX........
 * .........XX.........XX........
 * ........XXX.........X.........
 * ........XX..........XX........
 * ......XXX...........XXX.......
 * .....XXXX............XX.......
 * .....XXX..............XX......
 * .....XX...............XX......
 * .....XX...............XX......
 * .....XX...............X.......
 * .....XX..............XX.......
 * .....XX..............XX.......
 * .....XX.............XX........
 * ......X.............XX........
 * ......X............XX.........
 * .....XX............XX.........
 * .....XX...........XX..........
 * .....XX...........XX..........
 * .....XX..........XX...........
 * ..XX.XX.......XXXXX...........
 * ..XXXXXX....XXXXXX............
 * ..XXXXXXX.XXXXXX..............
 * ..XXX.XXXXXXXX................
 * ...X...XXXXX..................
 * ........X.....................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * \endcode
 *
 * \code
 * MaskDistance(grid,vesiraja,25):
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ........XX....................
 * ........XXXXX.................
 * ........XXXXX.................
 * ......XXXX.XXX................
 * ......XXX..XXX................
 * ......XX...XXX................
 * ......XX...XXX................
 * ......X....XXX................
 * ......XX..XX..................
 * .....XX...XX..................
 * .....XX..XX...................
 * ....XX..XXX...................
 * ...XXX..XX....................
 * ..XXX.XXX.....................
 * XXXX.XXXX.....................
 * XXX..XXX......................
 * XX...XX.......................
 * X....XX.......................
 * X....XX.......................
 * .....XX.......................
 * .....XX.......................
 * .....XX...............XX......
 * ......X..............XXX......
 * ......X..............XXXX.....
 * .....XX.............XX..XX....
 * .....XX.............XX..XXX...
 * .....XX..............XX..XXX..
 * .....XX..........XX..XX...X...
 * X.XX.XX.......XXXXXX..XX..X...
 * XXXXXXXX....XXXXXXXXXXXXXXX...
 * XXXXXXXXX.XXXXXX..XXXXXXXXX...
 * XXXXX.XXXXXXXX....XXXXXXX.....
 * XX.X...XXXXX.....XXXXXX.......
 * XX......X..XXXXX.XXX..........
 * XX........XXXXXXXXX...........
 * XX.......XXX...XXXX...........
 * X........X....................
 * .........X....................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * \endcode
 *
 * \code
 * NFmiPoint hki(25,60);
 * MaskDistance(grid,hki,100):
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ...........XXX................
 * ..........XXXXX...............
 * .........XXXXXX...............
 * .........XXXXXXX..............
 * .........XXXXXXX..............
 * .........XXXXXXX..............
 * .........XXXXXX...............
 * ..........XXXXX...............
 * ..........XXXX................
 * ............X.................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * ..............................
 * \endcode
 * \htmlonly
 * </font>
 * \endhtmlonly
 */
// ======================================================================

#include "NFmiIndexMaskTools.h"
#include "NFmiArea.h"
#include "NFmiCalculationCondition.h"
#include "NFmiFastQueryInfo.h"
#include "NFmiGlobals.h"
#include "NFmiGrid.h"
#include "NFmiIndexMask.h"
#include "NFmiNearTree.h"
#include "NFmiPoint.h"
#include "NFmiSvgPath.h"
#include "NFmiSvgTools.h"
#include <macgyver/Exception.h>
#include <algorithm>
#include <cmath>
#include <limits>

// Implementation hiding detail functions

namespace
{
//! The factor by which we reduce grid resolution for distance calculations

const double resolution_factor = 1.0 / 4;

// ----------------------------------------------------------------------
/*!
 * \brief Path points in world coordinates with their bounding box
 *
 * The bounding box is used for limiting grid scans to the part of
 * the grid the path may affect.
 */
// ----------------------------------------------------------------------

class PathTree
{
 public:
  void Insert(const NFmiPoint& thePoint)
  {
    itsTree.Insert(thePoint);
    itsXmin = std::min(itsXmin, thePoint.X());
    itsXmax = std::max(itsXmax, thePoint.X());
    itsYmin = std::min(itsYmin, thePoint.Y());
    itsYmax = std::max(itsYmax, thePoint.Y());
  }

  // Not all path points could be projected, the bounding box is not reliable
  void SetIncomplete() { itsComplete = false; }

  bool NearestPoint(NFmiPoint& theClosest, const NFmiPoint& thePoint) const
  {
    return itsTree.NearestPoint(theClosest, thePoint);
  }

  bool NearestPoint(NFmiPoint& theClosest, const NFmiPoint& thePoint, double theRadius) const
  {
    return itsTree.NearestPoint(theClosest, thePoint, theRadius);
  }

  bool HasBoundingBox() const { return itsComplete && itsXmin <= itsXmax && itsYmin <= itsYmax; }
  double Xmin() const { return itsXmin; }
  double Xmax() const { return itsXmax; }
  double Ymin() const { return itsYmin; }
  double Ymax() const { return itsYmax; }

 private:
  NFmiNearTree<NFmiPoint> itsTree;
  bool itsComplete = true;
  double itsXmin = std::numeric_limits<double>::infinity();
  double itsXmax = -std::numeric_limits<double>::infinity();
  double itsYmin = std::numeric_limits<double>::infinity();
  double itsYmax = -std::numeric_limits<double>::infinity();
};

// ----------------------------------------------------------------------
/*!
 * \brief Half open grid index range [i1,i2) x [j1,j2)
 */
// ----------------------------------------------------------------------

struct GridRange
{
  unsigned long i1 = 0;
  unsigned long i2 = 0;
  unsigned long j1 = 0;
  unsigned long j2 = 0;
};

// ----------------------------------------------------------------------
/*!
 * \brief Limit one grid dimension to the given world coordinate range
 *
 * \param theSize The grid size in the dimension
 * \param theOrigin The world coordinate of grid index 0
 * \param theStep The world coordinate step between grid indices
 * \param theMin The minimum world coordinate of interest
 * \param theMax The maximum world coordinate of interest
 * \param theStart The first index to scan
 * \param theEnd One past the last index to scan
 */
// ----------------------------------------------------------------------

void LimitRange(unsigned long theSize,
                double theOrigin,
                double theStep,
                double theMin,
                double theMax,
                unsigned long& theStart,
                unsigned long& theEnd)
{
  // Extra grid cells to cover the finite sampling resolution of the path
  const double extra_cells = 2;

  double lo = (theMin - theOrigin) / theStep;
  double hi = (theMax - theOrigin) / theStep;
  if (lo > hi)
    std::swap(lo, hi);

  lo = std::floor(lo - extra_cells);
  hi = std::ceil(hi + extra_cells);

  if (!std::isfinite(lo) || !std::isfinite(hi))
    return;

  if (hi < 0 || lo > static_cast<double>(theSize - 1))
  {
    theStart = 0;
    theEnd = 0;
    return;
  }

  if (lo > 0)
    theStart = static_cast<unsigned long>(lo);
  if (hi < static_cast<double>(theSize - 1))
    theEnd = static_cast<unsigned long>(hi) + 1;
}

// ----------------------------------------------------------------------
/*!
 * \brief Find the part of the grid within the given distance from the path
 *
 * Grid points are equidistant in world coordinates, hence the bounding
 * box of the path can be converted directly into a grid index range.
 * The full grid is returned if the bounding box is not known.
 *
 * \param theGrid The grid
 * \param theTree The path points
 * \param theMargin The distance in meters
 */
// ----------------------------------------------------------------------

GridRange FindRange(const NFmiGrid& theGrid, const PathTree& theTree, double theMargin)
{
  const unsigned long nx = theGrid.XNumber();
  const unsigned long ny = theGrid.YNumber();

  GridRange range;
  range.i2 = nx;
  range.j2 = ny;

  if (!theTree.HasBoundingBox() || nx < 2 || ny < 2 || !std::isfinite(theMargin))
    return range;

  const NFmiPoint p0 = theGrid.GridToWorldXY(0, 0);
  const NFmiPoint p1 = theGrid.GridToWorldXY(nx - 1, ny - 1);

  const double dx = (p1.X() - p0.X()) / (nx - 1);
  const double dy = (p1.Y() - p0.Y()) / (ny - 1);

  if (!std::isfinite(dx) || !std::isfinite(dy) || dx == 0 || dy == 0)
    return range;

  const double margin = std::max(0.0, theMargin);

  LimitRange(nx, p0.X(), dx, theTree.Xmin() - margin, theTree.Xmax() + margin, range.i1, range.i2);
  LimitRange(ny, p0.Y(), dy, theTree.Ymin() - margin, theTree.Ymax() + margin, range.j1, range.j2);

  if (range.i1 >= range.i2 || range.j1 >= range.j2)
    return {};

  return range;
}

// ----------------------------------------------------------------------
/*!
 * \brief Insert a latlon edge projected to world xy coordinates
 *
 * The insidedness tests treat the path edges as straight lines in latlon space.
 * In most projections such an edge is a curve, so the edge is subdivided in latlon
 * space and each subdivision point is projected separately until the projected
 * pieces are short enough.
 */
// ----------------------------------------------------------------------

void InsertLatLon(PathTree& theTree,
                  const NFmiArea& theArea,
                  const NFmiPoint& theStartLatLon,
                  const NFmiPoint& theEndLatLon,
                  const NFmiPoint& theStartXY,
                  const NFmiPoint& theEndXY,
                  double theResolution,
                  int theDepth)
{
  try
  {
    // The depth limit protects against projection singularities, where the
    // projected pieces would never become short
    const int max_depth = 20;

    if (theResolution <= 0 || theDepth >= max_depth ||
        theStartXY.Distance(theEndXY) <= theResolution)
    {
      if (std::isfinite(theStartXY.X()) && std::isfinite(theStartXY.Y()))
        theTree.Insert(theStartXY);
      else
        theTree.SetIncomplete();
      if (std::isfinite(theEndXY.X()) && std::isfinite(theEndXY.Y()))
        theTree.Insert(theEndXY);
      else
        theTree.SetIncomplete();
      return;
    }

    const NFmiPoint midLatLon((theStartLatLon.X() + theEndLatLon.X()) / 2,
                              (theStartLatLon.Y() + theEndLatLon.Y()) / 2);
    const NFmiPoint midXY = theArea.LatLonToWorldXY(midLatLon);

    InsertLatLon(theTree,
                 theArea,
                 theStartLatLon,
                 midLatLon,
                 theStartXY,
                 midXY,
                 theResolution,
                 theDepth + 1);
    InsertLatLon(
        theTree, theArea, midLatLon, theEndLatLon, midXY, theEndXY, theResolution, theDepth + 1);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Insert a latlon SVG path projected to world xy coordinates
 *
 * Projecting only the vertices of the path would replace the curved images
 * of the edges by straight lines. For large paths or strongly curved
 * projections (e.g. rotated latlon) those may pass far from the real edges,
 * which would break the distance based optimizations of the mask functions.
 */
// ----------------------------------------------------------------------

void Insert(PathTree& theTree,
            const NFmiSvgPath& theLatLonPath,
            const NFmiArea& theArea,
            double theResolution)
{
  try
  {
    if (theLatLonPath.empty())
      return;

    NFmiPoint firstPoint(theLatLonPath.front().itsX, theLatLonPath.front().itsY);
    NFmiPoint lastPoint = firstPoint;

    auto insert_edge = [&](const NFmiPoint& theStart, const NFmiPoint& theEnd)
    {
      InsertLatLon(theTree,
                   theArea,
                   theStart,
                   theEnd,
                   theArea.LatLonToWorldXY(theStart),
                   theArea.LatLonToWorldXY(theEnd),
                   theResolution,
                   0);
    };

    for (const auto& it : theLatLonPath)
    {
      switch (it.itsType)
      {
        case NFmiSvgPath::kElementMoveto:
          lastPoint.Set(it.itsX, it.itsY);
          firstPoint = lastPoint;
          break;
        case NFmiSvgPath::kElementClosePath:
        {
          insert_edge(lastPoint, firstPoint);
          lastPoint = firstPoint;
          break;
        }
        case NFmiSvgPath::kElementLineto:
        {
          NFmiPoint nextPoint(it.itsX, it.itsY);
          insert_edge(lastPoint, nextPoint);
          lastPoint = nextPoint;
          break;
        }
        case NFmiSvgPath::kElementNotValid:
          return;
      }
    }
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

}  // namespace

namespace NFmiIndexMaskTools
{
// ----------------------------------------------------------------------
/*!
 * \brief Return area inside the path
 *
 * If the path is empty, so is the mask.
 *
 * Optimization algorithm:
 * -# Store last calculated insidedness and distance
 * -# If some point is within distance of stored point
 *    -# It must have same insidedness
 * -# Set this as the new last point and calculate as required
 *
 * \param theGrid The grid
 * \param thePath The path (closed)
 * \return The mask for the area inside the path
 */
// ----------------------------------------------------------------------

NFmiIndexMask MaskInside(const NFmiGrid& theGrid, const NFmiSvgPath& thePath)
{
  try
  {
    NFmiIndexMask mask;

    // Handle empty paths
    if (thePath.empty())
      return mask;

    // Establish grid resolution

    const double dx = theGrid.Area()->WorldXYWidth() / (theGrid.XNumber() - 1);
    const double dy = theGrid.Area()->WorldXYHeight() / (theGrid.YNumber() - 1);

    // Fast lookup tree for distance calculations

    PathTree tree;
    Insert(tree, thePath, *theGrid.Area(), FmiMin(dx, dy) * resolution_factor);

    // Optimization

    bool lastPointOn = false;
    NFmiPoint lastPoint;
    double lastDistance = 0.0;
    bool lastInside = false;

    // Non-optimal solution loops through the entire grid

    const unsigned long nx = theGrid.XNumber();
    const unsigned long ny = theGrid.YNumber();

    // Scan only the part of the grid the path can affect
    const GridRange range = FindRange(theGrid, tree, 0);

    for (unsigned long j = range.j1; j < range.j2; j++)
    {
      // The previous evaluated point is not adjacent at the start of a row
      lastPointOn = false;

      for (unsigned long i = range.i1; i < range.i2; i++)
      {
        const unsigned long idx = j * nx + i;

        const NFmiPoint xy = theGrid.GridToWorldXY(i, j);

        bool recalculate = true;

        if (lastPointOn)
        {
          double distance = xy.Distance(lastPoint);
          if (distance < lastDistance)
          {
            recalculate = false;
            if (lastInside)
              mask.insert(idx);
          }
        }

        if (recalculate)
        {
          NFmiPoint nearest;
          tree.NearestPoint(nearest, xy);

          lastPointOn = true;
          lastPoint = xy;
          lastInside = NFmiSvgTools::IsInside(thePath, theGrid.LatLon(idx));
          lastDistance = xy.Distance(nearest);

          if (lastInside)
            mask.insert(idx);
        }
      }
    }
    return mask;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Insert all the grid indices into the mask
 */
// ----------------------------------------------------------------------

namespace
{
void InsertAll(NFmiIndexMask& mask, unsigned long nx, unsigned long ny)
{
  for (unsigned long j = 0; j < ny; j++)
    for (unsigned long i = 0; i < nx; i++)
      mask.insert(j * nx + i);
}
}  // namespace

// ----------------------------------------------------------------------
/*!
 * \brief Return area outside the path
 *
 * If the path is empty, the mask is full
 *
 * Optimization algorithm:
 * -# Store last calculated insidedness and distance
 * -# If some point is within distance of stored point
 *    -# It must have same insidedness
 * -# Set this as the new last point and calculate as required
 *
 * \param theGrid The grid
 * \param thePath The path (closed)
 * \return The mask for the area outside the path
 */
// ----------------------------------------------------------------------

NFmiIndexMask MaskOutside(const NFmiGrid& theGrid, const NFmiSvgPath& thePath)
{
  try
  {
    NFmiIndexMask mask;

    // Establish grid resolution

    const double dx = theGrid.Area()->WorldXYWidth() / (theGrid.XNumber() - 1);
    const double dy = theGrid.Area()->WorldXYHeight() / (theGrid.YNumber() - 1);

    // Fast lookup tree for distance calculations

    PathTree tree;
    Insert(tree, thePath, *theGrid.Area(), FmiMin(dx, dy) * resolution_factor);

    // Optimization

    bool lastPointOn = false;
    NFmiPoint lastPoint;
    double lastDistance = 0;
    bool lastInside = false;

    // Non-optimal solution loops through the entire grid

    const unsigned long nx = theGrid.XNumber();
    const unsigned long ny = theGrid.YNumber();

    // An empty path means everything is outside
    if (thePath.empty())
    {
      InsertAll(mask, nx, ny);
      return mask;
    }

    for (unsigned long j = 0; j < ny; j++)
      for (unsigned long i = 0; i < nx; i++)
      {
        const unsigned long idx = j * nx + i;
        const NFmiPoint p = theGrid.LatLon(idx);

        const NFmiPoint xy = theGrid.GridToWorldXY(i, j);

        bool recalculate = true;

        if (lastPointOn)
        {
          double distance = xy.Distance(lastPoint);
          if (distance < lastDistance)
          {
            recalculate = false;
            if (!lastInside)
              mask.insert(idx);
          }
        }

        if (recalculate)
        {
          NFmiPoint nearest;
          tree.NearestPoint(nearest, xy);

          lastPointOn = true;
          lastPoint = xy;
          lastInside = NFmiSvgTools::IsInside(thePath, p);
          lastDistance = xy.Distance(nearest);

          if (!lastInside)
            mask.insert(idx);
        }
      }
    return mask;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Decide from the previous point whether the distance must be recalculated
 *
 * If the point is known to be within the expanded area it is inserted into the mask.
 */
// ----------------------------------------------------------------------

namespace
{
bool expand_needs_recalculation(NFmiIndexMask& mask,
                                unsigned long idx,
                                double distance,
                                double lastDistance,
                                bool lastInside,
                                double theDistance)
{
  if (lastInside)
  {
    if (distance < lastDistance + theDistance * 1000)
    {
      mask.insert(idx);
      return false;
    }
    return true;
  }
  return (distance >= lastDistance - theDistance * 1000);
}
}  // namespace

// ----------------------------------------------------------------------
/*!
 * \brief Return area inside the path plus surrounding area
 *
 * If the path is empty, so is the mask
 *
 * Optimization algorithm:
 * -# Store last calculated insidedness and distance
 * -# If last point was inside
 *    -# If some point is within distance+expand of stored point
 *       it is also inside
 * -# Else
 *    -# If some point is within distance-expand of stored point
 *       it is also outside
 * -# Upgrade last point when result is unknown
 *
 * \param theGrid The grid
 * \param thePath The path (closed)
 * \param theDistance The maximum allowed distance from the path
 * \return The mask for the area
 */
// ----------------------------------------------------------------------

NFmiIndexMask MaskExpand(const NFmiGrid& theGrid, const NFmiSvgPath& thePath, double theDistance)
{
  try
  {
    if (theDistance == 0)
      return MaskInside(theGrid, thePath);

    if (theDistance < 0)
      return MaskShrink(theGrid, thePath, -theDistance);

    NFmiIndexMask mask;

    // Handle empty paths
    if (thePath.empty())
      return mask;

    // Establish grid resolution

    const double dx = theGrid.Area()->WorldXYWidth() / (theGrid.XNumber() - 1);
    const double dy = theGrid.Area()->WorldXYHeight() / (theGrid.YNumber() - 1);

    // Fast lookup tree for distance calculations

    PathTree tree;
    Insert(tree, thePath, *theGrid.Area(), FmiMin(dx, dy) * resolution_factor);

    // Optimization

    bool lastPointOn = false;
    NFmiPoint lastPoint;
    double lastDistance = 0;
    bool lastInside = false;

    // Non-optimal solution loops through the entire grid

    const unsigned long nx = theGrid.XNumber();
    const unsigned long ny = theGrid.YNumber();

    // Scan only the part of the grid the path can affect
    const GridRange range = FindRange(theGrid, tree, theDistance * 1000);

    for (unsigned long j = range.j1; j < range.j2; j++)
    {
      // The previous evaluated point is not adjacent at the start of a row
      lastPointOn = false;

      for (unsigned long i = range.i1; i < range.i2; i++)
      {
        const unsigned long idx = j * nx + i;

        const NFmiPoint xy = theGrid.GridToWorldXY(i, j);

        bool recalculate = true;

        if (lastPointOn)
          recalculate = expand_needs_recalculation(
              mask, idx, xy.Distance(lastPoint), lastDistance, lastInside, theDistance);

        if (recalculate)
        {
          NFmiPoint nearest;
          tree.NearestPoint(nearest, xy);

          lastPointOn = true;
          lastPoint = xy;
          lastInside = NFmiSvgTools::IsInside(thePath, theGrid.LatLon(idx));
          lastDistance = xy.Distance(nearest);

          if (lastInside || lastDistance <= theDistance * 1000)
            mask.insert(idx);
        }
      }
    }
    return mask;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Return area inside the path minus border areas
 *
 * If the path is empty, so is the mask
 *
 * \param theGrid The grid
 * \param thePath The path (closed)
 * \param theDistance The required distance from the path
 * \return The mask for the area
 */
// ----------------------------------------------------------------------

NFmiIndexMask MaskShrink(const NFmiGrid& theGrid, const NFmiSvgPath& thePath, double theDistance)
{
  try
  {
    if (theDistance == 0)
      return MaskInside(theGrid, thePath);

    if (theDistance < 0)
      return MaskExpand(theGrid, thePath, -theDistance);

    NFmiIndexMask mask;

    // Handle empty paths
    if (thePath.empty())
      return mask;

    // Establish grid resolution

    const double dx = theGrid.Area()->WorldXYWidth() / (theGrid.XNumber() - 1);
    const double dy = theGrid.Area()->WorldXYHeight() / (theGrid.YNumber() - 1);

    // Fast lookup tree for distance calculations

    PathTree tree;
    Insert(tree, thePath, *theGrid.Area(), FmiMin(dx, dy) * resolution_factor);

    // Non-optimal solution loops through the entire grid

    const unsigned long nx = theGrid.XNumber();
    const unsigned long ny = theGrid.YNumber();

    // Scan only the part of the grid the path can affect
    const GridRange range = FindRange(theGrid, tree, 0);

    NFmiPoint nearestPoint;
    NFmiPoint p;
    NFmiPoint xy;
    for (unsigned long j = range.j1; j < range.j2; j++)
    {
      for (unsigned long i = range.i1; i < range.i2; i++)
      {
        const unsigned long idx = j * nx + i;
        p = theGrid.LatLon(idx);
        xy = theGrid.GridToWorldXY(i, j);
        if (NFmiSvgTools::IsInside(thePath, p) &&
            !tree.NearestPoint(nearestPoint, xy, theDistance * 1000))
          mask.insert(idx);
      }
    }
    return mask;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Return area within given distance from path
 *
 * If the path is empty, so is the mask.
 *
 * \param theGrid The grid
 * \param thePath The path (not necessarily closed)
 * \param theDistance The maximum allowed distance from the path
 * \return The mask for the area within the required distance
 */
// ----------------------------------------------------------------------

NFmiIndexMask MaskDistance(const NFmiGrid& theGrid, const NFmiSvgPath& thePath, double theDistance)
{
  try
  {
    NFmiIndexMask mask;

    if (theDistance < 0)
      return mask;

    // Handle empty paths
    if (thePath.empty())
      return mask;

    // Establish grid resolution

    const double dx = theGrid.Area()->WorldXYWidth() / (theGrid.XNumber() - 1);
    const double dy = theGrid.Area()->WorldXYHeight() / (theGrid.YNumber() - 1);

    // Fast lookup tree for distance calculations

    PathTree tree;
    Insert(tree, thePath, *theGrid.Area(), FmiMin(dx, dy) * resolution_factor);

    // Non-optimal solution loops through the entire grid

    const unsigned long nx = theGrid.XNumber();
    const unsigned long ny = theGrid.YNumber();

    // Scan only the part of the grid the path can affect
    const GridRange range = FindRange(theGrid, tree, theDistance * 1000);

    NFmiPoint nearestPoint;
    NFmiPoint xy;
    for (unsigned long j = range.j1; j < range.j2; j++)
    {
      for (unsigned long i = range.i1; i < range.i2; i++)
      {
        const unsigned long idx = j * nx + i;
        xy = theGrid.GridToWorldXY(i, j);
        if (tree.NearestPoint(nearestPoint, xy, theDistance * 1000))
          mask.insert(idx);
      }
    }
    return mask;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Return area within given distance from point
 *
 * \param theGrid The grid
 * \param thePoint The point
 * \param theDistance The maximum allowed distance from the point
 * \return The mask for the area within the required distance
 */
// ----------------------------------------------------------------------

NFmiIndexMask MaskDistance(const NFmiGrid& theGrid, const NFmiPoint& thePoint, double theDistance)
{
  try
  {
    NFmiIndexMask mask;

    if (theDistance < 0)
      return mask;

    NFmiPoint p = theGrid.Area()->LatLonToWorldXY(thePoint);

    // Non-optimal solution loops through the entire grid

    const unsigned long nx = theGrid.XNumber();
    const unsigned long ny = theGrid.YNumber();

    // Scan only the part of the grid within the distance
    PathTree tree;
    tree.Insert(p);
    const GridRange range = FindRange(theGrid, tree, theDistance * 1000);

    NFmiPoint xy;
    for (unsigned long j = range.j1; j < range.j2; j++)
    {
      for (unsigned long i = range.i1; i < range.i2; i++)
      {
        const unsigned long idx = j * nx + i;
        xy = theGrid.GridToWorldXY(i, j);
        if (p.Distance(xy) <= theDistance * 1000)
          mask.insert(idx);
      }
    }
    return mask;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Return areas inside the path plus surrounding areas
 *
 * If the path is empty, so is the mask.
 *
 * \param theGrid The grid
 * \param thePath The path (closed)
 * \param theDistances Vector of maximum allowed distance from the path
 * \return Vector of masks for each distance
 */
// ----------------------------------------------------------------------

std::vector<NFmiIndexMask> MaskExpand(const NFmiGrid& theGrid,
                                      const NFmiSvgPath& thePath,
                                      std::vector<double> theDistances)
{
  try
  {
    std::vector<NFmiIndexMask> masks;
    masks.resize(theDistances.size());

    // Handle special cases
    if (theDistances.empty() || thePath.empty())
      return masks;

    // Establish grid resolution

    const double dx = theGrid.Area()->WorldXYWidth() / (theGrid.XNumber() - 1);
    const double dy = theGrid.Area()->WorldXYHeight() / (theGrid.YNumber() - 1);

    // Fast lookup tree for distance calculations

    PathTree tree;
    Insert(tree, thePath, *theGrid.Area(), FmiMin(dx, dy) * resolution_factor);

    // Non-optimal solution loops through the entire grid

    const unsigned long nx = theGrid.XNumber();
    const unsigned long ny = theGrid.YNumber();

    NFmiPoint nearestPoint;
    NFmiPoint xy;

    for (unsigned long j = 0; j < ny; j++)
    {
      for (unsigned long i = 0; i < nx; i++)
      {
        const unsigned long idx = j * nx + i;

        xy = theGrid.GridToWorldXY(i, j);

        bool isinside = NFmiSvgTools::IsInside(thePath, theGrid.LatLon(idx));
        bool foundnear = tree.NearestPoint(nearestPoint, xy);
        double dist = (!foundnear ? 0.0 : nearestPoint.Distance(xy));

        for (unsigned int k = 0; k < theDistances.size(); k++)
        {
          const double limit = 1000 * theDistances[k];

          if (isinside && limit >= 0)  // inside expand?
            masks[k].insert(idx);
          else if (!isinside && limit < 0)  // outside shrink?
            ;
          else if (limit >= 0 && foundnear && dist <= limit)
            masks[k].insert(idx);
          else if (limit < 0 && foundnear && dist > (-limit))
            masks[k].insert(idx);
        }
      }
    }
    return masks;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Return the mask as a string visualization
 *
 * \param theMask The mask to visualize
 * \param theWidth The width of the mask
 * \param theHeight The height of the mask
 */
// ----------------------------------------------------------------------

std::string MaskString(const NFmiIndexMask& theMask,
                       unsigned long theWidth,
                       unsigned long theHeight)
{
  try
  {
    std::string out;
    for (long j = theHeight - 1; j >= 0; j--)
    {
      for (unsigned long i = 0; i < theWidth; i++)
      {
        const unsigned long idx = j * theWidth + i;
        if (theMask.find(idx) != theMask.end())
          out += 'X';
        else
          out += '.';
      }
      out += '\n';
    }
    return out;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Makes mask to wanted grid from info-grid and calculated by given
 * condition in info's current time, param and level.´The return
 * mask can be in different grid than the source-info grid.
 * If condition return missing-value, mask to the current point is not set.
 *
 * \param theGrid is wanted mask-grid.
 * \param theInfo contains data that is used to calculate the mask (time,param and level are set
 * outside).
 * \param theCondition contains the wanted mask condition e.g. greater than 5 (>5).
 * \return Calculated IndexMask-object.
 */
// ----------------------------------------------------------------------

NFmiIndexMask MaskCondition(const NFmiGrid& theGrid,
                            NFmiFastQueryInfo& theInfo,
                            const NFmiCalculationCondition& theCondition)
{
  try
  {
    NFmiIndexMask mask;

    if (!theInfo.IsGrid())
      return mask;

    const unsigned long nx = theGrid.XNumber();
    const unsigned long ny = theGrid.YNumber();

    NFmiPoint latlon;
    for (unsigned long j = 0; j < ny; j++)
    {
      for (unsigned long i = 0; i < nx; i++)
      {
        const unsigned long idx = j * nx + i;
        latlon = theGrid.GridToLatLon(i, j);
        double value = theInfo.InterpolatedValue(latlon);
        if (theCondition.IsMasked(value))
          mask.insert(idx);
      }
    }
    return mask;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

}  // namespace NFmiIndexMaskTools

// ======================================================================
