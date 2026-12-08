#ifndef LINKEDNODECLASS_H
#define LINKEDNODECLASS_H

// Programmer: Anhad Bhati
// Date: December 7, 2026
//
// Purpose:
// This is the implementation of a single doubly-linked node used in the 2
// data structures implemented.

template <class ValueClass>
class LinkedNodeClass
{
private:
	// Will point to the node that comes before this node in the data
	// structure. Will be NULL if this is the first node.
	LinkedNodeClass *prevNode;
	// The value contained within this node.
	ValueClass nodeVal;
	// Will point to the node that comes after this node in the data
	//  structure. Will be NULL if this is the last node.
	LinkedNodeClass *nextNode;

public:
	// The ONLY constructor for the linked node class - it takes in the
	// newly created node's previous pointer, value, and next pointer,
	// and assigns them.
	LinkedNodeClass(LinkedNodeClass *inPrev,
									const ValueClass &inVal,
									LinkedNodeClass *inNext);
	// Returns the value stored within this node.
	ValueClass getValue() const;
	// Returns the address of the node that follows this node.
	LinkedNodeClass *getNext() const;
	// Returns the address of the node that comes before this node.
	LinkedNodeClass *getPrev() const;
	// Sets the object’s next node pointer to NULL.
	void setNextPointerToNull();
	// Sets the object's previous node pointer to NULL.
	void setPreviousPointerToNull();
	// Sets the previous/next pointers of the adjescent nodes to point to
	// this node
	void setBeforeAndAfterPointers();
};

#include "LinkedNodeClass.inl"

#endif