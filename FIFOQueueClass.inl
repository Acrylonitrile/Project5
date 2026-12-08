#include "FIFOQueueClass.h"
#include "LinkedNodeClass.h"
#include <iostream>

using namespace std;

// Programmer: Anhad Bhati
// Date: December 7, 2026
//
// Purpose:
// Implements a FIFO queue data structure, with functionality to enqueue, and
// dequeue items.

template <class ValueClass>
FIFOQueueClass<ValueClass>::FIFOQueueClass() : head(0), tail(0)
{ ; }

template <class ValueClass>
FIFOQueueClass<ValueClass>::~FIFOQueueClass()
{
  // Delete all dynamically allocated memory before destruction
  clear();
}

template <class ValueClass>
void FIFOQueueClass<ValueClass>::enqueue(const ValueClass &newItem)
{
  // If queue is empty, update both head and tail
  if (head == 0)
  {
    LinkedNodeClass<ValueClass> *newNode =
        new LinkedNodeClass<ValueClass>(
            0, newItem, 0);
    head = newNode;
    tail = newNode;
  }
  // For non-empty queue,  update prevPointer of next node
  else
  {
    LinkedNodeClass<ValueClass> *newNode =
        new LinkedNodeClass<ValueClass>(
            0, newItem, head);
    head = newNode;
    newNode->setBeforeAndAfterPointers();
  }
}

template <class ValueClass>
bool FIFOQueueClass<ValueClass>::dequeue(ValueClass &outItem)
{
  if (tail == 0)
  {
    return false;
  }
  else
  {
    LinkedNodeClass<ValueClass> *deleteNode = tail;
    tail = tail->getPrev();
    // If dequeing last element, head is set to 0
    if (tail != 0)
    {
      tail->setNextPointerToNull();
    }
    else
    {
      head = 0;
    }

    outItem = deleteNode->getValue();
    delete deleteNode;
    deleteNode = 0;

    return true;
  }
}

template <class ValueClass>
void FIFOQueueClass<ValueClass>::print() const
{
  if (tail != 0)
  {
    LinkedNodeClass<ValueClass> *nodePtr = tail;
    while (nodePtr != 0)
    {
      cout << nodePtr->getValue() << " ";
      nodePtr = nodePtr->getPrev();
    }
  }
  cout << endl;
}

template <class ValueClass>
int FIFOQueueClass<ValueClass>::getNumElems() const
{
  int numElems = 0;
  if (tail != 0)
  {
    LinkedNodeClass<ValueClass> *nodePtr = tail;
    while (nodePtr != 0)
    {
      numElems++;
      nodePtr = nodePtr->getPrev();
    }
  }
  return numElems;
}

template <class ValueClass>
void FIFOQueueClass<ValueClass>::clear()
{
  ValueClass tempValue;
  // Keep dequeuing until all elements are deleted
  while (dequeue(tempValue))
  { ; }
}