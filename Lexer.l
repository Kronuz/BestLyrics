%{
/***************************************************************************
Uses Bumble-Bee ParGen v1.13

Lexical analyser for a simple calculator. The lexical analyser is
implemented using a C++ class. This is specified by selecting the -Tcpp
option in ALex (the "C++" selection from the Target Language combo box in
the ALex Options dialog box).
***************************************************************************/

#include "bestlyrics.h"

#include "parser.h"
#include "crypt.h"

#define WHITE_RETURN(x) 		/* do nothing */
#define NEW_LINE_RETURN() 		WHITE_RETURN('\n')
%}

// include file
%include {
// forward references
#define hex2bin(h) ((h>='a'&&h<='f')?(h-'a'+10):((h>='A'&&h<='F')?(h-'A'+10):((h>='0'&&h<='9')?h-'0':-1)))
#define oct2bin(h) ((h>='0'&&h<='7')?h-'0':-1)

class inter_parser;
class symboltabe;
}

// lexical analyser name
%name inter_lexer

// class definition
{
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
}

// constructor
{
#ifdef YYDEBUG
	yydebugout=gLexLogFile;
#ifdef YYLOG
	yydebug=1;
#endif
#endif
	m_file_buffer = NULL;
	yylineno = yycolnum = 1;
}
 
