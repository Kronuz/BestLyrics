/****************************************************************************
busqueda.cpp
Implements a searching and replacing pseudostack.
****************************************************************************/
#include "busqueda.h"
#include <assert.h>
   
/////////////////////////////////////////////////////////////////////////////
// elemento construction/destruction

elemento::elemento(char *string)
{
	m_next = NULL;
	m_prev = NULL;
	for (int i = 0; i < MAX_MATCHES; i++) {
		m_position[i] = NULL;
	}
	m_string = strdup_new(string);
	if(*m_string=='#' || *m_string=='*') m_len=0;
	else m_len = strlen(m_string);
}
elemento::~elemento()
{
	delete[] m_string;
}

/////////////////////////////////////////////////////////////////////////////
// symboltable construction/destruction

busca::busca()
{
	m_init = NULL;
	m_top = NULL;
	m_cola = NULL;
	m_cycles = 0;
	m_symboltable = NULL;
	m_target = NULL;
	m_source = NULL;
}

busca::~busca()
{
	while(m_init) {
		m_top = m_init;
		m_init = m_top->m_next;
		delete m_top;
	}
}
void busca::reset(symboltable *table, char *target, char *source) { 
	m_cycles = 0; 
	m_top = m_init; 
	m_symboltable = table;
	m_target = target;
	m_source = source;
}

int busca::push(char *string)
{
	int ret=0;
	if(m_cola) { 
		if(*string=='#' && *(m_cola->m_string)=='#') ret=1;
		if(*string=='*' && (*(m_cola->m_string)=='#' || *(m_cola->m_string)=='*')) return ret;
		if(*string=='#' && *(m_cola->m_string)=='*') {
			delete []m_cola->m_string;
			m_cola->m_string = strdup_new(string);
			return ret;
		}
		m_cola->m_next = new elemento(string); 
		m_cola->m_next->m_prev = m_cola;
		m_cola = m_cola->m_next;
	} else {
		m_init = m_top = m_cola = new elemento(string);
	}
	return ret;
}

void busca::restore(char *target)
{
	m_top = m_init;
	while(m_top) {
		m_top->m_position[m_cycles] = NULL;
		m_top = m_top->m_next;
	}
	m_top = m_init;

	if(!m_top) return;
	if(*(m_top->m_string)=='#' || *(m_top->m_string)=='*') 
		advance(target);
}

elemento* busca::top()
{
	if(!m_top) return NULL;
	if(*(m_top->m_string)=='#' || *(m_top->m_string)=='*') return 0;
	return m_top;
}

elemento* busca::getlast()
{
	if(!m_top) return NULL;

	elemento *last=m_top->m_prev;
	while(last) {
		if(*(last->m_string)!='#' && *(last->m_string)!='*') break;
		last=last->m_prev;
	}
	return last;
}

int busca::istop()
{
	elemento *aux=m_init;
	while(aux) {
		if(*(aux->m_string)!='#' && *(aux->m_string)!='*') break;
		aux=aux->m_next;
	}
	return (aux==m_top);
}

int busca::advance(char *target)
{
	int advanced=0;
	while(1) {
		if(!m_top->m_prev || (*(m_top->m_string)!='#' && *(m_top->m_string)!='*')) {
			m_top->m_position[m_cycles] = target;
			target+=m_top->m_len;
		}

		if(m_top->m_next) m_top = m_top->m_next;
		else {
			if(advanced) break;
			m_top = m_init;
			
			if(++m_cycles > MAX_MATCHES) m_cycles = MAX_MATCHES;
			advanced=1;
		}
		if(*(m_top->m_string)=='#' || *(m_top->m_string)=='*') {
			if(m_top->m_prev) {
				m_top->m_position[m_cycles] = m_top->m_prev->m_position[m_cycles] + m_top->m_prev->m_len;
				target=m_top->m_position[m_cycles];
			}
		}
		else break;
	}

	return m_cycles;
}

