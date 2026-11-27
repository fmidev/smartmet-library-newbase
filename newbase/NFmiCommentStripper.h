// ======================================================================
/*!
 * \file NFmiCommentStripper.h
 * \brief Interface of class NFmiCommentStripper
 */
// ======================================================================

#pragma once

#include <set>
#include <string>
#include <vector>

//! Undocumented
class NFmiCommentStripper
{
 public:
  virtual ~NFmiCommentStripper() = default;
  NFmiCommentStripper(bool stripPound = true,
                      bool stripDoubleSlash = true,
                      bool stripSlashAst = true,
                      bool stripSlashAstNested = false,
                      bool stripEndOfLineSpaces = true);

  NFmiCommentStripper(const std::string& theFileName,
                      bool stripPound = false,
                      bool stripDoubleSlash = true,
                      bool stripSlashAst = true,
                      bool stripSlashAstNested = true,
                      bool stripEndOfLineSpaces = true);

  NFmiCommentStripper(const NFmiCommentStripper& theStripper);
  NFmiCommentStripper& operator=(const NFmiCommentStripper&) = default;

  bool ReadFile(const std::string& theFileName);
  bool ReadFileCheckingOptions(const std::string& theFileName,
                               const std::string& theOptionBody,
                               std::set<std::string>& theOptionTexts);
  bool ReadAndStripFile(const std::string& theFileName);
  std::string GetMessage() const { return itsMessage; }
  const std::string& GetString() const { return itsString; }
  void SetString(const std::string& theString) { itsString = theString; }
  virtual bool Strip();
  virtual bool Strip(const std::string& theString);
  bool StripBlocks(const std::string& theBeginDirective = "/*",
                   const std::string& theEndDirective = "*/");
  bool StripDoubleSlashes();  // to endline
  bool StripPounds();         // to endline
  bool StripSubStrings(const std::string& theString);

 private:
  bool CollectAndStripNested(const std::string& theBeginDirective,
                             const std::string& theEndDirective);
  bool StripNested(std::vector<unsigned long> theBeginPositions,
                   std::vector<unsigned long> theEndPositions);
  bool CollectStringPositions(const std::string& theSearchString,
                              std::vector<unsigned long>& theResVector);
  void StripBomMarkersFromStart();
  void StripEndOfLineSpaces();

 protected:
  std::string itsMessage;
  std::string itsString;
  std::string itsFileName;  // for error messages
  bool fStripPound;
  bool fStripNested;
  bool fStripDoubleSlash;
  bool fStripSlashAst;
  // Lines starting with this prefix are not pound comments (for example "#define")
  std::string itsPoundCommentException;
  bool IsPoundCommentException(const std::string& theLine) const;
  bool fStripEndOfLineSpaces = false;  // Marko Lisäsin falgin, koska oli ongelmia joissain
                                       // tapauksissa, jos spacet poistetaan.

};  // class NFmiCommentStripper

// ======================================================================
