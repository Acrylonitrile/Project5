#include "LinkedNodeClass.h"

// Programmer: Anhad Bhati
// Date: December 7, 2026
//
// Purpose:
// This is the implementation of a single doubly-linked node used in the 2
// data structures implemented.

template <class ValueClass>
LinkedNodeClass<ValueClass>::LinkedNodeClass(LinkedNodeClass *inPrev, 
                                             const ValueClass &inVal,
                                             LinkedNodeClass *inNext): 
                                             prevNode(inPrev), 
                                             nodeVal(inVal),
                                             nextNode(inNext)

{ ; }

template <class ValueClass>
ValueClass LinkedNodeClass<ValueClass>::getValue() const
{
  return nodeVal;
}

template <class ValueClass>
LinkedNodeClass<ValueClass> *LinkedNodeClass<ValueClass>::getNext() const
{
  return nextNode;
}

template <class ValueClass>
LinkedNodeClass<ValueClass> *LinkedNodeClass<ValueClass>::getPrev() const
{
  return prevNode;
}

template <class ValueClass>
void LinkedNodeClass<ValueClass>::setNextPointerToNull()
{
  nextNode = 0;
}

template <class ValueClass>
void LinkedNodeClass<ValueClass>::setPreviousPointerToNull()
{
  prevNode = 0;
}

template <class ValueClass>
void LinkedNodeClass<ValueClass>::setBeforeAndAfterPointers()
{
  // Update node pointers only if adjescent nodes exist
  if (prevNode != 0)
  {
    prevNode->nextNode = this;
  }

  if (nextNode != 0)
  {
    nextNode->prevNode = this;
  }
}