#ifndef _LEXER_H
#define _LEXER_H

#include <clex.h>

#line 19 "c:\\Programming\\BestLyrics\\Lexer.l"

// forward references
#define hex2bin(h) ((h>='a'&&h<='f')?(h-'a'+10):((h>='A'&&h<='F')?(h-'A'+10):((h>='0'&&h<='9')?h-'0':-1)))
#define oct2bin(h) ((h>='0'&&h<='7')?h-'0':-1)

class inter_parser;
class symboltabe;

#line 16 "c:\\Programming\\BestLyrics\\Lexer.h"
/////////////////////////////////////////////////////////////////////////////
// inter_lexer

#ifndef YYDECLSPEC
#define YYDECLSPEC
#endif

class YYFAR YYDECLSPEC inter_lexer : public yyflexer {
public:
	inter_lexer();

protected:
	void yytables();
	virtual int yyaction(int action);

public:
#line 32 "c:\\Programming\\BestLyrics\\Lexer.l"

// Attributes
protected:
	symboltable *m_symboltable;		// the symbol table
	inter_parser *m_parser;
	bool m_warn;
	char *m_file_buffer;
	char *m_end;
	char *m_lugar;

	int yyinput();
	void yyunput(int ch);

	void replace(LPSTR *code, LPSTR *lugar1, LPSTR *lugar2, LPSTR file);
	LPSTR expand(LPSTR code);
	
// Operations
public:
	bool m_cifrado;
	int codegoto(int line, int col);
	int yycolnum, yylineno;
	~inter_lexer();
	int create(inter_parser* parser, symboltable* symboltable, LPTSTR file);
	inline char* getlugar() { return m_lugar; }
	
	// attribute commands
	symbol* nstr() const;
	symbol* str(int trim) const;
	symbol* id() const;
	void terminate();

#line 65 "c:\\Programming\\BestLyrics\\Lexer.h"
};

#ifndef YYLEXNAME
#define YYLEXNAME inter_lexer
#endif

#define COMMENT 2
#define MLSTRING 4
#define MLAPPEND 6
#ifndef INITIAL
#define INITIAL 0
#endif

#endif
