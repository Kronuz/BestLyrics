#ifndef _PARSER_H
#define _PARSER_H

#include <cyacc.h>

#line 27 "c:\\Programming\\BestLyrics\\Parser.y"

// forward references
#include <vector>
#include "symbol.h"

typedef std::vector<symbol *> *LPPARAMS;

int Parse(LPTSTR file, DWORD MyID, symboltable *stable);

#line 17 "c:\\Programming\\BestLyrics\\Parser.h"
#ifndef YYSTYPE
union tagYYSTYPE {
#line 38 "c:\\Programming\\BestLyrics\\Parser.y"

	LPPARAMS args;
	symbol *symbol;

#line 25 "c:\\Programming\\BestLyrics\\Parser.h"
};

#define YYSTYPE union tagYYSTYPE
#endif

#define INVALID 257
#define CONSTANTE 258
#define STRING 259
#define ID 260
#define FUNCT 261
#define IF 262
#define ELSE 263
#define WHILE 264
#define INC 265
#define DEC 266
#define BREAK 267
#define AND 268
#define OR 269
#define APPEND 270
#define APPENDA 271
#define APPENDS 272
#define APPENDM 273
#define APPENDD 274
#define NOT 275
#define EQ 276
#define NE 277
#define LT 278
#define LE 279
#define GT 280
#define GE 281
#define UMINUS 282
#define INCL 283
#define DECL 284
#define LOWER_THAN_ELSE 285
#line 84 "c:\\Programming\\BestLyrics\\Parser.y"

#include "symbol.h"
#include "lexer.h"

#line 65 "c:\\Programming\\BestLyrics\\Parser.h"
/////////////////////////////////////////////////////////////////////////////
// inter_parser

#ifndef YYDECLSPEC
#define YYDECLSPEC
#endif

class YYFAR YYDECLSPEC inter_parser : public yyfparser {
public:
	inter_parser();

protected:
	void yytables();
	virtual void yyaction(int action);
#ifdef YYDEBUG
	void YYFAR* yyattribute1(int index) const;
	void yyinitdebug(void YYFAR** p, int count) const;
#endif

public:
#line 92 "c:\\Programming\\BestLyrics\\Parser.y"

// Attributes
protected:
	void yyerror(const char *text);
	void yysyntaxerror();
	
	symboltable *m_symboltable;		// the symbol table
	inter_lexer m_lexer;			// the lexical analyser
	int m_gotoline, m_gotocol;

	char *m_lsynced;
	bool m_echo;
	bool m_errdisp;
	
	int m_lastline;
	int m_lastcol;
	
	DWORD m_MyID;
	
	std::vector<int> m_ifstate;
	std::vector<int> m_whilestate;
	std::vector<int> m_wline;
	std::vector<int> m_wcol;

	symbol* droptmps(symbol *sret);
	symbol* state(symbol *sret);

	LPPARAMS addparam(LPPARAMS args, symbol *sym);
	symbol* dispatch(symbol *func, LPPARAMS args);

// Operations
	symbol* clock();
	symbol* time();
	symbol* date();

	symbol* translate(symbol *sstr);
	symbol* ascii2utf8(symbol *sstr);
	symbol* utf82ascii(symbol *sstr);
	symbol* mid(symbol *sstr, symbol *sstart, symbol *slen);
	symbol* len(symbol *sstr);
	symbol* open(symbol *sfile);
	symbol* save(symbol *sfile, symbol *sstr);
	symbol* alert(symbol *sstr);
	symbol* sappend(symbol *sfile, symbol *sstr);
	symbol* print(symbol *sstr);
	symbol* get(symbol *surl);
	symbol* search(symbol *sa, symbol *sb, symbol *sd, int icase, bool quiet);
	symbol* replace(symbol *sa, symbol *sb, symbol *sc, symbol *sd, int icase, bool quiet);
	symbol* urlencode(symbol *surl);
	symbol* urldecode(symbol *surl);

	symbol* trim(symbol *sstr);
	symbol* rtrim(symbol *sstr);
	symbol* ltrim(symbol *sstr);

	symbol* fuzzycmp(symbol *sa, symbol *sb);

	symbol* Levenshtein(symbol *sa, symbol *sb);
	symbol* RatcliffObershelp(symbol *sa, symbol *sb);

	// operators
	symbol* crnl(symbol *sstr);
	void synchgoto();
	
	void begin(symbol *scmp, std::vector<int> *vect);
	symbol* ifbegin(symbol *scmp);
	symbol* whilebegin(symbol *scmp);
	
	void sw(symbol *sret, std::vector<int> *vect);
	symbol* ifsw(symbol *sret);
	symbol* whilebreak();
	
	void end(std::vector<int> *vect);
	symbol* ifend();
	symbol* whileend();
	
	symbol* assign(symbol *id, symbol *svalue);
	symbol* concat(symbol *sa, symbol *sb);
	symbol* append(symbol *id, symbol *sstr);
	symbol* appendX(int opera, symbol *id, symbol *sstr);
	
	symbol* operaX(int opera, symbol *sa, symbol *sb);
	symbol* cmpX(int opera, symbol *sa, symbol *sb);

public:
	int m_skip;
	char *m_file;
	
	symbol* temporal(char *str);
	int create(LPTSTR file, DWORD MyID, symboltable *stable);
	void terminate();

	void error(const char *text, const char *atstr=NULL, const char *at=NULL, int line=0, int col=0);
	void mmerror(char *m, int pops=1);
	void mmerrok();

#line 183 "c:\\Programming\\BestLyrics\\Parser.h"
};

#ifndef YYPARSENAME
#define YYPARSENAME inter_parser
#endif

#endif
