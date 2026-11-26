// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiVoidPtrList
 */
// ======================================================================

#include "NFmiVoidPtrList.h"
#include <regression/tframe.h>
#include <iostream>
#include <string>

//! Protection against conflicts with global functions
namespace NFmiVoidPtrListTest
{
//! The integers the list points to as a string
std::string contents(NFmiVoidPtrList& theList)
{
  std::string ret;
  NFmiVoidPtrIterator it(theList);
  void* item = nullptr;
  while (it.Next(item))
    ret += std::to_string(*static_cast<int*>(item));
  return ret;
}

//! The list item pointing to the given integer
NFmiVoidPtrData* find(NFmiVoidPtrList& theList, int* theValue)
{
  NFmiVoidPtrIterator it(theList);
  NFmiVoidPtrData* data = nullptr;
  while (it.NextPtr(data))
    if (data->GetVoidPtr() == theValue)
      return data;
  return nullptr;
}

// ----------------------------------------------------------------------
/*!
 * \brief Removing the item added last left the list pointing at the deleted item
 */
// ----------------------------------------------------------------------

void remove()
{
  int values[] = {1, 2, 3, 4, 5};

  {
    NFmiVoidPtrList list;
    list.Add(&values[0]);
    list.Add(&values[1]);
    list.Add(&values[2]);
    if (contents(list) != "123")
      TEST_FAILED("The list should be 123, not " + contents(list));

    // The last item is the current item of the list
    list.Remove(find(list, &values[2]));
    if (contents(list) != "12" || list.NumberOfItems() != 2)
      TEST_FAILED("The list should be 12 after removing 3, not " + contents(list));
    list.Add(&values[3]);
    if (contents(list) != "124" || list.NumberOfItems() != 3)
      TEST_FAILED("The list should be 124 after adding 4, not " + contents(list));

    // Now the item before the current one
    list.Remove(find(list, &values[1]));
    list.AddBefore(&values[4]);
    if (contents(list) != "154" || list.NumberOfItems() != 3)
      TEST_FAILED("The list should be 154 after replacing 2 by 5, not " + contents(list));
  }

  // The first item, when it is the one before the current item
  {
    NFmiVoidPtrList list;
    list.Add(&values[0]);
    list.Add(&values[1]);
    list.Remove(find(list, &values[0]));
    list.AddBefore(&values[4]);
    if (contents(list) != "52" || list.NumberOfItems() != 2)
      TEST_FAILED("The list should be 52 after replacing 1 by 5, not " + contents(list));
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Clear left the list pointing at a deleted item
 */
// ----------------------------------------------------------------------

void clear()
{
  int values[] = {1, 2, 3, 4};

  NFmiVoidPtrList list;
  list.Add(&values[0]);
  list.Add(&values[1]);
  list.Clear();
  if (contents(list) != "" || list.NumberOfItems() != 0)
    TEST_FAILED("The list should be empty after Clear, not " + contents(list));

  list.AddBefore(&values[2]);
  list.AddBefore(&values[3]);
  if (contents(list) != "43" || list.NumberOfItems() != 2)
    TEST_FAILED("The list should be 43 after adding 3 and then 4 before it, not " +
                contents(list));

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
    TEST(remove);
    TEST(clear);
  }
};

}  // namespace NFmiVoidPtrListTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiVoidPtrList tester" << endl << "======================" << endl;
  NFmiVoidPtrListTest::tests t;
  return t.run();
}

// ======================================================================
