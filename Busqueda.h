#ifndef BUSQUEDA_H
#define BUSQUEDA_H

/****************************************************************************
busqueda.h
Implements a searching and replacing pseudostack.
****************************************************************************/
#include "bestlyrics.h"
#include "symbol.h"

#define MAX_MATCHES 8192

/////////////////////////////////////////////////////////////////////////////
// elemento

class elemento {
public:
	elemento(char *string);
	~elemento();

// Attributes
public:
	elemento* m_prev;					// previous element in the stack
	elemento* m_next;					// next element in the stack
	size_t m_len;						// actual element length
	char *m_string;						// element content
	char *m_position[MAX_MATCHES+1];	// position on the target string
};

/////////////////////////////////////////////////////////////////////////////
// busca

class busca {
public:
	busca();
	~busca();
	
// Attributes
protected:
	elemento *m_init;		// initial element on the pseudostack
	elemento *m_cola;		// initial element on the pseudostack
	elemento *m_top;		// top of the stack
	int m_cycles;			// number of successful loops by advance()
	symboltable *m_symboltable;	// current working symbol table
	char *m_target;			// string containing the target
	char *m_source;			// string containing the target

// Operations
public:
	int push(char *string);	// adds a new element on the real top of the pseudostack
	void restore(char *target);	// destroys current info and starts over
	elemento* getlast();
	elemento* top();			// returns the topmost element of the stack
	int advance(char *target);	// advances the pseudostack stack position (as in pop, without really poping)
	symbol* fillsymb(int oc);		// fills the symbol table with values according to the stack
	symbol* replace(int oc);		// fills the symbol table and generates a new string with replaced values
	int istop();
	int cycles() { return m_cycles; };
	void reset(symboltable *table, char *target, char *source);
};

#endif