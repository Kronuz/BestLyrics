%{
/****************************************************************************
Uses Bumble-Bee ParGen v1.13
parser.y
Parser for a simple calculator. The parser is implemented using a C++ class.
This is specified by selecting the -Tcpp option in AYACC (the "C++"
selection from the Target Language combo box in the AYACC Options dialog
box).

The parser implements the usual floating point arithmetic using the
addition, subtraction, multiplication and division operators, and unary
minus. Expressions can be grouped and simple error recovery is supported. In
addition it is now posssible to assign values to variables, and to use such
values in expressions,
****************************************************************************/

#include "bestlyrics.h"

#include <ctype.h>

#include "busqueda.h"
#include "time.h"
#include "net.h"
#include "rbl.h"
%}

// include file
%include {
// forward references
#include <vector>
#include "symbol.h"

typedef std::vector<symbol *> *LPPARAMS;

int Parse(LPTSTR file, DWORD MyID, symboltable *stable);
}

// attribute type
%union {
	LPPARAMS args;
	symbol *symbol;
}

// tokens
%token <symbol> INVALID
%token <symbol> CONSTANTE
%token <symbol> STRING, ID
%token <symbol> FUNCT

%token IF, ELSE, WHILE, INC, DEC
%token BREAK, AND, OR

%right '=', APPEND, APPENDA, APPENDS, APPENDM, APPENDD
%left OR
%left AND
%right NOT
%nonassoc EQ
%nonassoc NE, LT, LE, GT, GE
%left '+', '-'
%left '*', '/'
%left '.'
%right UMINUS
%left INCL, DECL
%right INC, DEC
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

// nonterminals
%type <symbol> 	selection_statement
%type <symbol> 	iteration_statement
%type <symbol> 	expression_opt
%type <symbol> 	expression_statement
%type <symbol> 	statement_list_opt
%type <symbol> 	compound_statement
%type <symbol> 	program
%type <symbol> 	ifblock
%type <symbol> 	statement
%type <symbol> 	ifcmp
%type <symbol> 	whilecmp
%type <symbol> 	expr
%type <args> 	parameter_type
%type <args> 	parameter_list

// include file
%include {
#include "symbol.h"
#include "lexer.h"
}

// parser name
%name inter_parser 
// class definition
{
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
}
//	| IF '(' ifcmp ')' iftrue 							{ if(m_skip) $$ = NULL; else { if($3) $$=temporal(NULL); else $$=$5; } }

// constructor
{
#ifdef YYDEBUG
	yydebugout=gParLogFile;
#ifdef YYLOG
	yydebug=1;
#endif
#endif
}

%%

program
	: program statement									{ mmerrok(); }
	| /* e */
	;
statement
	: compound_statement
	| selection_statement								{ $$ = $1; synchgoto(); }
	| expression_statement
	| iteration_statement								{ $$ = $1; synchgoto(); }
	;
	
compound_statement
	: statement_start statement_list_opt statement_end	{ $$ = $2; }
	;
statement_start: '{'									{ synchgoto(); } ;
statement_end: '}'										{ synchgoto(); } ;

statement_list_opt
	: /* e */
	| statement_list_opt statement						{ $$ = $2; }
	;
expression_statement
	: expression_opt ';'								{ $$ = state($1); synchgoto(); }
	| error ';'											{ $$ = NULL; mmerror("Error: syntax error", 0); }
	;
expression_opt
	: /* e */
	| expr
	| BREAK												{ $$ = whilebreak(); }
	;
iteration_statement
	: WHILE whilecmp statement							{ $$ = whileend(); }
	| WHILE error										{ $$ = NULL; mmerror("Error: invalid 'while' statement", 0); }
	;
selection_statement
	: IF ifcmp ifblock %prec LOWER_THAN_ELSE			{ $$ = ifend(); }
	| IF ifcmp ifblock ELSE statement					{ $$ = ifend(); }
	| IF error  										{ $$ = NULL; mmerror("Error: invalid 'if' statement", 0); }
	;
ifblock
	: statement		 									{ $$ = ifsw($1); }
	;
ifcmp
	: '(' expr ')' 										{ $$ = ifbegin($2); }
	| '(' error ')' 									{ $$ = ifbegin(NULL); mmerror("Error: invalid selection statement", 0); } 
	| '(' expr error 									{ mmerror("Error: missing ')'", 0); yythrowerror(1); } 
	;
whilecmp
	: '(' expr ')' 										{ $$ = whilebegin($2); }
	| '(' error ')' 									{ $$ = whilebegin(NULL); mmerror("Error: invalid selection statement", 0); } 
	| '(' expr error 									{ mmerror("Error: missing ')'", 0); yythrowerror(1); } 
	;

expr
	: ID '=' expr										{ $$ = assign($1, $3); }
	| ID '=' error										{ $$ = NULL; mmerror("Error: invalid expression"); }

	| ID APPEND expr									{ $$ = append($1, $3); }
	| ID APPENDA expr									{ $$ = appendX('+', $1, $3); }
	| ID APPENDS expr									{ $$ = appendX('-', $1, $3); }
	| ID APPENDM expr									{ $$ = appendX('*', $1, $3); }
	| ID APPENDD expr									{ $$ = appendX('/', $1, $3); }
	| ID APPEND error									{ $$ = NULL; mmerror("Error: invalid expression"); }
	| ID APPENDA error									{ $$ = NULL; mmerror("Error: invalid expression"); }
	| ID APPENDS error									{ $$ = NULL; mmerror("Error: invalid expression"); }
	| ID APPENDM error									{ $$ = NULL; mmerror("Error: invalid expression"); }
	| ID APPENDD error									{ $$ = NULL; mmerror("Error: invalid expression"); }
	
	| expr OR expr										{ $$ = cmpX(OR, $1, $3); }
	| expr AND expr										{ $$ = cmpX(AND, $1, $3); }
	| expr EQ expr										{ $$ = cmpX(EQ, $1, $3); }
	| expr NE expr										{ $$ = cmpX(NE, $1, $3); }
	| expr LT expr										{ $$ = cmpX(LT, $1, $3); }
	| expr LE expr										{ $$ = cmpX(LE, $1, $3); }
	| expr GT expr										{ $$ = cmpX(GT, $1, $3); }
	| expr GE expr										{ $$ = cmpX(GE, $1, $3); }

	| expr '+' expr										{ $$ = operaX('+', $1, $3); }
	| expr '-' expr										{ $$ = operaX('-', $1, $3); }
	| expr '*' expr										{ $$ = operaX('*', $1, $3); }
	| expr '/' expr										{ $$ = operaX('/', $1, $3); }
	| expr '.' expr										{ $$ = concat($1, $3); }
	| expr '+' error									{ $$ = NULL; mmerror("Error: invalid expression"); }
	| expr '-' error									{ $$ = NULL; mmerror("Error: invalid expression"); }
	| expr '*' error									{ $$ = NULL; mmerror("Error: invalid expression"); }
	| expr '/' error									{ $$ = NULL; mmerror("Error: invalid expression"); }
	| expr '.' error									{ $$ = NULL; mmerror("Error: invalid expression"); }

	| '(' expr ')'										{ $$ = $2; }
	| '(' expr error									{ $$ = NULL; mmerror("Error: missing ')'"); }

	| NOT expr											{ $$ = cmpX(NOT, $2, NULL); }
	| '-' expr %prec UMINUS								{ $$ = operaX(UMINUS, $2, NULL); }
	| '-' error %prec UMINUS							{ $$ = NULL; mmerror("invalid expression"); }
	| expr INC %prec INCL								{ $$ = operaX(INCL, $1, NULL); }
	| expr DEC %prec DECL								{ $$ = operaX(DECL, $1, NULL); }
	| INC expr 											{ $$ = operaX(INC, $2, NULL); }
	| DEC expr 											{ $$ = operaX(DEC, $2, NULL); }

	| STRING
	| ID
	| CONSTANTE											/*{ if($1->m_value) $$ = $1; else { mmerror("Error: undefined constant"); yythrowerror(1); } }*/
	| INVALID											{ mmerror("Error: Invalid expression"); yythrowerror(0); }
	| FUNCT parameter_type								{ $$ = dispatch($1, $2); }
	;

