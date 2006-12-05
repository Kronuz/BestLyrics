#ifndef SYMBOL_H
#define SYMBOL_H

/****************************************************************************
symbol.h
Implements a symbol table.
****************************************************************************/
#include "bestlyrics.h"

#define M_VALUER(a, b) (((a)?(a)->m_value:NULL)?(a)->m_value:(b))
#define M_VALUE(a) M_VALUER(a, "")

/////////////////////////////////////////////////////////////////////////////
// symbol

class symbol {
public:
	symbol();
	~symbol();

// Attributes
public:
	symbol* m_next;			// next symbol in bucket list
	LPSTR m_name;			// symbol name
	LPSTR m_value;			// value attached to symbol
	size_t m_len;			// actual value length
	int m_temp;				// Is it a temporary symbol?

// Operations
public:
	int create(LPSTR name);
};

/////////////////////////////////////////////////////////////////////////////
// symboltable

#define BUCKET_SIZE 211				// prime number

class symboltable {
public:
	symboltable();
	~symboltable();
	
// Attributes
protected:
	symbol* m_bucket[BUCKET_SIZE+1];		// array of buckets

// Operations
protected:
	DWORD hash(LPSTR name);
public:
	symbol* addsymbol(LPSTR name, LPSTR value);
#ifdef _UNICODE
	symbol* addsymbol(LPSTR name, LPWSTR value);
#endif
	symbol* install(LPSTR name);
	void droptmps();
	symbol* get(LPSTR name);
};

bool istrue(symbol *s);

#endif
