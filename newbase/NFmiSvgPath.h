// ======================================================================
/*!
 * \file
 * \brief Interface of class NFmiSvgPath
 */
// ======================================================================

#pragma once

#include <atomic>
#include <iosfwd>
#include <utility>
#include <vector>

class NFmiPoint;

class NFmiSvgPath
{
 public:
  NFmiSvgPath();

  // The bounding box is not copied but calculated again when needed, since the path
  // copied from may be calculating its own in another thread at the very moment.
  NFmiSvgPath(const NFmiSvgPath& theOther) : itsData(theOther.itsData) {}
  NFmiSvgPath(NFmiSvgPath&& theOther) noexcept : itsData(std::move(theOther.itsData))
  {
    theOther.itsBBoxValid = false;
  }
  NFmiSvgPath& operator=(const NFmiSvgPath& theOther)
  {
    if (this != &theOther)
    {
      itsBBoxValid = false;
      itsData = theOther.itsData;
    }
    return *this;
  }
  NFmiSvgPath& operator=(NFmiSvgPath&& theOther) noexcept
  {
    if (this != &theOther)
    {
      itsBBoxValid = false;
      itsData = std::move(theOther.itsData);
      theOther.itsBBoxValid = false;
    }
    return *this;
  }
  ~NFmiSvgPath() = default;

  //! Undocumented
  enum ElementType
  {
    kElementNotValid = 0,  //!< virhetilanteisiin
    kElementMoveto,        //!< "M" moveto absoluuttinen
    kElementLineto,        //!< "L" lineto absoluuttinen
    kElementClosePath      //!< "Z" close path
  };

  struct Element
  {
    Element(ElementType theType, double theX = 0, double theY = 0)
        : itsType(theType), itsX(theX), itsY(theY)
    {
    }
    ElementType itsType;
    double itsX;
    double itsY;

   private:
    Element() = delete;
  };

  using value_type = Element;
  using const_reference = const value_type&;
  using reference = value_type&;
  using storage_type = std::vector<value_type>;
  using size_type = storage_type::size_type;
  using difference_type = storage_type::difference_type;
  using const_iterator = storage_type::const_iterator;
  using iterator = storage_type::iterator;

  size_type size() const;
  bool empty() const;
  void clear();

  void push_back(const Element& theElement);

  //@{ \name Kirjoitus- ja luku-operaatiot
  std::ostream& Write(std::ostream& file) const;
  std::istream& Read(std::istream& file);
  //@}

  const_iterator begin() const;
  const_iterator end() const;
  iterator begin();
  iterator end();

  const_reference front() const;
  const_reference back() const;

  bool IsInside(const NFmiPoint& thePoint) const;
  storage_type& GetData() { return itsData; }

 private:
  void UpdateBoundingBox() const;

  storage_type itsData;

  // Hidden bounding box information for faster isInside implementation. The box is
  // calculated by the first IsInside call, and several threads may be calling it for the
  // same path at the same time: the limits are set with a mutex locked before the flag is
  // set, and are not changed while the flag is set.
  mutable std::atomic<bool> itsBBoxValid{false};
  mutable double itsMinX = 0;
  mutable double itsMinY = 0;
  mutable double itsMaxX = 0;
  mutable double itsMaxY = 0;

};  // class NFmiSvgPath

// ----------------------------------------------------------------------
/*!
 * \brief begin metodi
 */
// ----------------------------------------------------------------------

inline NFmiSvgPath::const_iterator NFmiSvgPath::begin() const
{
  return itsData.begin();
}
// ----------------------------------------------------------------------
/*!
 * \brief begin metodi
 */
// ----------------------------------------------------------------------

inline NFmiSvgPath::iterator NFmiSvgPath::begin()
{
  itsBBoxValid = false;
  return itsData.begin();
}

// ----------------------------------------------------------------------
/*!
 * \brief end metodi
 */
// ----------------------------------------------------------------------

inline NFmiSvgPath::const_iterator NFmiSvgPath::end() const
{
  return itsData.end();
}
// ----------------------------------------------------------------------
/*!
 * \brief end metodi
 */
// ----------------------------------------------------------------------

inline NFmiSvgPath::iterator NFmiSvgPath::end()
{
  itsBBoxValid = false;
  return itsData.end();
}

// ----------------------------------------------------------------------
/*!
 * \brief Palauttaa ensimmäisen elementin
 */
// ----------------------------------------------------------------------

inline NFmiSvgPath::const_reference NFmiSvgPath::front() const
{
  return itsData.front();
}
// ----------------------------------------------------------------------
/*!
 * \brief Palauttaa viimeisen elementin
 */
// ----------------------------------------------------------------------

inline NFmiSvgPath::const_reference NFmiSvgPath::back() const
{
  return itsData.back();
}
// ----------------------------------------------------------------------
/*!
 * Global operator>> overload for NFmiSvgPath class
 *
 * \param os The output stream to write to
 * \param item The object to write out
 * \return The output stream written to
 */
// ----------------------------------------------------------------------

inline std::ostream& operator<<(std::ostream& os, const NFmiSvgPath& item)
{
  return item.Write(os);
}

// ----------------------------------------------------------------------
/*!
 * Global operator<< overload for NFmiSvgPath class
 *
 * \param is The input stream to read from
 * \param item The object into which to read the new contents
 * \return The input stream read from
 */
// ----------------------------------------------------------------------

inline std::istream& operator>>(std::istream& is, NFmiSvgPath& item)
{
  return item.Read(is);
}

// ======================================================================