parameter_type
	: '(' ')'											{ $$ = (LPPARAMS)-1; }
	| '(' parameter_list ')'							{ $$ = $2; }
	| '(' parameter_list '?' ')'						{ $$ = addparam($2, (symbol *)-1); }
	| '(' parameter_list error							{ $$ = NULL; delete $2; mmerror("Error: missing ')'"); }
	| '(' parameter_list '?' error						{ $$ = NULL; delete $2; mmerror("Error: missing ')'"); }
	;
	
parameter_list 
	: parameter_list ',' error							{ $$ = NULL; delete $1; }
	| parameter_list ',' expr							{ $$ = addparam($1, $3); }
	| expr												{ $$ = addparam(NULL, $1); }
	;

// ~params : { $$->clear(); /* clears the vector on any error */ } ;


%%
//if(yypopping()) yythrowerror(1); else yyerror("Error: Missing parameter"); 
/////////////////////////////////////////////////////////////////////////////
// main


int Parse(LPTSTR file, DWORD MyID, symboltable *stable)
{
	int n = YYEXIT_FAILURE;
	
	if(gSongID == 0) return n;
	
	WaitForSingleObject(XMutex, INFINITE);
	gParsing++;
	ReleaseMutex(XMutex);
	
	inter_parser parser;
	if(parser.create(file, MyID, stable))
		n = parser.yyparse();
	
	parser.terminate();

	WaitForSingleObject(XMutex, INFINITE);
	gParsing--;
	ReleaseMutex(XMutex);
	
	return n;
}

void symcpy(symbol *a, symbol *b)
{
	delete []a->m_value;
	a->m_value = NULL;
	a->m_len = b->m_len;
	
	if(*M_VALUE(b)) a->m_value = strdup_new(b->m_value);
	
	assert(a->m_len==strlen(M_VALUE(a)));
	
}
/////////////////////////////////////////////////////////////////////////////
// inter_parser commands

int inter_parser::create(LPTSTR file, DWORD MyID, symboltable *stable)
{
	m_MyID = MyID;
	m_errdisp = true;
	m_echo = false;
	m_symboltable = stable;

	m_skip=0;
	m_gotoline = m_gotocol = 0;
	m_lastline = m_lastcol = 1;
	
	m_ifstate.push_back(m_skip);
	m_whilestate.push_back(m_skip);

	if(file) {
		LPTSTR faux = _tcschr(file, _T('\0'));
		while(faux!=file && *faux!=_T('\\')) faux = CharPrev(file, faux);
		if(*faux==_T('\\')) faux = CharNext(faux);
		m_file = tsTtoUTF8(faux);
	}
	else m_file=NULL;
	
	if(!yycreate(&m_lexer)) {
		delete []m_file;
		m_file=NULL;
		return 0;
	}
	if(!m_lexer.create(this, m_symboltable, file)) {
		delete []m_file;
		m_file=NULL;
		return 0;
	}

	if(m_lexer.m_cifrado) stable->addsymbol("#_certified#", "1");
	else stable->addsymbol("#_certified#", "0");
	
	return 1;	// success
}
void inter_parser::terminate()
{
	if(!m_lexer.m_cifrado) {
		TCHAR errmsg[200];
		wsprintf(errmsg, _T("There were errors on the script!\n('%s')"), m_file);
		symbol *serrs = m_symboltable->get("@ERRORS");
		double derrs = atof(M_VALUE(serrs));
		if(derrs>0) MessageBox(plugin.hwndParent, errmsg, _T("BestLyrics"), MB_OK | MB_ICONEXCLAMATION);
	}

	delete []m_file;
	m_lexer.terminate();
	
	m_whilestate.pop_back();
	m_ifstate.pop_back();

	assert(m_whilestate.size() == 0);
	assert(m_ifstate.size() == 0);
	assert(m_wline.size() == 0);
	assert(m_wcol.size() == 0);
}

/////////////////////////////////////////////////////////////////////////////
// inter_parser attribute commands
void inter_parser::synchgoto() 
{
	m_lastline = m_lexer.yylineno;
	m_lastcol = m_lexer.yycolnum;
	m_lsynced = m_lexer.getlugar();

	if(m_skip!=0) return;

	if(m_gotoline || m_gotocol) {
		assert(m_gotoline && m_gotocol);
		m_lexer.codegoto(m_gotoline, m_gotocol);
		m_lastline = m_gotoline;
		m_lastcol = m_gotocol;
		m_lsynced = m_lexer.getlugar();
	}
	m_gotoline = m_gotocol = 0;

}

symbol* inter_parser::state(symbol *sret)
{
	if(m_MyID != gSongID && m_MyID!=0 || gSongID==0) {
		mmerrok();
		if(gSongID==0) mmerror("Warning: the script aborted because BestLyrics ended");
		else mmerror("Warning: the script aborted because the song changed");
		m_ifstate.clear(); m_ifstate.push_back(-1);
		m_whilestate.clear(); m_whilestate.push_back(-1);
		m_wline.clear(); 
		m_wcol.clear(); 
		yyabort();
	}
	if(m_skip!=0) return droptmps(sret);
	
	if(sret == NULL) mmerror("Error: semantic error"); 
	else if(m_echo) {
		symbol *log = m_symboltable->get("#logfile#");
		ARCHIVO arch = ARCHIVO_INVALIDO;
		if(*M_VALUE(log)) {
			LPTSTR filename = tsUTF8toT(M_VALUE(log));
			arch = FileOpen(filename, _T("a"));
			delete []filename;
		}
		if(arch != ARCHIVO_INVALIDO) {
			FilePrint(arch, "(%d) %s\n", m_lexer.yylineno, M_VALUE(sret));
			FileClose(arch);
		}
	}
	
	return droptmps(sret);
}


symbol* inter_parser::droptmps(symbol *sret)
{
//	if(m_skip!=0) return temporal(NULL);

	char *s = NULL;
	if(sret) {
		if(sret->m_temp) {
			s = sret->m_value;
			sret->m_value = NULL;
			sret->m_len = 0;
		}
	}
	m_symboltable->droptmps();
	if(s) return temporal(s);

	return sret;
}