// macros
simple_escape [abfnrtv"#\\]
octal_escape  [0-7]{1,2}|[0-3][0-7]{1,2}
hex_escape "x"[0-9a-fA-F]+[0-9a-fA-F]?

escape_sequence [\\]({simple_escape}|{octal_escape}|{hex_escape})

string ([^"\n\\]|{escape_sequence})*
mlstring [^#;\n\r]*

identifier [a-zA-Z_][0-9a-zA-Z_]*

exponent ([dDeE][-+]?[0-9]+)
floating (([0-9]*("."[0-9]+){exponent}?)|([0-9]+("."[0-9]*)?{exponent}))
decimal (([1-9][0-9]*)|([0-9]))
number ({decimal}|{floating})
whites ([ ]|[\t]|[\v]|[\r]|[\f])

%x COMMENT
%x MLSTRING
%x MLAPPEND

%%
%{
// extract yylval for use later on in actions
YYSTYPE& yylval = *(YYSTYPE*)yyparserptr->yylvalptr;

%}
// Comments:
"//"[^\n]*							{ /* skip c++ style comments until EOL */ }

"/*"         						{ BEGIN(COMMENT); }
<COMMENT>[^*\n]*					{ /* eat anything that's not a '*' */ }
<COMMENT>[^*\n]*\n      			{ /* eat anything that's not a '*' & count line */ }
<COMMENT>"*"+[^*/\n]*				{ /* eat up '*'s not followed by '/'s */ }
<COMMENT>"*"+[^*/\n]*\n 			{ /* eat up '*'s not followed by '/'s  & count line */ }
<COMMENT>"*"+"/"        			{ BEGIN(INITIAL); }

<MLAPPEND>"\r"						{  }
<MLAPPEND>"\n"([ ]|[\t])*";"		{ BEGIN(INITIAL); return ';'; }
<MLAPPEND>";"						{ if(m_warn) { m_parser->mmerrok(); if(!m_cifrado) m_parser->error("Warning: be sure to end the multi-line string with a ';' on a blank line",NULL,NULL,yylineno,yycolnum); m_parser->mmerrok(); m_warn=false; } yyless(0); BEGIN(MLSTRING); return '.'; }
<MLAPPEND>.|"\n"					{ yyless(0); BEGIN(MLSTRING); return '.'; }

<MLSTRING>{mlstring}				{ BEGIN(MLAPPEND); yylval.symbol = str(0); return STRING; }
<MLSTRING>"#"{identifier}"#"		{ BEGIN(MLAPPEND); yylval.symbol = id(); return ID; }
<MLSTRING>"\n"						{ BEGIN(MLAPPEND); yylval.symbol = str(0); return STRING; }
<MLSTRING>"\r"						{ BEGIN(MLAPPEND); }
<MLSTRING>"#"						{ BEGIN(MLAPPEND); yylval.symbol = str(0); return STRING; }
<MLSTRING>";"						{ BEGIN(MLAPPEND); yylval.symbol = str(0); return STRING; }

// keywords
"recursive"							{ yylval.symbol = id(); return CONSTANTE; }
"all"								{ yylval.symbol = id(); return CONSTANTE; }
"on"								{ yylval.symbol = id(); return CONSTANTE; }
"off"								{ yylval.symbol = id(); return CONSTANTE; }
"true"								{ yylval.symbol = id(); return CONSTANTE; }
"false"								{ yylval.symbol = id(); return CONSTANTE; }

"break"								{ return BREAK; }
"while"								{ return WHILE; }

"if"								{ return IF; }
"else"								{ return ELSE; }
"and"     							{ return AND; }
"or"   								{ return OR; }

// string
".<<"{whites}*[\n]?{whites}*		{ m_warn=true; BEGIN(MLSTRING); return APPEND; }
"<<"{whites}*[\n]?{whites}*			{ m_warn=true; BEGIN(MLSTRING); return '='; }

"<<"[^\n;]*/";"						{ yylval.symbol = str(1); return STRING; }

["]{string}["]     					{ yylval.symbol = str(1); return STRING; }
["][^"]*["]							{ m_parser->error("Error: invalid string", NULL, yytext, yylineno, yycolnum); yylval.symbol=NULL; return INVALID; }

"#"{identifier}"#"					{ yylval.symbol = id(); return ID; }
"#"[^0-9a-zA-Z_]*					{ m_parser->mmerror("Error: invalid identifier"); yylval.symbol=NULL; return INVALID; }
{number}							{ yylval.symbol = nstr(); return STRING; }

// function
{identifier}						{ yylval.symbol = nstr(); return FUNCT; }

// constant
"@"{identifier}						{ yylval.symbol = id(); return CONSTANTE; }
"@"[^0-9a-zA-Z_]*					{ m_parser->mmerror("Error: invalid constant"); yylval.symbol=NULL; return INVALID; }

// operators
"++"								{ return INC; }
"--"								{ return DEC; }

"+"									{ return '+'; }
"-"									{ return '-'; }
"*"									{ return '*'; }
"/"									{ return '/'; }
"+="								{ return APPENDA; }
"-="								{ return APPENDS; }
"*="								{ return APPENDM; }
"/="								{ return APPENDD; }

"=="     							{ return EQ; }
"!="     							{ return NE; }
"<"      							{ return LT; }
"<="    							{ return LE; }
">"     							{ return GT; }
">="   								{ return GE; }

"&&"     							{ return AND; }
"||"   								{ return OR; }
"&"     							{ return AND; }
"|"   								{ return OR; }
"!"     							{ return NOT; }

"="									{ return '='; }
".="								{ return APPEND; }
"."									{ return '.'; }
"("									{ return '('; }
")"									{ return ')'; }
"{"									{ return '{'; }
"}"									{ return '}'; }

";"									{ return ';'; }
","									{ return ','; }

"?"									{ return '?'; }

[ ]|[\t]+							{ WHITE_RETURN(' '); }
([\t]|[\r]|[\f])+   				{ WHITE_RETURN(' '); }
{whites}*"\n"						{ NEW_LINE_RETURN(); }

.         							{ yylval.symbol=NULL; return INVALID; }

%%

/////////////////////////////////////////////////////////////////////////////
// inter_lexer commands
int inter_lexer::codegoto(int line, int col)
{
	int linea=1;
	char *aux = m_file_buffer + 1;
	while(*aux) {
		if(*aux++ == '\n') if(++linea == line) break;
	}
	if(linea == line) {
		yylineno = linea;
		yycolnum = col;
		m_lugar = aux + col - 1;
		return 1;
	}
	
	return 0;
}

int inter_lexer::yyinput()
{
	assert(m_lugar >= m_file_buffer);
	assert(m_lugar <= m_end);

	if(*m_lugar == '\n') { yylineno++; yycolnum = 1; }
	else yycolnum++;
	if(!*m_lugar) return -1;
	return (int)((unsigned char)(*m_lugar++));
}
void inter_lexer::yyunput(int ch)
{
	assert(m_lugar > m_file_buffer);
	assert(m_lugar <= m_end);

	if((char)ch == '\n') { yylineno--; yycolnum = 1; }
	else yycolnum--;
	*--m_lugar = (char)(ch&0xff);
}

inter_lexer::~inter_lexer()
{
	delete []m_file_buffer;
}

void inter_lexer::replace(LPSTR *code, LPSTR *lugar1, LPSTR *lugar2, LPSTR file)
{
	LPSTR file_buffer = NULL;
	size_t filesize = 0;
	
	TCHAR filename[_MAX_PATH];
	
	LPTSTR tfile = tsUTF8toT(trim(file));
	wsprintf(filename, _T("%s%s"), CacheDir, tfile);
	delete []tfile;
	
	size_t sectionA = (*lugar1-*code);
	LPSTR code_end = strchr(*lugar2, '\0');
	size_t sectionB = (code_end-*lugar2);

	if(_stricmp(m_parser->m_file, trim(file))) {
		ARCHIVO arch = FileOpen(filename, _T("rb"));
		if(arch != ARCHIVO_INVALIDO) {
			filesize = FileGetSize(arch);
		
			size_t fullsize = filesize + sectionA + sectionB;
			if(fullsize <= MAX_FILESIZE) {
				file_buffer = new char[filesize+1];
				int r = FileRead(file_buffer, filesize, arch);
				FileClose(arch);
				file_buffer[r] = '\0';
				if(!strncmp(file_buffer, "%site", 5)) {
					char *dec = decifra(file_buffer);
					delete []file_buffer;
					file_buffer = dec;
				}
				if(file_buffer) {
					filesize = strlen(trim(file_buffer));
					fullsize = filesize + sectionA + sectionB;
					
					LPSTR new_buffer = new char[fullsize + 1];
					new_buffer[fullsize] = '\0';
					
					memcpy(new_buffer, *code, sectionA);
					memcpy(new_buffer+sectionA, trim(file_buffer), filesize);
					memcpy(new_buffer+sectionA+filesize, *lugar2, sectionB);
				
					delete []file_buffer;
					file_buffer = expand(new_buffer);
				}
			}
		}
	}
	if(!file_buffer) {
		file_buffer = new char[sectionA + sectionB + 1];
		memcpy(file_buffer, *code, sectionA);
		memcpy(file_buffer+sectionA, *lugar2, sectionB);
		filesize = 0;
	}
	assert(file_buffer);
	delete []*code;
	*code = file_buffer;
	*lugar1 = file_buffer + sectionA;
	*lugar2 = file_buffer + sectionA + filesize;
	
}

LPSTR inter_lexer::expand(LPSTR code)
{
	LPSTR call, call_end, file;
	call = code;
	while(true) {
		call = stristr(call, "#insert <");
		if(call) {
			call_end = strchr(call, '>');
			if(call_end) {
				*call_end++ = '\0';
				file = strdup_new(call + 9);
				replace(&code, &call, &call_end, file);
				delete []file;
			}
		} else break;
	} 
	return code;
}


int inter_lexer::create(inter_parser* parser, symboltable* symboltable, LPTSTR file)
{
	assert(parser != NULL);
	assert(symboltable != NULL);
	assert(file != NULL);
	
	yyin = NULL;
	m_cifrado = false;
	ARCHIVO arch = FileOpen(file, _T("rb"));
	if(arch == ARCHIVO_INVALIDO) return 0;

	m_parser = parser;
	m_symboltable = symboltable;
	
	size_t filesize = FileGetSize(arch);
	if(filesize > MAX_FILESIZE) filesize = MAX_FILESIZE;
	m_file_buffer = new char[filesize+1];
	int r = FileRead(m_file_buffer, filesize, arch);
	FileClose(arch);

	m_file_buffer[r] = '\0';
	if(!strncmp(m_file_buffer, "%site", 5)) {
		char *dec = decifra(m_file_buffer);
		delete []m_file_buffer;
		m_file_buffer = dec;
		m_cifrado = true;
	}
	if(!m_cifrado) gCertify = false;
	
	if(!m_file_buffer) return 0;
	
	m_file_buffer = expand(m_file_buffer);
	
	m_lugar = m_file_buffer;
	m_end = m_lugar + strlen(m_lugar);
		
	return yycreate(m_parser);
}

/////////////////////////////////////////////////////////////////////////////
// inter_lexer attribute commands
void inter_lexer::terminate()
{
//	if(yyin) FileClose(yyin);
}

symbol* inter_lexer::str(int trim) const
{
//	if(m_parser->m_skip != 0) return m_parser->temporal(NULL);
	char *end = yytext + yyleng - trim;
	char *o = yytext + trim;
	char *s = new char[yyleng + 1 - trim*2];
	char *d = s;
	int escs=0;

	while(*o) {
		if(*o=='\\') {
			escs=1;
			o++;
			assert(*o != '\0');
			if(*o=='\\') *d='\\';
			else if(*o=='#') *d='#';
			else if(*o=='"') *d='"';
			else if(*o=='v') *d='\v';
			else if(*o=='t') *d='\t';
			else if(*o=='r') *d='\r';
			else if(*o=='n') *d='\n';
			else if(*o=='f') *d='\f';
			else if(*o=='b') *d='\b';
			else if(*o=='a') *d='\a';
			else if(*o=='x') {
				assert(*(o+1) != '\0');
				int ha = hex2bin(*(o+1));
				int hb = hex2bin(*(o+2));
				*d=(char)(((hb!=-1)?(ha<<4):ha)|((hb!=-1)?hb:0)&0xff);
				if(ha!=-1) o++;
				if(hb!=-1) o++;
			} else if(*o>='0' && *o<='7') {
				assert(*(o+1) != '\0');
				int oa=-1, ob=-1, oc=-1;
				oa = oct2bin(*o);
				if(oa!=-1) ob = oct2bin(*(o+1));
				if(ob!=-1 && oa<=3) oc = oct2bin(*(o+2));
				if(ob!=-1) { oa<<=3; o++; }
				else ob=0;
				if(oc!=-1) { oa<<=3; ob<<=3; o++; }
				else oc=0;
				*d = (char)((oa|ob|oc)&0xff);
			}
			else {
				*d++='\\';
				if(o == end) break;
				*d=*o;
			}
		} else { 
			if(o == end) break;
			*d=*o;
		}
		o++;
		d++;
	}
	*d='\0';
	
	symbol *sym = m_parser->temporal(NULL);
	sym->m_len = strlen(s);
	if(sym->m_len) sym->m_value = s;
	else delete []s;

	assert(sym->m_len <= (size_t)yyleng-trim*2);

	return sym;
}

symbol* inter_lexer::nstr() const
{
//	if(m_parser->m_skip != 0) return m_parser->temporal(NULL);
	char *s = NULL;
	if(yyleng) s = strdup_new(yytext);

	symbol *sym = m_parser->temporal(NULL);
	sym->m_value = s;
	sym->m_len = yyleng;
	assert(sym->m_len==strlen(M_VALUE(sym)));
	return sym;
}

symbol* inter_lexer::id() const
{
	symbol* p = m_symboltable->install(yytext);
	return p;
}
