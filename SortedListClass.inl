#include "SortedListClass.h"
#include "LinkedNodeClass.h"
#include <iostream>

using namespace std;

// Programmer: Anhad Bhati
// Date: December 7, 2026
//
// Purpose:
// Implements a a sorted doubly-linked list which has functionality to insert
// values and automatically sorting them on insertion, and other functionality
// like removing first and last element, performing deep copy and inserting an
// element at a particular index.

template <class ValueClass>
SortedListClass<ValueClass>::SortedListClass()
{
	head = 0;
	tail = 0;
}

template <class ValueClass>
SortedListClass<ValueClass>::SortedListClass(const SortedListClass &rhs)
{
	// Initialize as empty list
	head = 0;
	tail = 0;

	if (rhs.head != 0)
	{
		LinkedNodeClass<ValueClass> *nodePtr = rhs.head;
		// Keep inserting new nodes with copied values until the end
		while (nodePtr != 0)
		{
			insertValue(nodePtr->getValue());
			nodePtr = nodePtr->getNext();
		}
	}
}

template <class ValueClass>
SortedListClass<ValueClass>::~SortedListClass()
{
	// Clearing empties the list and deletes all dynamically allocated memory
	clear();
}

template <class ValueClass>
SortedListClass<ValueClass> &SortedListClass<ValueClass>::
														 operator=(const SortedListClass &rhs)
{
	// Check if being assigned to itself
	if (this != &rhs)
	{
		// Clear the original list to free memory and reset list first and
		// then perform deep copy
		clear();
		if (rhs.head != 0)
		{
			LinkedNodeClass<ValueClass> *nodePtr = rhs.head;
			while (nodePtr != 0)
			{
				insertValue(nodePtr->getValue());
				nodePtr = nodePtr->getNext();
			}
		}
	}
	return *this;
}

template <class ValueClass>
void SortedListClass<ValueClass>::clear()
{
	// Check if list is non-empty
	if (head != 0)
	{
		LinkedNodeClass<ValueClass> *nodePtr = head;
		while (nodePtr != 0)
		{
			LinkedNodeClass<ValueClass> *deletePtr = nodePtr;

			// Go next with nodePtr and delete the remanining node
			nodePtr = nodePtr->getNext();
			delete deletePtr;
			deletePtr = 0;

			// Update head, and set current node to point to 0
			head = nodePtr;
			if (nodePtr != 0)
			{
				nodePtr->setPreviousPointerToNull();
			}
		}
		tail = 0;
	}
}

template <class ValueClass>
void SortedListClass<ValueClass>::insertValue(const ValueClass &valueToInsert)
{
	// If empty list, insert as the first node
	if (head == 0)
	{
		LinkedNodeClass<ValueClass> *newNode = 
																new LinkedNodeClass<ValueClass>(
																		0, 
																		valueToInsert, 
																		0
																	);
		head = newNode;
		tail = newNode;
	}
	// List has at least one element
	else
	{
		LinkedNodeClass<ValueClass> *nodePtr = head;
		while (nodePtr != 0)
		{
			// If we find a Node with a greater value, insert before it
			if (valueToInsert < nodePtr->getValue())
			{
				LinkedNodeClass<ValueClass> *newNode =
						new LinkedNodeClass<ValueClass>(
								nodePtr->getPrev(),
								valueToInsert,
								nodePtr
							);
				newNode->setBeforeAndAfterPointers();
				// In case insertion happens before  the current first element,
				// update head
				if (nodePtr == head)
				{
					head = newNode;
				}
				nodePtr = 0;
			}
			// If we are at the last node, insert after this node
			else if (nodePtr->getNext() == 0)
			{
				LinkedNodeClass<ValueClass> *newNode =
						new LinkedNodeClass<ValueClass>(
								nodePtr, 
								valueToInsert, 
								0
							);
				newNode->setBeforeAndAfterPointers();
				tail = newNode;
				nodePtr = 0;
			}
			// Not at the last node, and current node does not have a greater
			// value, so we go next
			else
			{
				nodePtr = nodePtr->getNext();
			}
		}
	}
}

template <class ValueClass>
void SortedListClass<ValueClass>::printForward() const
{
	cout << "Forward List Contents Follow:" << endl;
	if (head != 0)
	{
		LinkedNodeClass<ValueClass> *nodePtr = head;
		while (nodePtr != 0)
		{
			cout << "  " << nodePtr->getValue() << endl;
			nodePtr = nodePtr->getNext();
		}
	}
	cout << "End Of List Contents" << endl;
}

template <class ValueClass>
void SortedListClass<ValueClass>::printBackward() const
{
	cout << "Backward List Contents Follow:" << endl;
	if (tail != 0)
	{
		LinkedNodeClass<ValueClass> *nodePtr = tail;
		while (nodePtr != 0)
		{
			cout << "  " << nodePtr->getValue() << endl;
			nodePtr = nodePtr->getPrev();
		}
	}
	cout << "End Of List Contents" << endl;
}

template <class ValueClass>
bool SortedListClass<ValueClass>::removeFront(ValueClass &theVal)
{
	// Check for empty list
	if (head == 0)
	{
		return false;
	}
	else
	{
		LinkedNodeClass<ValueClass> *deletePtr = head;

		head = head->getNext();
		// If the list has > 1 element, update prevous pointer of next element,
		// Otherwise update tail since the last element is being removed
		if (head != 0)
		{
			head->setPreviousPointerToNull();
		}
		else
		{
			tail = 0;
		}

		// Copy value and delete the node
		theVal = deletePtr->getValue();
		delete deletePtr;
		deletePtr = 0;

		return true;
	}
}

template <class ValueClass>
bool SortedListClass<ValueClass>::removeLast(ValueClass &theVal)
{
	// Same logic as removeFront, but we work with tail instead of head
	if (tail == 0)
	{
		return false;
	}
	else
	{
		LinkedNodeClass<ValueClass> *deletePtr = tail;
		tail = tail->getPrev();

		if (tail != 0)
		{
			tail->setNextPointerToNull();
		}
		else
		{
			head = 0;
		}

		theVal = deletePtr->getValue();
		delete deletePtr;
		deletePtr = 0;

		return true;
	}
}

template <class ValueClass>
int SortedListClass<ValueClass>::getNumElems() const
{
	int numElems = 0;
	if (head != 0)
	{
		LinkedNodeClass<ValueClass> *nodePtr = head;
		while (nodePtr != 0)
		{
			numElems++;
			nodePtr = nodePtr->getNext();
		}
	}
	return numElems;
}

template <class ValueClass>
bool SortedListClass<ValueClass>::getElemAtIndex(const int index,
																								 ValueClass &outVal) const
{
	int maxIndex = getNumElems() - 1;
	// Check for bad index or empty list
	if (index < 0 || index > maxIndex || head == 0)
	{
		return false;
	}
	else
	{
		LinkedNodeClass<ValueClass> *nodeAtIndex = head;
		// Since we are already at the first element, we run the loop until
		// i < index and not i <= index to get to the desired node
		for (int i = 0; i < index; i++)
		{
			nodeAtIndex = nodeAtIndex->getNext();
		}
		outVal = nodeAtIndex->getValue();
		return true;
	}
}