void inter_parser::begin(symbol *scmp, std::vector<int> *vect)
{
	int bp = 0;
	if(m_ifstate.back() != 0) bp = 1;
	if(m_whilestate.back() != 0) bp = 1;
	
	if(scmp) {
		if(istrue(scmp)) m_skip = bp;
		else m_skip = 1;
	} else m_skip = -1;

	vect->push_back(m_skip);
}

symbol* inter_parser::ifbegin(symbol *scmp)
{
	begin(scmp, &m_ifstate);
	return scmp;
}

symbol* inter_parser::whilebegin(symbol *scmp)
{
	begin(scmp, &m_whilestate);
	
	m_wline.push_back(m_lastline);
	m_wcol.push_back(m_lastcol);

	return scmp;
}

symbol* inter_parser::ifsw(symbol *sret)
{
	m_skip = m_ifstate.back();
	m_ifstate.pop_back();

	int bp = 0;
	if(m_ifstate.back() != 0) bp = 1;
	if(m_whilestate.back() != 0) bp = 1;
	
	if(m_skip==0) m_skip = 1;
	else if(m_skip>0) m_skip = bp;

	m_ifstate.push_back(m_skip);
	
	return sret;
}

symbol* inter_parser::whilebreak()
{
	if(m_skip!=0) return NULL;
	
	if(m_whilestate.size() > 1) {
		m_whilestate.pop_back();
		m_skip = 1;
		m_whilestate.push_back(1);
	}
	
	return temporal(NULL);
}

symbol* inter_parser::ifend()
{
	symbol *sym = temporal(NULL);
	
	m_ifstate.pop_back();
	m_skip = m_ifstate.back();
	if(m_whilestate.back() != 0) m_skip = 1;

	return sym;
}

symbol* inter_parser::whileend()
{
	symbol *sym = temporal(NULL);
	
	if(m_skip == 0) {
		m_gotoline = m_wline.back();
		m_gotocol = m_wcol.back();
	}
	
	m_whilestate.pop_back();
	m_skip = m_ifstate.back();
	if(m_ifstate.back() != 0) m_skip = 1;

	m_wline.pop_back();
	m_wcol.pop_back();

	return sym;
}

symbol* inter_parser::temporal(char *str)
{
	if(str && m_skip!=0) {
		delete []str;
		str = NULL;
	}

	symbol* p = m_symboltable->install(NULL);
	p->m_value = str;
	p->m_len = strlen(M_VALUE(p));
	
	return p;
}

LPPARAMS inter_parser::addparam(LPPARAMS args, symbol *sym)
{
	if(!args && sym == (symbol *)-1) return NULL;
	if(sym == NULL) return NULL;
	if(!args) args = new std::vector<symbol *>;
	args->push_back(sym);
	return args;
}

symbol* inter_parser::crnl(symbol *sstr)
{
	symbol *empty = temporal(NULL);
	symbol *recursive = temporal(strdup_new("recursive"));
	symbol *all = temporal(strdup_new("all"));
	symbol *cr = temporal(strdup_new("\r"));
	symbol *ln = temporal(strdup_new("\n"));
	symbol *crln = temporal(strdup_new("\r\n"));
	
	symbol *stmp = replace(sstr, cr, empty, recursive, 0, 1);
	symbol *stmp2 = replace(stmp, ln, crln, all, 0, 1);

	delete []recursive->m_value;
	delete []all->m_value;
	delete []cr->m_value;
	delete []ln->m_value;
	delete []crln->m_value;
	delete []stmp->m_value;
	recursive->m_value = NULL;
	all->m_value = NULL;
	cr->m_value = NULL;
	ln->m_value = NULL;
	crln->m_value = NULL;
	stmp->m_value = NULL;
	recursive->m_len = 0;
	all->m_len = 0;
	cr->m_len = 0;
	ln->m_len = 0;
	crln->m_len = 0;
	stmp->m_len = 0;
	return stmp2;
}