symbol* busca::fillsymb(int oc)
{
	assert(m_top);
	assert(m_cycles);
	assert(oc<=m_cycles);
	assert(m_target);
	assert(m_source);
	assert(m_symboltable);

	symbol *rsym=NULL;
	symbol *sym=NULL;
	if(!oc) oc=m_cycles;
	if(oc == MAX_MATCHES) oc = MAX_MATCHES-1;

	m_top = m_init;
	while(m_top) {
		if(*(m_top->m_string)=='#') {
			sym = m_symboltable->install(m_top->m_string);
			if(rsym==NULL) rsym=sym;
			if(m_top->m_next)
				sym->m_len = m_top->m_next->m_position[oc-1] - m_top->m_position[oc-1];
			else 
				sym->m_len = strlen(m_top->m_position[oc-1]);
			delete []sym->m_value;
			sym->m_value = new char[sym->m_len+1];
			if(sym->m_len) strncpy(sym->m_value, m_top->m_position[oc-1], sym->m_len);
			sym->m_value[sym->m_len] = '\0';
		}
		m_top=m_top->m_next;
	}

	m_top = m_init;
	return rsym;
}

symbol* busca::replace(int oc)
{
	assert(m_top);
	assert(m_cycles);
	assert(oc<=m_cycles);
	assert(m_target);
	assert(m_source);
	assert(m_symboltable);

	int i;
	int cycles;
	if(m_cycles == MAX_MATCHES) cycles = MAX_MATCHES-1;
	else cycles = m_cycles;

	size_t new_len = strlen(m_source);

	new_len *= oc?1:cycles;

	int ic = oc?oc-1:0;
	oc = oc?oc:cycles;

	char *target = m_target;
	for(i=ic; i<oc; i++) {
		m_top=m_init;
		new_len += m_top->m_position[i] - target;
		while(m_top->m_next) m_top = m_top->m_next;
		if((*(m_top->m_string)=='#' || *(m_top->m_string)=='*') && i+1<oc) {
			m_top=m_init;
			while(*(m_top->m_string)=='#' || *(m_top->m_string)=='*') m_top=m_top->m_next;
			if(m_top) target = m_top->m_position[i+1];
		} else target = m_top->m_position[i] + m_top->m_len;
	}
	if(i<cycles && (*(m_top->m_string)=='#' || *(m_top->m_string)=='*')) {
		m_top=m_init;
		while(*(m_top->m_string)=='#' || *(m_top->m_string)=='*') m_top=m_top->m_next;
		if(m_top) target = m_top->m_position[i];
	} /**/
	if(m_top) if(*(m_top->m_string)!='#' && *(m_top->m_string)!='*')
		new_len += strlen(target);

	symbol *sym = m_symboltable->install(NULL);
	sym->m_len = new_len;
	sym->m_value = new char[new_len + 1];
	*(sym->m_value)='\0';

	target = m_target;
	for(i=ic; i<oc; i++) {
		m_top=m_init;

		size_t len = m_top->m_position[i] - target;
		strncat(sym->m_value, target, len);

		strcat(sym->m_value, m_source);

		while(m_top->m_next) m_top = m_top->m_next;
		if((*(m_top->m_string)=='#' || *(m_top->m_string)=='*') && i+1<oc) {
			m_top=m_init;
			while(*(m_top->m_string)=='#' || *(m_top->m_string)=='*') m_top=m_top->m_next;
			if(m_top) target = m_top->m_position[i+1];
		} else target = m_top->m_position[i] + m_top->m_len;
	}
	if(i<cycles && (*(m_top->m_string)=='#' || *(m_top->m_string)=='*')) {
		m_top=m_init;
		while(*(m_top->m_string)=='#' || *(m_top->m_string)=='*') m_top=m_top->m_next;
		if(m_top) target = m_top->m_position[i];
	} /**/
	if(m_top) if(*(m_top->m_string)!='#' && *(m_top->m_string)!='*')
		strcat(sym->m_value, target);

	assert(strlen(sym->m_value)==sym->m_len);

	m_top = m_init;
	return sym;
}
