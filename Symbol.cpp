/****************************************************************************
symbol.cpp
Implements a symbol table.
****************************************************************************/
#include <assert.h>
#include <string.h>
#include "symbol.h"

/////////////////////////////////////////////////////////////////////////////
// symbol construction/destruction
bool istrue(symbol *s)
{
	return !(*(M_VALUE(s))=='\0' || !strcmp(M_VALUE(s),"0") || !_stricmp(M_VALUE(s),"off") || !_stricmp(M_VALUE(s),"false"));
}

symbol::symbol()
{
	m_len = 0;
	m_temp = 0;
	m_next = NULL;
	m_name = NULL;
	m_value = NULL;
}

symbol::~symbol()
{
	delete[] m_value;
	delete[] m_name;
}

/////////////////////////////////////////////////////////////////////////////
// symbol commands

int symbol::create(char* name)
{
	if(name == NULL) {
		m_temp=1;
		return 1;
	}
	size_t len = strlen(name);
	m_name = new char[len + 1];
	strcpy(m_name, name);
	return 1;
}

/////////////////////////////////////////////////////////////////////////////
// symboltable construction/destruction

symboltable::symboltable()
{
	for (int i = 0; i <= BUCKET_SIZE; i++) {
		m_bucket[i] = NULL;
	}
}

symboltable::~symboltable()
{
	for (int i = 0; i <= BUCKET_SIZE; i++) {
		symbol* p = m_bucket[i];
		while (p != NULL) {
			symbol* next = p->m_next;
			delete p;
			p = next;
		}
	}
}

/////////////////////////////////////////////////////////////////////////////
// symbol commands

DWORD symboltable::hash(LPSTR name)
{
	DWORD index = 0;

	if(name==NULL) return BUCKET_SIZE; // Is it a temporary symbol?

	while (*name != '\0') {
		index = index << 1 ^ toupper(*name++);
	}
	index %= BUCKET_SIZE;
	return index;
}

symbol* symboltable::get(LPSTR name)
{
	assert(name);

	symbol* p = m_bucket[hash(name)];
	while(p != NULL) {
		if(p->m_name) {
			if(_stricmp(p->m_name, name) == 0) return p;
		}
		p = p->m_next;
	}
	return NULL;
}

// Drops all temporary symbols:
void symboltable::droptmps()
{
	symbol* p = m_bucket[BUCKET_SIZE];
	m_bucket[BUCKET_SIZE] = NULL;
	while(p != NULL) {
		symbol* next = p->m_next;
		delete p;
		p = next;
	}
}

symbol* symboltable::addsymbol(LPSTR name, LPSTR value)
{
	symbol *sym = install(name);
	if(value) {
		delete []sym->m_value;
		sym->m_value = strdup_new(value);
		sym->m_len = strlen(M_VALUE(sym));
	}
	return sym;
}

#ifdef _UNICODE
symbol* symboltable::addsymbol(LPSTR name, LPWSTR value)
{
	symbol *sym = install(name);
	if(value) {
		delete []sym->m_value;
		sym->m_value = tsUNICODEtoUTF8(value);
		sym->m_len = strlen(M_VALUE(sym));
	}
	return sym;
}
#endif
symbol* symboltable::install(LPSTR name)
{
	symbol* p;
	unsigned int index = hash(name);
	for(p = m_bucket[index]; p != NULL; p = p->m_next) {
		if(name) {
			assert(p->m_name);
			if(_stricmp(p->m_name, name) == 0) return p;
		}
	}
	p = new symbol;
	p->create(name);
	p->m_next = m_bucket[index];
	m_bucket[index] = p;
	return p;
}