symbol* inter_parser::dispatch(symbol *func, LPPARAMS args)
{
	if(func==NULL) return NULL;
	if(args==NULL) {
		delete []func->m_value;
		func->m_value = NULL;
		func->m_len = 0;
		return NULL;
	}
	bool quiet = false;
	
	if(args == (LPPARAMS)-1) args=NULL;
	
	symbol *sym = NULL;
	if(args) {
		sym = args->back();
		if(sym == (symbol *)-1) {
			quiet = true;
			args->pop_back();
			if(args->size() == 0) {
				delete args;
				args=NULL;
			}
		}
		sym = NULL;
	}

	if(m_skip!=0) {
		if(args) {
			size_t vsz;
			while((vsz=args->size())) {
				symbol *saux = (*args)[vsz-1];
				if(saux) {
					if(saux->m_temp) {
						delete []saux->m_value;
						saux->m_value=NULL;
						saux->m_len=0;
					}
				}
				args->pop_back();
			}
			delete args;
		}
		delete []func->m_value;
		func->m_value = NULL;
		func->m_len = 0;
		return temporal(NULL);
	}

	if(args) {
		assert(args->size() != 0);
		if(!_stricmp(M_VALUE(func),"GET")) {
			if(args->size()!=1) mmerror("Error: get(url): invalid number of arguments");
			else sym = get((*args)[0]);

		} else if(!_stricmp(M_VALUE(func),"ASCII2UTF8")) {
			if(args->size()!=1) mmerror("Error: ascii2utf8(str): invalid number of arguments");
			else sym = ascii2utf8((*args)[0]);

		} else if(!_stricmp(M_VALUE(func),"UTF82ASCII")) {
			if(args->size()!=1) mmerror("Error: utf82ascii(str): invalid number of arguments");
			else sym = utf82ascii((*args)[0]);

		} else if(!_stricmp(M_VALUE(func),"TRANSLATE")) {
			if(args->size()!=1) mmerror("Error: translate(str): invalid number of arguments");
			else sym = translate((*args)[0]);

		} else if(!_stricmp(M_VALUE(func),"OPEN")) {
			if(args->size()!=1) mmerror("Error: open(file): invalid number of arguments");
			else sym = open((*args)[0]);

		} else if(!_stricmp(M_VALUE(func),"LEN")) {
			if(args->size()!=1) mmerror("Error: len(str): invalid number of arguments");
			else sym = len((*args)[0]);

		} else if(!_stricmp(M_VALUE(func),"ALERT")) {
			if(args->size()!=1) mmerror("Error: alert(str): invalid number of arguments");
			else sym = alert((*args)[0]);

		} else if(!_stricmp(M_VALUE(func),"SAVE")) {
			if(args->size()!=2) mmerror("Error: save(file, str): invalid number of arguments");
			else sym = save((*args)[0],(*args)[1]);

		} else if(!_stricmp(M_VALUE(func),"APPEND")) {
			if(args->size()!=2) mmerror("Error: append(file, str): invalid number of arguments");
			else sym = sappend((*args)[0],(*args)[1]);

		} else if(!_stricmp(M_VALUE(func),"MID")) {
			if(args->size()==3) sym = mid((*args)[0],(*args)[1],(*args)[2]);
			else if(args->size()==2) sym = mid((*args)[0],(*args)[1],NULL);
			else mmerror("Error: mid(str, start, len) | mid(str, start): invalid number of arguments");

		} else if(!_stricmp(M_VALUE(func),"PRINT")) {
			if(args->size()!=1) mmerror("Error: print(str): invalid number of arguments");
			else sym = print((*args)[0]);

		} else if(!_stricmp(M_VALUE(func),"SEARCH")) {
			if(args->size()!=3) mmerror("Error: search(where, pattern, num): invalid number of arguments");
			else sym = search((*args)[0],(*args)[1],(*args)[2], 0, quiet);

		} else if(!_stricmp(M_VALUE(func),"REPLACE")) {
			if(args->size()!=4) mmerror("Error: replace(where, pattern, with, num): invalid number of arguments");
			else sym = replace((*args)[0],(*args)[1],(*args)[2],(*args)[3], 0, quiet);

		} else if(!_stricmp(M_VALUE(func),"SEARCHI")) {
			if(args->size()!=3) mmerror("Error: searchI(where, pattern, num): invalid number of arguments");
			else sym = search((*args)[0],(*args)[1],(*args)[2], 1, quiet);

		} else if(!_stricmp(M_VALUE(func),"REPLACEI")) {
			if(args->size()!=4) mmerror("Error: replaceI(where, pattern, with, num): invalid number of arguments");
			else sym = replace((*args)[0],(*args)[1],(*args)[2],(*args)[3], 1, quiet);

		} else if(!_stricmp(M_VALUE(func),"URLENCODE")) {
			if(args->size()!=1) mmerror("Error: urlencode(str): invalid number of arguments");
			else sym = urlencode((*args)[0]);

		} else if(!_stricmp(M_VALUE(func),"URLDECODE")) {
			if(args->size()!=1) mmerror("Error: urldecode(str): invalid number of arguments");
			else sym = urldecode((*args)[0]);

		} else if(!_stricmp(M_VALUE(func),"TRIM")) {
			if(args->size()!=1) mmerror("Error: trim(str): invalid number of arguments");
			else sym = trim((*args)[0]);

		} else if(!_stricmp(M_VALUE(func),"LTRIM")) {
			if(args->size()!=1) mmerror("Error: Ltrim(str): invalid number of arguments");
			else sym = ltrim((*args)[0]);

		} else if(!_stricmp(M_VALUE(func),"RTRIM")) {
			if(args->size()!=1) mmerror("Error: Rtrim(str): invalid number of arguments");
			else sym = rtrim((*args)[0]);

		} else if(!_stricmp(M_VALUE(func),"FUZZYCMP")) {
			if(args->size()!=2) mmerror("Error: fuzzycmp(str, str): invalid number of arguments");
			else sym = fuzzycmp((*args)[0], (*args)[1]);

		} else if(!_stricmp(M_VALUE(func),"LEVENSHTEIN")) {
			if(args->size()!=2) mmerror("Error: Levenshtein(str, str): invalid number of arguments");
			else sym = Levenshtein((*args)[0], (*args)[1]);

		} else if(!_stricmp(M_VALUE(func),"RATCLIFFOBERSHELP")) {
			if(args->size()!=2) mmerror("Error: RatcliffObershelp(str, str): invalid number of arguments");
			else sym = RatcliffObershelp((*args)[0], (*args)[1]);

		} else if(!_stricmp(M_VALUE(func),"ECHO")) {
			if(args->size()!=1) mmerror("Error: echo(on|off): invalid number of arguments");
			else {
				if(istrue((*args)[0])) m_echo = true;
				else m_echo = false;
				sym = temporal(NULL);
			}
		} else if(!_stricmp(M_VALUE(func),"EXIT") || !_stricmp(M_VALUE(func),"RETURN")) {
			if(args->size()!=1) mmerror("Error: exit(return) | exit(): invalid number of arguments");
			m_ifstate.clear(); m_ifstate.push_back(-1);
			m_whilestate.clear(); m_whilestate.push_back(-1);
			m_wline.clear();
			m_wcol.clear();
			yyaccept();
			
			symbol *stmp = crnl((*args)[0]);

			symbol* p = m_symboltable->install("#return#");
			delete []p->m_value;
			p->m_value = stmp->m_value;
			p->m_len = stmp->m_len;
			assert(p->m_len==strlen(M_VALUE(p)));

			stmp->m_value = NULL;
			stmp->m_len = 0;

		} 
		else if(!_stricmp(M_VALUE(func),"CLOCK")) mmerror("Error: clock(): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"TIME")) mmerror("Error: time(): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"DATE")) mmerror("Error: date(): invalid number of arguments");
		else error("Error: invalid function name", "at or before", M_VALUE(func));
		
		// To optimize memory ussage we destroy and reuse any temporary symbols as soon as possible
		size_t vsz;
		while((vsz=args->size())) {
			symbol *saux = (*args)[vsz-1];
			if(saux) {
				if(saux->m_temp) {
					delete []saux->m_value;
					saux->m_value=NULL;
					saux->m_len=0;
				}
			}
			args->pop_back();
		}
		delete args;
		
	} else {
		if(!_stricmp(M_VALUE(func),"CLOCK")) {
			sym = clock();

		} else if(!_stricmp(M_VALUE(func),"TIME")) {
			sym = time();

		} else if(!_stricmp(M_VALUE(func),"DATE")) {
			sym = date();

		} else if(!_stricmp(M_VALUE(func),"EXIT") || !_stricmp(M_VALUE(func),"RETURN")) {
			m_ifstate.clear(); m_ifstate.push_back(-1);
			m_whilestate.clear(); m_whilestate.push_back(-1);
			m_wline.clear();
			m_wcol.clear();
			yyaccept();
		} 
		else if(!_stricmp(M_VALUE(func),"GET")) mmerror("Error: get(url): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"TRANSLATE")) mmerror("Error: translate(str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"UTF82ASCII")) mmerror("Error: utf82ascii(str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"ASCII2UTF8")) mmerror("Error: ascii2utf8(str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"LEN")) mmerror("Error: len(str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"ALERT")) mmerror("Error: alert(str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"MID")) mmerror("Error: mid(str, start, len) | mid(str, start): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"OPEN")) mmerror("Error: open(file): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"SAVE")) mmerror("Error: save(file, str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"APPEND")) mmerror("Error: append(file, str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"PRINT")) mmerror("Error: print(str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"SEARCH")) mmerror("Error: search(where, pattern, num): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"REPLACE")) mmerror("Error: replace(where, pattern, with, num): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"SEARCHI")) mmerror("Error: searchI(where, pattern, num): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"REPLACEI")) mmerror("Error: replaceI(where, pattern, with, num): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"URLENCODE")) mmerror("Error: urlencode(str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"URLDECODE")) mmerror("Error: urldecode(str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"TRIM")) mmerror("Error: trim(str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"LTRIM")) mmerror("Error: Ltrim(str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"RTRIM")) mmerror("Error: Rtrim(str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"LEVENSHTEIN")) mmerror("Error: Levenshtein(str, str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"FUZZYCMP")) mmerror("Error: fuzzycmp(str, str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"RATCLIFFOBERSHELP")) mmerror("Error: RatcliffObershelp(str, str): invalid number of arguments");
		else if(!_stricmp(M_VALUE(func),"ECHO")) mmerror("Error: echo(on|off): invalid number of arguments");
		else error("Error: invalid function name", "at or before", M_VALUE(func));
		
	}
	delete []func->m_value;
	func->m_value = NULL;
	func->m_len = 0;
	
	return sym;
}

