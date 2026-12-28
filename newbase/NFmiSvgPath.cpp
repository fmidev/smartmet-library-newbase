// ======================================================================
/*!
 * \file NFmiSvgPath.cpp
 * \brief Implementation of class NFmiSvgPath
 */
// ======================================================================
/*!
 * \class NFmiSvgPath
 *
 * \brief Yksinkertaistetti SVG polku ilman käyriä polkuelementtejä.
 *
 *  Lukee ja kirjoittaa SVG-formaatilla talletetun polku-tiedot.
 *
 * Huom! Ainoat sallitut elementit ovat absoluuttinen moveto ja lineto
 * sekä closepath. Relatiiviset moveto ja lineto käskyt muutetaan
 * luettaessa absoluuttisiksi. Bezier-elementtejä ei tueta ollenkaan.
 */
// ======================================================================

#include "NFmiSvgPath.h"
#include "NFmiGlobals.h"
#include "NFmiPoint.h"
#include <macgyver/Exception.h>
#include <cctype>
#include <mutex>
#include <sstream>
#include <string>

using namespace std;

// ----------------------------------------------------------------------
//				LOCAL HIDDEN FUNCTIONS
// ----------------------------------------------------------------------

namespace
{
// ----------------------------------------------------------------------
/*!
 *  syö spacet pois streamista ja palauttaa true:n jos ei olla lopussa
 *
 * \param theInput The input stream
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool EatWhiteSpaces(istream& theInput)
{
  try
  {
    char ch = '\0';
    for (bool more = true; more; more = isspace(ch))
    {
      ch = static_cast<char>(theInput.get());
    }
    if (theInput.fail())
      return false;  // jos stremin lopussa, epäonnistuu
    theInput.unget();
    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Muunna SVG elementti merkiksi
 *
 * \param theType Elementtityyppi
 * \return Merkki, tai '?'
 */
// ----------------------------------------------------------------------

char SvgElementToChar(NFmiSvgPath::ElementType theType)
{
  try
  {
    switch (theType)
    {
      case NFmiSvgPath::kElementMoveto:
        return 'M';
      case NFmiSvgPath::kElementLineto:
        return 'L';
      case NFmiSvgPath::kElementClosePath:
        return 'Z';
      default:
        return '?';
    }
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Testaa onko kirjain SVG elementin käsky
 *
 * \param theChar Testattava kirjain
 * \return Elementtityyppi, mahdollisesti kElementNotValid
 */
// ----------------------------------------------------------------------

NFmiSvgPath::ElementType CharToSvgElement(char theChar)
{
  try
  {
    switch (theChar)
    {
      case 'M':
      case 'm':
        return NFmiSvgPath::kElementMoveto;
      case 'L':
      case 'l':
        return NFmiSvgPath::kElementLineto;
      case 'Z':
      case 'z':
        return NFmiSvgPath::kElementClosePath;
      default:
        return NFmiSvgPath::kElementNotValid;
    }
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Testaa onko kirjain suhteellinen SVG elementin käsky
 *
 * \param theChar Testattava kirjain
 * \return True, jos kirjain viittaa suhteelliseen käskyyn
 */
// ----------------------------------------------------------------------

bool IsRelativeSvgElement(char theChar)
{
  return (theChar >= 'a' && theChar <= 'z');
}

// ----------------------------------------------------------------------
/*!
 *  Irroittaa streamista aina stringin, joka on seuraavan ""-blokin sisällä.
 *
 * \param theInput Undocumented
 * \param thePolygonDataStr Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool GetPolygonStringFromStream(istream& theInput, string& thePolygonDataStr)
{
  try
  {
    char ch = '\0';
    // luetaan streamia kunnes loppuu tai tulee "-merkki
    while (theInput.get(ch) && ch != '\"')
    {
    }

    // luetaan streamia kunnes loppuu tai tulee "-merkki ja
    // lisätään merkit stringiin
    for (bool more = true; more; more = (!theInput.fail()) && ch != '\"')
    {
      theInput.get(ch);
      if ((!theInput.fail()) && ch != '\"')
        thePolygonDataStr += ch;
      else if ((!theInput.fail()) && ch == '\"')
        return true;  // saatiin "" -blokin välistä merkit kunnialla talteen, palautetaan true
    }  // tupla tarkistus fail-bittiin (tämä on turha
                                                 // periaateessa koska loopissa on tarkistus)
    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Read a coordinate pair optionally separated by a comma
 *
 * \return False if the reading failed
 */
// ----------------------------------------------------------------------

bool ReadSvgCoordinates(stringstream& strStream, double& x, double& y)
{
  strStream >> x;
  if (strStream.fail())
    return false;

  if (!EatWhiteSpaces(strStream))
    return false;

  if (strStream.peek() == ',')
    strStream.get();
  strStream >> y;
  return !strStream.fail();
}

// ----------------------------------------------------------------------
/*!
 *  Käytetään SVG-formaattia talletuksessa.
 *  Bezieriereitä ja ympyröitä ei ole toteutettu.
 *  Polygonin tiedosto formaatti on seuraava:
 *
 * \code
 *  "
 *  type1 type1data1 type1data2 jne.
 *  type2 type2data1 type2data2 jne.
 *  type3 type3data1 type3data2 jne.
 *  jne.
 *  "
 * \endcode
 *  Tämä on esim. simppelin polygonin yhteydessä seuraava (0,0 10,10 laatikko):
 * \code
 *  "
 *  M 0 0
 *  L 0 10
 *  L 10 10
 *  L 10 0
 *  L 0 0
 *  "
 * \endcode
 *  eli vaikka yhdellä rivillä:
 * \code
 *  "M 0 0 L 0 10 L 10 10 L 10 0 L 0 0"
 * \endcode
 *
 * Huom! Closepath käskyn loppukoordinaatiksi tallennetaan
 * se koordinaatti, mihin closepath siirtyy.
 *
 * \param thePath The path into which the data is appended
 * \param theSvgPathString The path to parse
 * \return True, if everything parsed fine
 */
// ----------------------------------------------------------------------

bool ExtractSvgPath(NFmiSvgPath& thePath, const string& theSvgPathString)
{
  try
  {
    stringstream strStream(theSvgPathString);
    char elementTypeChar = '\0';
    double x = 0;
    double y = 0;
    NFmiSvgPath::ElementType eType = NFmiSvgPath::kElementNotValid;

    double firstX = 0;
    double firstY = 0;
    double lastX = 0;
    double lastY = 0;

    bool isRelative = false;
    for (bool more = true; more; more = !strStream.fail())
    {
      if (!EatWhiteSpaces(strStream))
        break;

      // katsotaan peek:illa ensin onko merkki, koska käskyt
      // voivat olla yhdessä 1. koordinaatin kanssa.

      elementTypeChar = static_cast<char>(strStream.peek());

      // Jos löytyy merkki, saadaan uusi käsky, muuten vanha
      // käsky jää voimaan ja luetaan vain koordinaatteja.
      // Kuitenkin jos vanha käsky oli moveto, muutetaan
      // se automaattisesti lineto käskyksi.

      if (isalpha(elementTypeChar))
      {
        strStream.get(elementTypeChar);
        eType = CharToSvgElement(elementTypeChar);
        isRelative = IsRelativeSvgElement(elementTypeChar);
      }
      else if (elementTypeChar == ',')
      {
        strStream.get();
        continue;
      }
      else if (eType == NFmiSvgPath::kElementMoveto)
        eType = NFmiSvgPath::kElementLineto;

      // Tarkistetaan luvun onnistuminen

      if (strStream.fail())
        return false;

      switch (eType)
      {
        case NFmiSvgPath::kElementMoveto:
        case NFmiSvgPath::kElementLineto:
        {
          if (!ReadSvgCoordinates(strStream, x, y))
            return false;

          if (isRelative)
          {
            lastX += x;
            lastY += y;
          }
          else
          {
            lastX = x;
            lastY = y;
          }
          thePath.push_back(NFmiSvgPath::Element(eType, lastX, lastY));

          if (eType == NFmiSvgPath::kElementMoveto)
          {
            firstX = lastX;
            firstY = lastY;
          }

          break;
        }
        case NFmiSvgPath::kElementClosePath:
        {
          lastX = firstX;
          lastY = firstY;
          thePath.push_back(NFmiSvgPath::Element(eType, lastX, lastY));
          break;
        }
        case NFmiSvgPath::kElementNotValid:
          return false;
      }
    }
    return (!strStream.fail());
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

}  // namespace

// ----------------------------------------------------------------------
//			CLASS METHODS
// ----------------------------------------------------------------------

// ----------------------------------------------------------------------
/*!
 * \brief Konstruktori
 */
// ----------------------------------------------------------------------

NFmiSvgPath::NFmiSvgPath() = default;

// ----------------------------------------------------------------------
/*!
 * \brief Palauta polun koko
 *
 * \return Polun koko
 */
// ----------------------------------------------------------------------

NFmiSvgPath::size_type NFmiSvgPath::size() const
{
  try
  {
    return itsData.size();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Testaa onko polku tyhjä
 *
 * \return True jos polku on tyhjä
 */
// ----------------------------------------------------------------------

bool NFmiSvgPath::empty() const
{
  try
  {
    return itsData.empty();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Tyhjennä polku
 */
// ----------------------------------------------------------------------

void NFmiSvgPath::clear()
{
  try
  {
    itsBBoxValid = false;
    itsData.clear();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Lisää uusi polkuelementti polkuun
 *
 * \param theElement Lisättävä elementti
 */
// ----------------------------------------------------------------------

void NFmiSvgPath::push_back(const Element& theElement)
{
  try
  {
    itsBBoxValid = false;
    itsData.push_back(theElement);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Write tekee aina talletuksen 'siistiin' muotoon, joten
 * alkuperäinen tiedostosta luettu voi muuttua kun se kirjoitetaan
 * takaisin tiedostoon. Lisäksi muutoksia tulee koska relatiiviset
 * siirtymät on muutettu absoluuttisiin paikkoihin.
 *
 * \param file The output stream to write to
 * \return The output stream written to
 */
// ----------------------------------------------------------------------

std::ostream& NFmiSvgPath::Write(std::ostream& file) const
{
  try
  {
    if (!itsData.empty())
    {
      file << '"';
      for (auto it = begin(); it != end(); ++it)
      {
        if (it != begin())
          file << ' ';

        file << SvgElementToChar(it->itsType);

        if (it->itsType != kElementClosePath)
          file << ' ' << it->itsX << ' ' << it->itsY;
      }
      file << '"';
    }
    return file;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 *  Luku on jaettu kahteen osaan. Ensin luetaan inputista stringin pätkä
 *  joka on 1. ""-blokin sisällä oleva merkkijono. Tuosta merkkijonosta
 *  tulkitaan sitten polku. Joten tiedostossa voi olla kommentteja ja
 *  muuta roskaa ilman että tulee ongelmia.
 *
 * \param file The input stream to read from
 * \return The input stream read from
 */
// ----------------------------------------------------------------------

std::istream& NFmiSvgPath::Read(std::istream& file)
{
  try
  {
    itsBBoxValid = false;

    if (file)
    {
      clear();  // Pitääkö tyhjentää olemassa oleva polku ennen lukua?!?! Nyt tyhjenee.
      string polygonDataStr;
      if (GetPolygonStringFromStream(file, polygonDataStr))
        ExtractSvgPath(*this, polygonDataStr);
    }
    return file;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Calculate the bounding box of the path
 */
// ----------------------------------------------------------------------

void NFmiSvgPath::UpdateBoundingBox() const
{
  // One mutex for all paths: the box is calculated only once for each path
  static std::mutex mutex;
  std::lock_guard<std::mutex> lock(mutex);

  if (itsBBoxValid)
    return;  // another thread was faster

  bool valid = false;
  double minx = 0;
  double miny = 0;
  double maxx = 0;
  double maxy = 0;

  for (const auto& it : itsData)
  {
    switch (it.itsType)
    {
      case kElementNotValid:
      case kElementClosePath:
        break;
      case kElementMoveto:
      case kElementLineto:
      {
        if (!valid)
        {
          minx = maxx = it.itsX;
          miny = maxy = it.itsY;
          valid = true;
        }
        else
        {
          minx = FmiMin(minx, it.itsX);
          miny = FmiMin(miny, it.itsY);
          maxx = FmiMax(maxx, it.itsX);
          maxy = FmiMax(maxy, it.itsY);
        }
      }
    }
  }

  if (!valid)
    return;

  // The flag is set last: the threads which see it set must see the final limits

  itsMinX = minx;
  itsMinY = miny;
  itsMaxX = maxx;
  itsMaxY = maxy;
  itsBBoxValid = true;
}

// ----------------------------------------------------------------------
/*!
 * \brief Testaa onko annettu piste polun sisällä
 *
 *  Perus Isinside algoritmi on haettu osoitteesta
 *  http://astronomy.swin.edu.au/~pbourke/geometry/insidepoly/ kohdasta
 *  Solution 1 (2D). Ratkaisua on muutettu hieman, koska alkuperäinen ei
 *  hanskannut kaikkea kunnolla.
 *
 * \param thePath Polku
 * \param thePoint Testattava piste
 * \return True, jos piste on polun sisällä
 */
// ----------------------------------------------------------------------

bool NFmiSvgPath::IsInside(const NFmiPoint& thePoint) const
{
  try
  {
    if (empty())
      return false;

    // lyhyt nimi koodin luettavuuden kannalta
    const NFmiPoint& p = thePoint;

    // Ensin pitää varmistaa, että bounding box on ajan tasalla

    if (!itsBBoxValid)
      UpdateBoundingBox();

    // Käytetään bounding boksia hyväksi

    if (itsBBoxValid)
    {
      if (p.X() < itsMinX || p.X() > itsMaxX || p.Y() < itsMinY || p.Y() > itsMaxY)
        return false;
    }

    // Joudutaan laskemaan suoraan

    auto firstPoint = begin();
    auto p1 = begin();
    auto p2 = begin();

    int counter = 0;

    // hypätään ensimmäisen käskyn yli, se on aina moveto
    auto it = begin();
    for (++it; it != end(); ++it)
    {
      p2 = it;
      if (p2->itsType == NFmiSvgPath::kElementMoveto)
        firstPoint = p2;
      else
      {
        if (p2->itsType == NFmiSvgPath::kElementClosePath)
          p2 = firstPoint;
        if (p.Y() > FmiMin(p1->itsY, p2->itsY) && p.Y() <= FmiMax(p1->itsY, p2->itsY) &&
            p.X() <= FmiMax(p1->itsX, p2->itsX) && p1->itsY != p2->itsY)
        {
          const double xinters =
              ((p.Y() - p1->itsY) * (p2->itsX - p1->itsX) / (p2->itsY - p1->itsY) + p1->itsX);
          if (p1->itsX == p2->itsX || p.X() <= xinters)
            counter++;
        }
      }
      p1 = p2;
    }

    return (counter % 2 != 0);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ======================================================================