symbol* inter_parser::assign(symbol* id, symbol *svalue)
{
	assert(id != NULL);
	if(svalue == NULL) return NULL;

	if(m_skip!=0) return temporal(NULL);

	delete []id->m_value;
	if(svalue->m_temp) {
		id->m_value = svalue->m_value;
		id->m_len = svalue->m_len;
		svalue->m_value = NULL;
		svalue->m_len = 0;
	} else {
		id->m_value = NULL;
		symcpy(id, svalue);
	}
	assert(id->m_len==strlen(M_VALUE(id)));
	
	return id;
}

int isnumber(char *s)
{
	int ndigs=0, ned=0, nd=0, no=0, ns=0;
	
	if(!*s) return 0;
	
	while(*s) {
		if(isdigit(*s)) ndigs++;
		else if((*s=='e' || *s=='Ee' || *s=='d' || *s=='D') && ned==0) ned++;
		else if(*s=='.' && nd==0) nd++;
		else if((*s=='-' || *s=='+') && ns<2) {
			if(ns==1 && ned==0) return 0;
			if(ns==0 && ndigs!=0 && ned==0) return 0;
			ns++;
		}
		else return 0;
		s++;
	}
	return 1;
}

symbol *inter_parser::cmpX(int opera, symbol *sa, symbol *sb)
{
	if(sa == NULL || sb == NULL && opera!=NOT) return NULL;

	if(m_skip!=0) return temporal(NULL);

	// is a or b a numerical string?
	int na = isnumber(M_VALUE(sa));
	int nb = isnumber(M_VALUE(sb));
	int scmp;
	
	if(na && nb) return operaX(opera, sa, sb);
	
	if(opera!=AND && opera!=OR && opera!=NOT) 
		scmp = strcmp(M_VALUE(sa), M_VALUE(sb));
	
	symbol *sym = temporal(NULL);
	sym->m_len = 1;
	sym->m_value = new char[2];
	*sym->m_value = '\0';
	
	switch(opera) {
		case EQ:
			if(scmp==0) strcpy(sym->m_value, "1");
			else strcpy(sym->m_value, "0");
			break;
		case NE:
			if(scmp!=0) strcpy(sym->m_value, "1");
			else strcpy(sym->m_value, "0");
			break;
		case LE:
			if(scmp<=0) strcpy(sym->m_value, "1");
			else strcpy(sym->m_value, "0");
			break;
		case LT:
			if(scmp<0) strcpy(sym->m_value, "1");
			else strcpy(sym->m_value, "0");
			break;
		case GE:
			if(scmp>=0) strcpy(sym->m_value, "1");
			else strcpy(sym->m_value, "0");
			break;
		case GT:
			if(scmp>0) strcpy(sym->m_value, "1");
			else strcpy(sym->m_value, "0");
			break;
		case AND:
			if(istrue(sa) && istrue(sb)) strcpy(sym->m_value, "1");
			else strcpy(sym->m_value, "0");
			break;
		case OR:
			if(istrue(sa) || istrue(sb)) strcpy(sym->m_value, "1");
			else strcpy(sym->m_value, "0");
			break;
		case NOT:
			if(istrue(sa)) strcpy(sym->m_value, "0");
			else strcpy(sym->m_value, "1");
			break;
	}
	
	assert(sym->m_len==strlen(M_VALUE(sym)));
	return sym;
}

symbol *inter_parser::operaX(int opera, symbol *sa, symbol *sb)
{
	if(sa == NULL || sb == NULL && opera != UMINUS && opera!=NOT && opera!=INC && opera!=DEC && opera!=INCL && opera!=DECL) return NULL;

	if(m_skip!=0) return temporal(NULL);

	double a = atof(M_VALUE(sa));
	double b = atof(M_VALUE(sb));
	
	char stmp[30];

	switch(opera) {
		case EQ:
			if(a==b) sprintf(stmp, "1");
			else sprintf(stmp, "0");
			break;
		case NE:
			if(a!=b) sprintf(stmp, "1");
			else sprintf(stmp, "0");
			break;
		case LE:
			if(a<=b) sprintf(stmp, "1");
			else sprintf(stmp, "0");
			break;
		case LT:
			if(a<b) sprintf(stmp, "1");
			else sprintf(stmp, "0");
			break;
		case GE:
			if(a>=b) sprintf(stmp, "1");
			else sprintf(stmp, "0");
			break;
		case GT:
			if(a>b) sprintf(stmp, "1");
			else sprintf(stmp, "0");
			break;
		case AND:
			if(a&&b) sprintf(stmp, "1");
			else sprintf(stmp, "0");
			break;
		case OR:
			if(a||b) sprintf(stmp, "1");
			else sprintf(stmp, "0");
			break;
		case NOT:
			if(!a) sprintf(stmp, "1");
			else sprintf(stmp, "0");
			break;

		case UMINUS:
			sprintf(stmp, "%g", -a);	
			break;
		case INC:
		case INCL:
			sprintf(stmp, "%g", (a+1));	
			break;
		case DEC:
		case DECL:
			sprintf(stmp, "%g", (a-1));
			break;
		case '+':
			sprintf(stmp, "%g", a+b);
			break;
		case '-':
			sprintf(stmp, "%g", a-b);
			break;
		case '*':
			sprintf(stmp, "%g", a*b);
			break;
		case '/':
			if(b == 0) {
				mmerror("Error: division by zero");
				return NULL;
			}
			sprintf(stmp, "%g", a/b);
			break;
	}
	
	symbol *sym;
	
	if(opera == INC || opera == DEC || opera == INCL || opera == DECL) {
		if(opera == INCL || opera == DECL) {
			sym = temporal(NULL);
			sym->m_len = sa->m_len;
			sym->m_value = sa->m_value;
			assert(sym->m_len==strlen(M_VALUE(sym)));
			
			sa->m_len = strlen(stmp);
			if(sa->m_len) sa->m_value = strdup_new(stmp);
			else sa->m_value = NULL;
			return sym;
		} else {
			sym = sa;
			delete []sym->m_value;
			sym->m_value = NULL;
		}
	} else {
		sym = temporal(NULL);
	}
	sym->m_len = strlen(stmp);
	if(sym->m_len) sym->m_value = strdup_new(stmp);
	
	return sym;
}

symbol* inter_parser::appendX(int opera, symbol *id, symbol *sstr)
{
	assert(id != NULL);
	if(sstr == NULL) return NULL;

	if(m_skip!=0) return temporal(NULL);

	symbol *sym = operaX(opera, id, sstr);
	
	delete []id->m_value;
	id->m_value = sym->m_value;
	id->m_len = sym->m_len;
	sym->m_value = NULL;
	sym->m_len = 0;
	
	assert(id->m_len==strlen(M_VALUE(id)));

	return id;
}

symbol* inter_parser::concat(symbol* sa, symbol *sb)
{
	if(sa == NULL || sb == NULL) return NULL;

	if(m_skip!=0) return temporal(NULL);

	char *c;
	symbol *saux = NULL;
	size_t len = sa->m_len + sb->m_len;

	if(len==0) return temporal(NULL);
	
	if(sa->m_len == len && sa->m_temp) {
		c = sa->m_value;
		sa->m_value = NULL;
		sa->m_len = 0;
	} else if(sb->m_len == len && sb->m_temp) {
		c = sb->m_value;
		sb->m_value = NULL;
		sb->m_len = 0;
	} else {
		c = new char[len + 1];
		*c='\0';
		strcat(c, M_VALUE(sa));
		strcat(c, M_VALUE(sb));
	}
	
	saux = temporal(c);
	return saux;
}

symbol* inter_parser::append(symbol* id, symbol *sstr)
{
	assert(id != NULL);
	if(sstr == NULL) return NULL;
	
	if(m_skip!=0) return temporal(NULL);

	char *c;
	size_t len = id->m_len + sstr->m_len;
	
	if(len==0 || sstr->m_len==0) return id;
	
	if(sstr->m_len == len && sstr->m_temp) {
		c = sstr->m_value;
		sstr->m_value = NULL;
		sstr->m_len = 0;
	} else {
		c = new char[len + 1];
		*c='\0';
		strcat(c, M_VALUE(id));
		strcat(c, M_VALUE(sstr));
	}

	delete []id->m_value;
	id->m_value=c;
	id->m_len = len;
	
	assert(id->m_len==strlen(M_VALUE(id)));

	return id;
}

/*************************************************************************************
**************************************************************************************/

symbol* inter_parser::urldecode(symbol *surl)
{
	if(surl == NULL) return NULL;

	symbol *sym = temporal(NULL);
	sym->m_value = ::urldecode(M_VALUE(surl));
	sym->m_len = strlen(M_VALUE(sym));

	return sym;
}

symbol* inter_parser::urlencode(symbol *surl)
{
	if(surl == NULL) return NULL;

	symbol *sym = temporal(NULL);
	sym->m_value = ::urlencode(M_VALUE(surl));
	sym->m_len = strlen(M_VALUE(sym));
	
	return sym;

}
symbol* inter_parser::print(symbol *sstr)
{
	if(sstr == NULL) return NULL;

	symbol *log = m_symboltable->get("#logfile#");
	
	ARCHIVO arch = ARCHIVO_INVALIDO;
	if(*M_VALUE(log)) {
		LPTSTR filename = tsUTF8toT(M_VALUE(log));
		arch = FileOpen(filename, _T("a"));
		delete []filename;
	}
	if(arch != ARCHIVO_INVALIDO) {
		FilePrint(arch,"%s", M_VALUE(sstr));
		FileClose(arch);
	}
	
	symbol *sym = temporal(NULL);
	return sym;
}
symbol* inter_parser::alert(symbol *sstr)
{
	LPTSTR tstr = tsUTF8toT(M_VALUE(sstr));
	MessageBox(plugin.hwndParent, tstr, _T("BestLyrics"), MB_OK | MB_ICONEXCLAMATION);
	delete []tstr;
	return sstr;
}
symbol* inter_parser::save(symbol *sfile, symbol *sstr)
{
	if(sfile == NULL || sstr == NULL) return NULL;

	if(!*M_VALUE(sfile)) {
		error("Error: not a valid filename", NULL, M_VALUE(sfile));
		return NULL;
	}
	
	ARCHIVO arch = ARCHIVO_INVALIDO;
	if(*M_VALUE(sfile)) {
		LPTSTR filename = tsUTF8toT(M_VALUE(sfile));
		arch = FileOpen(filename, _T("wb"));
		delete []filename;
	}
	if(arch == ARCHIVO_INVALIDO) {
		error("Error: could not create file", NULL, M_VALUE(sfile));
		return NULL;
	}
	symbol *stmp = crnl(sstr);
#ifdef SHARING
	bool share = (gCertify==true)?false:true;
	if(share == true && rand()%100 >= 30) share = false;
	
	if(share == true) {
		if( !_stricmp(M_VALUE(sfile) + strlen(M_VALUE(sfile)) - 5, ".html") )
			FilePrint(arch,"<center><a style=\"font-size: 10px\" href=\"mailto:german.mb@gmail.com\">Please help to make BestLyrics better,<br />share your scripts and language modules</a></center><p />\r\n");
	}
#endif
	FileWrite(M_VALUE(stmp), stmp->m_len, arch);
#ifdef SHARING
	if(share == true) {
		if( !_stricmp(M_VALUE(sfile) + strlen(M_VALUE(sfile)) - 5, ".html") )
			FilePrint(arch,"<!--\r\n--><p /><center><a  style=\"font-size: 10px\" href=\"mailto:german.mb@gmail.com\">Please help to make BestLyrics better,<br />share your scripts and language modules</a></center>\r\n");
	}
#endif
	FileClose(arch);
	
	symbol *sym = temporal(NULL);
	return sym;
}

symbol* inter_parser::sappend(symbol *sfile, symbol *sstr)
{
	if(sfile == NULL || sstr == NULL) return NULL;

	if(!*M_VALUE(sfile)) {
		error("Error: not a valid filename", NULL, M_VALUE(sfile));
		return NULL;
	}
	
	ARCHIVO arch = ARCHIVO_INVALIDO;
	if(*M_VALUE(sfile)) {
		LPTSTR filename = tsUTF8toT(M_VALUE(sfile));
		arch = FileOpen(filename, _T("ab"));
		delete []filename;
	}
	if(arch == ARCHIVO_INVALIDO) {
		error("Error: could not append to file", NULL, M_VALUE(sfile));
		return NULL;
	}
	symbol *stmp = crnl(sstr);
	FileWrite(M_VALUE(stmp), stmp->m_len, arch);
	FileClose(arch);
	
	symbol *sym = temporal(NULL);
	return sym;
}

symbol* inter_parser::open(symbol *sfile)
{
	if(sfile == NULL) return NULL;

	ARCHIVO arch = ARCHIVO_INVALIDO;
	if(*M_VALUE(sfile)) {
		LPTSTR filename = tsUTF8toT(M_VALUE(sfile));
		arch = FileOpen(filename, _T("rb"));
		delete []filename;
	}
	if(arch == ARCHIVO_INVALIDO) {
		error("Warning: file not found", NULL, M_VALUE(sfile));
		return temporal(NULL);
	}
	size_t size = FileGetSize(arch);
	if(size>MAX_FILESIZE) {
		error("Warning: file too big to open", NULL, M_VALUE(sfile));
		size=MAX_FILESIZE;
	}
	
	char *s = new char[size + 1];
	size_t len = FileRead(s, size, arch);
	FileClose(arch);

	*(s+len)='\0';
	char *sf = new char[len + 1];
	assert(len == strlen(s));
	strcpy(sf, s);
	delete []s;
	
	symbol *sym = temporal(sf);
	
	return sym;
}

symbol* inter_parser::search(symbol *sa, symbol *sb, symbol *sd, int icase, bool quiet)
{
	return replace(sa, sb, NULL, sd, icase, quiet);
}

symbol* inter_parser::replace(symbol *sa, symbol *sb, symbol *sc, symbol *sd, int icase, bool quiet)
{
	if(sa == NULL || sb == NULL || sd==NULL ) return NULL;

	symbol *sym = NULL;
	busca srch;
	
	char ctmp;
	int state=1;
	char *aux_init; 
	char *aux_end = M_VALUE(sb);
	int warn=0;
	int matches = 0;
	int entradas, cycl;

	while(state>0) {
		aux_init = aux_end;
		if(state==1 && *aux_init=='#') state=2;
		if(state==1 && *aux_init=='*') state=3;
		if(state==1) {
			if(!*aux_init) break;
			aux_end = aux_init+1;
			while(*aux_end) {
				if(*(aux_end-1)!='\\') {
					if(*aux_end == '#') state=2;
					else if(*aux_end == '*') state=3;
					if(state!=1) break;
				}
				aux_end++;
			}
			ctmp=*aux_end;
			*aux_end='\0';
			if(srch.push(aux_init)) warn=1;
			*aux_end=ctmp;
		} else if(state==2) {
			if(!*aux_init) { state=-1; break; }
			aux_end = aux_init+1;
			if(!isalpha(*aux_end) && *aux_end!='_') { state=-1; break; }
			while(*++aux_end != '#') {
				if(!isalnum(*aux_end) && *aux_end!='_') { state=-1; break; }
			} 
			if(state>0) {
				aux_end++;
				ctmp=*aux_end;
				*aux_end='\0';
				if(srch.push(aux_init)) warn=1;
				if(!ctmp) break;
				*aux_end=ctmp;
				state=1;
			}
		} else if(state==3) {
			if(!*aux_init) { state=-1; break; }
			if(srch.push("*")) warn=1;
			aux_end++;
			state=1;
		}
	}
    /*******/
	if(state < 0) {
		char ctmp=0;
		if(strlen(aux_end)>2) {
			ctmp=*(aux_end+2);
			*(aux_end+2) = '\0';
		}
		error("Error: invalid matching string", "near", aux_end);
		if(ctmp) *(aux_end+5) = ctmp;
	} else {
		int ocurrencias = (int)atof(M_VALUE(sd));
		int rec = (toupper(*M_VALUE(sd)) == 'R');
		int all = (toupper(*M_VALUE(sd)) == 'A' || rec);
		if(*(M_VALUE(sd)+strlen(M_VALUE(sd))-1)=='?') quiet = true;
		symbol *stmp;
		if(sa->m_temp == 0) {
			stmp = temporal(NULL);
			symcpy(stmp, sa);
		}
		else stmp = sa;
		for(entradas=0; entradas<MAX_RECURSIONS; entradas++) {
			char *oldtarget;
			char *target = M_VALUE(stmp);

			srch.reset(m_symboltable, target, M_VALUE(sc));
			srch.restore(target);
			for(cycl=0; cycl<=ocurrencias || all;) {
				elemento *top = srch.top();
				if(!top) break;
				if(srch.istop()) oldtarget=target;
				char *found;
				if(icase) found = stristr(target, top->m_string);
				else found = strstr(target, top->m_string);
				if(!found) {
					if(srch.istop()) break;
					else {
						target=oldtarget+1;
						srch.restore(target);
					}
				} else {
					char *new_position=0;
					elemento *last = srch.getlast();
					if(last) {
						new_position = last->m_position[cycl];
						while(1) {
							new_position++;
							new_position = strstr(new_position, last->m_string);
							if(!new_position) break;
							if(new_position>=found) break;
							last->m_position[cycl] = new_position;
						} 
						
					}
					cycl=srch.advance(found);
					target = found + top->m_len;
				}
			}
			cycl=srch.cycles();
			
			if(warn && !m_lexer.m_cifrado) {
				error("Warning: ambiguous match string", "near", "##");
			}
		
			if(ocurrencias<=cycl && ocurrencias!=0 || all && cycl!=0) {
				if(all) {
					matches += cycl;
					ocurrencias=0;
				} else matches++;
				sym = srch.fillsymb(ocurrencias);
				if(sc) sym=srch.replace(ocurrencias);

				assert(stmp->m_temp);
				delete []stmp->m_value;
				stmp->m_value = NULL;
				stmp->m_len = 0;
				
				if(sym) stmp = sym;
				
				if(!rec) break;
				if(!sc) {
					if(!m_lexer.m_cifrado) error("Warning: there is no such thing as recursive search", NULL, NULL);
					break;
				}
			} else {
				if(!sym && !quiet) error("Warning: no match found", NULL, NULL);
				if(!sym && sc) {
					sym = temporal(NULL);
					symcpy(sym, stmp);
				}
				
				break;
			}
		}
		if(entradas == MAX_RECURSIONS) {
			if(!m_lexer.m_cifrado) error("Warning: too many recursions, probably an infinite loop!", NULL, NULL);
		}
	}

	if(!sc) {
		char stmp[30];
		sprintf(stmp, "%d", matches);
		if(!sym) sym = temporal(NULL);
		else if(sym->m_temp) {
			delete []sym->m_value;
			sym->m_value = NULL;
		} else sym = temporal(NULL);
		sym->m_len = strlen(stmp);
		if(sym->m_len) sym->m_value = strdup_new(stmp);
	} else if(!sym) sym = temporal(NULL);

	return sym;
}

symbol* inter_parser::clock()
{
	char stmp[30];
	sprintf(stmp, "%ld", ::clock());
	
	symbol *sym = temporal(NULL);
	sym->m_len = strlen(stmp);
	if(sym->m_len) sym->m_value = strdup_new(stmp);
	
	return sym;
}

symbol* inter_parser::time()
{
	char tmpbuf[128]; 
	_strtime( tmpbuf );

	symbol *sym = temporal(NULL);
	sym->m_len = strlen(tmpbuf);
	sym->m_value = strdup_new(tmpbuf);
	
	return sym;
}
symbol* inter_parser::date()
{
	char tmpbuf[128]; 
    __time64_t ltime;
	_time64( &ltime );
	sprintf(tmpbuf, "%s", _ctime64( &ltime ) );

	symbol *sym = temporal(NULL);
	sym->m_len = strlen(::trim(tmpbuf));
	sym->m_value = strdup_new(::trim(tmpbuf));
	
	return sym;
}

symbol* inter_parser::len(symbol *sstr)
{
	if(sstr == NULL) return NULL;
	symbol *sym = temporal(NULL);

	char stmp[30];
	sprintf(stmp, "%d", strlen(M_VALUE(sstr)));
	sym->m_len = strlen(stmp);
	sym->m_value = strdup_new(stmp);
	return sym;
}

symbol* inter_parser::mid(symbol *sstr, symbol *sstart, symbol *slen)
{
	if(sstr == NULL) return NULL;
	if(sstart == NULL) return NULL;
	symbol *sym = temporal(NULL);
	
	int len = atoi(M_VALUE(slen));
	int start = atoi(M_VALUE(sstart));
	LPWSTR string = tsUTF8toUNICODE(M_VALUE(sstr));
	if(string) {
		int i;
		LPWSTR waux = string;
		for(i=1; i<start && *waux; i++) waux++;
		if(slen) {
			LPWSTR waux2 = waux;
			for(i=0; i<len && *waux2; i++) waux2++;
			*waux2 = L'\0';
		}
		sym->m_value = tsUNICODEtoUTF8(waux);
		sym->m_len = strlen(M_VALUE(sym));
		delete []string;
	}
	return sym;
}

symbol* inter_parser::utf82ascii(symbol *sstr)
{
	if(sstr == NULL) return NULL;
	symbol *sym = temporal(NULL);
	sym->m_value = tsUTF8toANSI(M_VALUE(sstr));
	sym->m_len = strlen(M_VALUE(sym));
	return sym;
}

symbol* inter_parser::ascii2utf8(symbol *sstr)
{
	if(sstr == NULL) return NULL;
	symbol *sym = temporal(NULL);
	sym->m_value = tsANSItoUTF8(M_VALUE(sstr));
	sym->m_len = strlen(M_VALUE(sym));
	return sym;
}

symbol* inter_parser::translate(symbol *sstr)
{
	if(sstr == NULL) return NULL;
	
	char buff[1024];
	char *p = tstranslate(M_VALUE(sstr), buff, 1024);
	symbol *sym = temporal(NULL);
	sym->m_value = strdup_new(p);
	sym->m_len = strlen(M_VALUE(sym));
	return sym;
}

symbol* inter_parser::get(symbol *surl)
{
	if(surl == NULL) return NULL;

	symbol *sym = temporal(NULL);
	symbol *agent = m_symboltable->get("#USER_AGENT#");

	sym->m_value = ::get(M_VALUE(surl), M_VALUE(agent), m_MyID);
	sym->m_len = strlen(M_VALUE(sym));
	
	return sym;
}

symbol* inter_parser::trim(symbol *sstr)
{
	if(sstr == NULL) return NULL;
	
	char *dest = NULL;
	char *aux = M_VALUE(sstr);
	while(*aux>0 && *aux<=' ' ) aux++;

	if(!*aux) return temporal(NULL);
	
	char *end = aux + strlen(aux) - 1;
	
	while(end!=aux && *end>0 && *end<=' ' ) end--;
	end++;
	
	char tmp = *end;
	*end='\0';
	if(*aux) dest = strdup_new(aux);
	*end = tmp;

	symbol *sym = temporal(dest);
	return sym;
}

symbol* inter_parser::ltrim(symbol *sstr)
{
	if(sstr == NULL) return NULL;
	
	char *dest = NULL;
	char *aux = M_VALUE(sstr);
	while(*aux>0 && *aux<=' ' ) aux++;
	if(*aux) dest = strdup_new(aux);
	
	symbol *sym = temporal(dest);
	return sym;
}

symbol* inter_parser::rtrim(symbol *sstr)
{
	if(sstr == NULL) return NULL;
	
	char *dest = NULL;
	char *aux = M_VALUE(sstr);
	char *end = aux + strlen(aux) - 1;
	
	while(end!=aux && *end>0 && *end<=' ' ) end--;
	end++;

	char tmp = *end;
	*end='\0';
	if(*aux) dest = strdup_new(aux);
	*end = tmp;

	symbol *sym = temporal(dest);
	return sym;
}

symbol* inter_parser::RatcliffObershelp(symbol *sa, symbol *sb)
{
	if(sa == NULL || sb == NULL) return NULL;

	char stmp[30];

	sprintf(stmp, "%g", ratcliff(M_VALUE(sa), M_VALUE(sb))); // Ratcliff-Obershelp patern matching algorithm

	symbol *sym = temporal(NULL);
	sym->m_len = strlen(stmp);
	if(sym->m_len) sym->m_value = strdup_new(stmp);

	return sym;
}

symbol* inter_parser::Levenshtein(symbol *sa, symbol *sb)
{
	if(sa == NULL || sb == NULL) return NULL;

	char stmp[30];

	sprintf(stmp, "%g", lev(M_VALUE(sa), M_VALUE(sb))); // Levenshtein Distance algorithm

	symbol *sym = temporal(NULL);
	sym->m_len = strlen(stmp);
	if(sym->m_len) sym->m_value = strdup_new(stmp);

	return sym;
}

symbol* inter_parser::fuzzycmp(symbol *sa, symbol *sb)
{
	if(sa == NULL || sb == NULL) return NULL;
	
	LPSTR s1 = strdup_new(M_VALUE(sa));
	LPSTR s2 = strdup_new(M_VALUE(sb));

	double FC = ::fuzzycmp(s1, s2);

	delete []s1;
	delete []s2;
	
	char stmp[30];
	sprintf(stmp, "%g", FC);

	symbol *sym = temporal(NULL);
	sym->m_len = strlen(stmp);
	if(sym->m_len) sym->m_value = strdup_new(stmp);

	return sym;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////
void inter_parser::yysyntaxerror() { }
void inter_parser::yyerror(const char *text)
{
	int len = m_lexer.getlugar() - m_lsynced;
	if(len>0) {
		char *line = new char[len+1];
		strncpy(line, m_lsynced, len);
		line[len]='\0';
		error(text, "at", line);
		delete []line;
	} else error(text, "at or before", m_lexer.yytext);
}
void inter_parser::error(const char *text, const char *atstr, const char *at, int line, int col)
{
	if(!text || !m_errdisp) return;
	if(!line) line = m_lexer.yylineno;
	if(!col) col = m_lexer.yycolnum;

	symbol *log = m_symboltable->get("#logfile#");
	ARCHIVO arch = ARCHIVO_INVALIDO;
	if(*M_VALUE(log)) {
		LPTSTR filename = tsUTF8toT(M_VALUE(log));
		arch = FileOpen(filename, _T("a"));
		delete []filename;
	}
	if(arch != ARCHIVO_INVALIDO) {
		FilePrint(arch,"\n%s (%d, %d) : %s%s%s%s%s%s\n", m_file, line, col, text, atstr?" ":"", atstr?atstr:"", at?" '":"", at?at:"", at?"'":"");
		FileClose(arch);
	}

	symbol* p = NULL;
	if(toupper(*text) == 'E') p = m_symboltable->install("@ERRORS");
	else if(toupper(*text) == 'W') p = m_symboltable->install("@WARNINGS");
	if(p) {
		double n = atof(M_VALUE(p));
		char stmp[30];
		sprintf(stmp, "%g", ++n);
	
		delete []p->m_value;
		p->m_value = NULL;
		p->m_len = strlen(stmp);
		if(p->m_len) p->m_value = strdup_new(stmp);
	}

	m_errdisp=0;
}

void inter_parser::mmerrok()
{
	m_errdisp=1;
	yyerrok();
}

void inter_parser::mmerror(char *m, int pops)
{
	yyerror(m); /*
	if (yypopping()) {
		yythrowerror(pops);
	} else { 
		yyerror(m);
	}
/**/
}
