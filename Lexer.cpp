#include <clex.h>

#line 1 "c:\\Programming\\BestLyrics\\Lexer.l"

/***************************************************************************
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

#line 21 "c:\\Programming\\BestLyrics\\Lexer.cpp"
// repeated because of possible precompiled header
#include <clex.h>

#include "Lexer.h"

/////////////////////////////////////////////////////////////////////////////
// constructor

YYLEXNAME::YYLEXNAME()
{
	yytables();
#line 65 "c:\\Programming\\BestLyrics\\Lexer.l"

#ifdef YYDEBUG
	yydebugout=gLexLogFile;
#ifdef YYLOG
	yydebug=1;
#endif
#endif
	m_file_buffer = NULL;
	yylineno = yycolnum = 1;

#line 44 "c:\\Programming\\BestLyrics\\Lexer.cpp"
}

#line 75 "c:\\Programming\\BestLyrics\\Lexer.l"
 
#line 49 "c:\\Programming\\BestLyrics\\Lexer.cpp"
#ifndef YYTEXT_SIZE
#define YYTEXT_SIZE 100
#endif
#ifndef YYUNPUT_SIZE
#define YYUNPUT_SIZE YYTEXT_SIZE
#endif

// backwards compatability with lex
#ifdef input
int YYLEXNAME::yyinput()
{
	return input();
}
#else
#define input yyinput
#endif

#ifdef output
void YYLEXNAME::yyoutput(int ch)
{
	output(ch);
}
#else
#define output yyoutput
#endif

#ifdef unput
void YYLEXNAME::yyunput(int ch)
{
	unput(ch);
}
#else
#define unput yyunput
#endif

#ifndef YYNBORLANDWARN
#ifdef __BORLANDC__
#pragma warn -rch		// <warning: unreachable code> off
#endif
#endif

int YYLEXNAME::yyaction(int action)
{
#line 99 "c:\\Programming\\BestLyrics\\Lexer.l"

// extract yylval for use later on in actions
YYSTYPE& yylval = *(YYSTYPE*)yyparserptr->yylvalptr;


#line 99 "c:\\Programming\\BestLyrics\\Lexer.cpp"
	yyreturnflg = 1;
	switch (action) {
	case 1:
		{
#line 105 "c:\\Programming\\BestLyrics\\Lexer.l"
 /* skip c++ style comments until EOL */ 
#line 106 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 2:
		{
#line 107 "c:\\Programming\\BestLyrics\\Lexer.l"
 BEGIN(COMMENT); 
#line 113 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 3:
		{
#line 108 "c:\\Programming\\BestLyrics\\Lexer.l"
 /* eat anything that's not a '*' */ 
#line 120 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 4:
		{
#line 109 "c:\\Programming\\BestLyrics\\Lexer.l"
 /* eat anything that's not a '*' & count line */ 
#line 127 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 5:
		{
#line 110 "c:\\Programming\\BestLyrics\\Lexer.l"
 /* eat up '*'s not followed by '/'s */ 
#line 134 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 6:
		{
#line 111 "c:\\Programming\\BestLyrics\\Lexer.l"
 /* eat up '*'s not followed by '/'s  & count line */ 
#line 141 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 7:
		{
#line 112 "c:\\Programming\\BestLyrics\\Lexer.l"
 BEGIN(INITIAL); 
#line 148 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 8:
		{
#line 114 "c:\\Programming\\BestLyrics\\Lexer.l"
  
#line 155 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 9:
		{
#line 115 "c:\\Programming\\BestLyrics\\Lexer.l"
 BEGIN(INITIAL); return ';'; 
#line 162 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 10:
		{
#line 116 "c:\\Programming\\BestLyrics\\Lexer.l"
 if(m_warn) { m_parser->mmerrok(); if(!m_cifrado) m_parser->error("Warning: be sure to end the multi-line string with a ';' on a blank line",NULL,NULL,yylineno,yycolnum); m_parser->mmerrok(); m_warn=false; } yyless(0); BEGIN(MLSTRING); return '.'; 
#line 169 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 11:
		{
#line 117 "c:\\Programming\\BestLyrics\\Lexer.l"
 yyless(0); BEGIN(MLSTRING); return '.'; 
#line 176 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 12:
		{
#line 119 "c:\\Programming\\BestLyrics\\Lexer.l"
 BEGIN(MLAPPEND); yylval.symbol = str(0); return STRING; 
#line 183 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 13:
		{
#line 120 "c:\\Programming\\BestLyrics\\Lexer.l"
 BEGIN(MLAPPEND); yylval.symbol = id(); return ID; 
#line 190 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 14:
		{
#line 121 "c:\\Programming\\BestLyrics\\Lexer.l"
 BEGIN(MLAPPEND); yylval.symbol = str(0); return STRING; 
#line 197 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 15:
		{
#line 122 "c:\\Programming\\BestLyrics\\Lexer.l"
 BEGIN(MLAPPEND); 
#line 204 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 16:
		{
#line 123 "c:\\Programming\\BestLyrics\\Lexer.l"
 BEGIN(MLAPPEND); yylval.symbol = str(0); return STRING; 
#line 211 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 17:
		{
#line 124 "c:\\Programming\\BestLyrics\\Lexer.l"
 BEGIN(MLAPPEND); yylval.symbol = str(0); return STRING; 
#line 218 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 18:
		{
#line 127 "c:\\Programming\\BestLyrics\\Lexer.l"
 yylval.symbol = id(); return CONSTANTE; 
#line 225 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 19:
		{
#line 128 "c:\\Programming\\BestLyrics\\Lexer.l"
 yylval.symbol = id(); return CONSTANTE; 
#line 232 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 20:
		{
#line 129 "c:\\Programming\\BestLyrics\\Lexer.l"
 yylval.symbol = id(); return CONSTANTE; 
#line 239 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 21:
		{
#line 130 "c:\\Programming\\BestLyrics\\Lexer.l"
 yylval.symbol = id(); return CONSTANTE; 
#line 246 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 22:
		{
#line 131 "c:\\Programming\\BestLyrics\\Lexer.l"
 yylval.symbol = id(); return CONSTANTE; 
#line 253 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 23:
		{
#line 132 "c:\\Programming\\BestLyrics\\Lexer.l"
 yylval.symbol = id(); return CONSTANTE; 
#line 260 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 24:
		{
#line 134 "c:\\Programming\\BestLyrics\\Lexer.l"
 return BREAK; 
#line 267 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 25:
		{
#line 135 "c:\\Programming\\BestLyrics\\Lexer.l"
 return WHILE; 
#line 274 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 26:
		{
#line 137 "c:\\Programming\\BestLyrics\\Lexer.l"
 return IF; 
#line 281 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 27:
		{
#line 138 "c:\\Programming\\BestLyrics\\Lexer.l"
 return ELSE; 
#line 288 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 28:
		{
#line 139 "c:\\Programming\\BestLyrics\\Lexer.l"
 return AND; 
#line 295 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 29:
		{
#line 140 "c:\\Programming\\BestLyrics\\Lexer.l"
 return OR; 
#line 302 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 30:
		{
#line 143 "c:\\Programming\\BestLyrics\\Lexer.l"
 m_warn=true; BEGIN(MLSTRING); return APPEND; 
#line 309 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 31:
		{
#line 144 "c:\\Programming\\BestLyrics\\Lexer.l"
 m_warn=true; BEGIN(MLSTRING); return '='; 
#line 316 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 32:
		{
#line 146 "c:\\Programming\\BestLyrics\\Lexer.l"
 yylval.symbol = str(1); return STRING; 
#line 323 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 33:
		{
#line 148 "c:\\Programming\\BestLyrics\\Lexer.l"
 yylval.symbol = str(1); return STRING; 
#line 330 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 34:
		{
#line 149 "c:\\Programming\\BestLyrics\\Lexer.l"
 m_parser->error("Error: invalid string", NULL, yytext, yylineno, yycolnum); yylval.symbol=NULL; return INVALID; 
#line 337 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 35:
		{
#line 151 "c:\\Programming\\BestLyrics\\Lexer.l"
 yylval.symbol = id(); return ID; 
#line 344 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 36:
		{
#line 152 "c:\\Programming\\BestLyrics\\Lexer.l"
 m_parser->mmerror("Error: invalid identifier"); yylval.symbol=NULL; return INVALID; 
#line 351 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 37:
		{
#line 153 "c:\\Programming\\BestLyrics\\Lexer.l"
 yylval.symbol = nstr(); return STRING; 
#line 358 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 38:
		{
#line 156 "c:\\Programming\\BestLyrics\\Lexer.l"
 yylval.symbol = nstr(); return FUNCT; 
#line 365 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 39:
		{
#line 159 "c:\\Programming\\BestLyrics\\Lexer.l"
 yylval.symbol = id(); return CONSTANTE; 
#line 372 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 40:
		{
#line 160 "c:\\Programming\\BestLyrics\\Lexer.l"
 m_parser->mmerror("Error: invalid constant"); yylval.symbol=NULL; return INVALID; 
#line 379 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 41:
		{
#line 163 "c:\\Programming\\BestLyrics\\Lexer.l"
 return INC; 
#line 386 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 42:
		{
#line 164 "c:\\Programming\\BestLyrics\\Lexer.l"
 return DEC; 
#line 393 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 43:
		{
#line 166 "c:\\Programming\\BestLyrics\\Lexer.l"
 return '+'; 
#line 400 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 44:
		{
#line 167 "c:\\Programming\\BestLyrics\\Lexer.l"
 return '-'; 
#line 407 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 45:
		{
#line 168 "c:\\Programming\\BestLyrics\\Lexer.l"
 return '*'; 
#line 414 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 46:
		{
#line 169 "c:\\Programming\\BestLyrics\\Lexer.l"
 return '/'; 
#line 421 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 47:
		{
#line 170 "c:\\Programming\\BestLyrics\\Lexer.l"
 return APPENDA; 
#line 428 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 48:
		{
#line 171 "c:\\Programming\\BestLyrics\\Lexer.l"
 return APPENDS; 
#line 435 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 49:
		{
#line 172 "c:\\Programming\\BestLyrics\\Lexer.l"
 return APPENDM; 
#line 442 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 50:
		{
#line 173 "c:\\Programming\\BestLyrics\\Lexer.l"
 return APPENDD; 
#line 449 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 51:
		{
#line 175 "c:\\Programming\\BestLyrics\\Lexer.l"
 return EQ; 
#line 456 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 52:
		{
#line 176 "c:\\Programming\\BestLyrics\\Lexer.l"
 return NE; 
#line 463 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 53:
		{
#line 177 "c:\\Programming\\BestLyrics\\Lexer.l"
 return LT; 
#line 470 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 54:
		{
#line 178 "c:\\Programming\\BestLyrics\\Lexer.l"
 return LE; 
#line 477 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 55:
		{
#line 179 "c:\\Programming\\BestLyrics\\Lexer.l"
 return GT; 
#line 484 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 56:
		{
#line 180 "c:\\Programming\\BestLyrics\\Lexer.l"
 return GE; 
#line 491 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 57:
		{
#line 182 "c:\\Programming\\BestLyrics\\Lexer.l"
 return AND; 
#line 498 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 58:
		{
#line 183 "c:\\Programming\\BestLyrics\\Lexer.l"
 return OR; 
#line 505 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 59:
		{
#line 184 "c:\\Programming\\BestLyrics\\Lexer.l"
 return AND; 
#line 512 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 60:
		{
#line 185 "c:\\Programming\\BestLyrics\\Lexer.l"
 return OR; 
#line 519 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 61:
		{
#line 186 "c:\\Programming\\BestLyrics\\Lexer.l"
 return NOT; 
#line 526 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 62:
		{
#line 188 "c:\\Programming\\BestLyrics\\Lexer.l"
 return '='; 
#line 533 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 63:
		{
#line 189 "c:\\Programming\\BestLyrics\\Lexer.l"
 return APPEND; 
#line 540 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 64:
		{
#line 190 "c:\\Programming\\BestLyrics\\Lexer.l"
 return '.'; 
#line 547 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 65:
		{
#line 191 "c:\\Programming\\BestLyrics\\Lexer.l"
 return '('; 
#line 554 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 66:
		{
#line 192 "c:\\Programming\\BestLyrics\\Lexer.l"
 return ')'; 
#line 561 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 67:
		{
#line 193 "c:\\Programming\\BestLyrics\\Lexer.l"
 return '{'; 
#line 568 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 68:
		{
#line 194 "c:\\Programming\\BestLyrics\\Lexer.l"
 return '}'; 
#line 575 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 69:
		{
#line 196 "c:\\Programming\\BestLyrics\\Lexer.l"
 return ';'; 
#line 582 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 70:
		{
#line 197 "c:\\Programming\\BestLyrics\\Lexer.l"
 return ','; 
#line 589 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 71:
		{
#line 199 "c:\\Programming\\BestLyrics\\Lexer.l"
 return '?'; 
#line 596 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 72:
		{
#line 201 "c:\\Programming\\BestLyrics\\Lexer.l"
 WHITE_RETURN(' '); 
#line 603 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 73:
		{
#line 202 "c:\\Programming\\BestLyrics\\Lexer.l"
 WHITE_RETURN(' '); 
#line 610 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 74:
		{
#line 203 "c:\\Programming\\BestLyrics\\Lexer.l"
 NEW_LINE_RETURN(); 
#line 617 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	case 75:
		{
#line 205 "c:\\Programming\\BestLyrics\\Lexer.l"
 yylval.symbol=NULL; return INVALID; 
#line 624 "c:\\Programming\\BestLyrics\\Lexer.cpp"
		}
		break;
	default:
		yyassert(0);
		break;
	}
	yyreturnflg = 0;
	return 0;
}

#ifndef YYNBORLANDWARN
#ifdef __BORLANDC__
#pragma warn .rch		// <warning: unreachable code> to the old state
#endif
#endif
#line 207 "c:\\Programming\\BestLyrics\\Lexer.l"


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

#line 901 "c:\\Programming\\BestLyrics\\Lexer.cpp"

void YYLEXNAME::yytables()
{
	yystext_size = YYTEXT_SIZE;
	yysunput_size = YYUNPUT_SIZE;

	static const yymatch_t YYNEARFAR YYBASED_CODE match[] = {
		0,
		31,
		-32,
		0
	};
	yymatch = match;

	yytransitionmax = 985;
	static const yytransition_t YYNEARFAR YYBASED_CODE transition[] = {
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 43, 1 },
		{ 46, 1 },
		{ 45, 1 },
		{ 44, 1 },
		{ 44, 1 },
		{ 66, 66 },
		{ 100, 66 },
		{ 66, 66 },
		{ 66, 66 },
		{ 66, 66 },
		{ 43, 43 },
		{ 44, 44 },
		{ 0, 48 },
		{ 0, 0 },
		{ 44, 44 },
		{ 44, 44 },
		{ 0, 0 },
		{ 128, 127 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 42, 1 },
		{ 31, 1 },
		{ 21, 1 },
		{ 22, 1 },
		{ 105, 71 },
		{ 66, 66 },
		{ 33, 1 },
		{ 87, 33 },
		{ 35, 1 },
		{ 36, 1 },
		{ 29, 1 },
		{ 27, 1 },
		{ 40, 1 },
		{ 28, 1 },
		{ 19, 1 },
		{ 9, 1 },
		{ 24, 1 },
		{ 23, 1 },
		{ 23, 1 },
		{ 23, 1 },
		{ 23, 1 },
		{ 23, 1 },
		{ 23, 1 },
		{ 23, 1 },
		{ 23, 1 },
		{ 23, 1 },
		{ 0, 127 },
		{ 39, 1 },
		{ 20, 1 },
		{ 30, 1 },
		{ 32, 1 },
		{ 41, 1 },
		{ 26, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 107, 75 },
		{ 84, 30 },
		{ 107, 75 },
		{ 85, 31 },
		{ 25, 1 },
		{ 86, 32 },
		{ 11, 1 },
		{ 15, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 18, 1 },
		{ 14, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 17, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 12, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 10, 1 },
		{ 25, 1 },
		{ 13, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 16, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 25, 1 },
		{ 37, 1 },
		{ 34, 1 },
		{ 38, 1 },
		{ 106, 72 },
		{ 57, 13 },
		{ 58, 14 },
		{ 59, 15 },
		{ 60, 16 },
		{ 61, 17 },
		{ 62, 18 },
		{ 90, 51 },
		{ 91, 52 },
		{ 92, 53 },
		{ 93, 55 },
		{ 94, 57 },
		{ 95, 58 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 96, 59 },
		{ 97, 60 },
		{ 98, 62 },
		{ 51, 10 },
		{ 109, 90 },
		{ 110, 94 },
		{ 111, 95 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 112, 96 },
		{ 113, 97 },
		{ 114, 98 },
		{ 118, 109 },
		{ 72, 72 },
		{ 119, 111 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 72, 72 },
		{ 139, 138 },
		{ 120, 112 },
		{ 121, 113 },
		{ 123, 118 },
		{ 124, 123 },
		{ 125, 124 },
		{ 126, 125 },
		{ 52, 11 },
		{ 88, 34 },
		{ 53, 11 },
		{ 79, 27 },
		{ 81, 28 },
		{ 83, 29 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 66, 20 },
		{ 67, 20 },
		{ 99, 63 },
		{ 129, 3 },
		{ 82, 28 },
		{ 80, 27 },
		{ 0, 0 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 129, 129 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 138, 138 },
		{ 132, 129 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 138, 138 },
		{ 55, 12 },
		{ 63, 19 },
		{ 65, 19 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 131, 130 },
		{ 54, 12 },
		{ 0, 19 },
		{ 0, 19 },
		{ 0, 0 },
		{ 56, 12 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 0, 130 },
		{ 0, 0 },
		{ 0, 19 },
		{ 0, 19 },
		{ 72, 22 },
		{ 0, 130 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 72, 22 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 77, 26 },
		{ 0, 0 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 77, 26 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 73 },
		{ 0, 0 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 0, 73 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 77, 77 },
		{ 0, 0 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 77, 77 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 78 },
		{ 0, 0 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 0, 78 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 25, 126 },
		{ 0, 0 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 25, 126 },
		{ 0, 134 },
		{ 23, 23 },
		{ 23, 23 },
		{ 23, 23 },
		{ 23, 23 },
		{ 23, 23 },
		{ 23, 23 },
		{ 23, 23 },
		{ 23, 23 },
		{ 23, 23 },
		{ 23, 23 },
		{ 0, 0 },
		{ 0, 101 },
		{ 0, 134 },
		{ 0, 134 },
		{ 0, 134 },
		{ 0, 134 },
		{ 0, 134 },
		{ 0, 134 },
		{ 0, 134 },
		{ 0, 134 },
		{ 0, 134 },
		{ 0, 134 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 0, 0 },
		{ 141, 7 },
		{ 71, 68 },
		{ 0, 116 },
		{ 140, 7 },
		{ 0, 0 },
		{ 0, 0 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 117 },
		{ 116, 117 },
		{ 0, 0 },
		{ 70, 68 },
		{ 70, 116 },
		{ 102, 101 },
		{ 0, 0 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 68, 104 },
		{ 0, 117 },
		{ 0, 117 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 142, 7 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 117 },
		{ 0, 117 },
		{ 0, 117 },
		{ 0, 117 },
		{ 0, 117 },
		{ 0, 117 },
		{ 103, 69 },
		{ 68, 69 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 116, 122 },
		{ 0, 74 },
		{ 0, 0 },
		{ 64, 74 },
		{ 64, 74 },
		{ 64, 74 },
		{ 64, 74 },
		{ 64, 74 },
		{ 64, 74 },
		{ 64, 74 },
		{ 64, 74 },
		{ 64, 74 },
		{ 64, 74 },
		{ 0, 0 },
		{ 116, 117 },
		{ 71, 69 },
		{ 71, 69 },
		{ 69, 68 },
		{ 117, 116 },
		{ 0, 0 },
		{ 144, 144 },
		{ 0, 117 },
		{ 0, 117 },
		{ 0, 117 },
		{ 71, 69 },
		{ 71, 69 },
		{ 71, 69 },
		{ 71, 69 },
		{ 71, 69 },
		{ 71, 69 },
		{ 49, 9 },
		{ 0, 0 },
		{ 116, 117 },
		{ 0, 0 },
		{ 0, 0 },
		{ 48, 9 },
		{ 116, 117 },
		{ 0, 0 },
		{ 116, 117 },
		{ 0, 0 },
		{ 116, 117 },
		{ 0, 0 },
		{ 122, 117 },
		{ 144, 144 },
		{ 99, 99 },
		{ 115, 99 },
		{ 99, 99 },
		{ 99, 99 },
		{ 99, 99 },
		{ 50, 9 },
		{ 0, 0 },
		{ 68, 69 },
		{ 0, 0 },
		{ 89, 89 },
		{ 46, 89 },
		{ 89, 89 },
		{ 89, 89 },
		{ 89, 89 },
		{ 71, 69 },
		{ 71, 69 },
		{ 71, 69 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 99, 99 },
		{ 0, 0 },
		{ 68, 69 },
		{ 145, 144 },
		{ 0, 0 },
		{ 0, 0 },
		{ 68, 69 },
		{ 0, 0 },
		{ 68, 69 },
		{ 89, 89 },
		{ 68, 69 },
		{ 74, 76 },
		{ 104, 69 },
		{ 76, 76 },
		{ 76, 76 },
		{ 76, 76 },
		{ 76, 76 },
		{ 76, 76 },
		{ 76, 76 },
		{ 76, 76 },
		{ 76, 76 },
		{ 76, 76 },
		{ 76, 76 },
		{ 108, 108 },
		{ 108, 108 },
		{ 108, 108 },
		{ 108, 108 },
		{ 108, 108 },
		{ 108, 108 },
		{ 108, 108 },
		{ 108, 108 },
		{ 108, 108 },
		{ 108, 108 },
		{ 75, 76 },
		{ 75, 76 },
		{ 135, 5 },
		{ 0, 133 },
		{ 0, 0 },
		{ 136, 5 },
		{ 0, 133 },
		{ 100, 100 },
		{ 0, 0 },
		{ 100, 100 },
		{ 100, 100 },
		{ 100, 100 },
		{ 115, 115 },
		{ 0, 0 },
		{ 115, 115 },
		{ 115, 115 },
		{ 115, 115 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 134, 5 },
		{ 0, 133 },
		{ 0, 0 },
		{ 100, 100 },
		{ 0, 0 },
		{ 75, 76 },
		{ 75, 76 },
		{ 0, 0 },
		{ 115, 115 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 137, 5 },
		{ 0, 133 }
	};
	yytransition = transition;

	static const yystate_t YYNEARFAR YYBASED_CODE state[] = {
		{ 0, 0, 0 },
		{ -47, 1, 0 },
		{ 1, 0, 0 },
		{ 127, 199, 0 },
		{ 3, 0, 0 },
		{ 133, 924, 0 },
		{ 5, 0, 0 },
		{ -143, 756, 0 },
		{ 7, 0, 0 },
		{ 32, 820, 46 },
		{ 126, 52, 38 },
		{ 126, 114, 38 },
		{ 126, 201, 38 },
		{ 126, 14, 38 },
		{ 126, 32, 38 },
		{ 126, 16, 38 },
		{ 126, 27, 38 },
		{ 126, 30, 38 },
		{ 126, 25, 38 },
		{ 74, 244, 64 },
		{ 63, 178, 53 },
		{ 68, 0, 75 },
		{ 73, 251, 36 },
		{ 76, 685, 37 },
		{ 76, 0, 37 },
		{ 126, 0, 38 },
		{ 78, 309, 40 },
		{ 32, 182, 43 },
		{ 32, 181, 44 },
		{ 32, 166, 45 },
		{ 32, 32, 62 },
		{ 32, 34, 61 },
		{ 0, 36, 55 },
		{ 0, 2, 59 },
		{ 0, 99, 60 },
		{ 0, 0, 65 },
		{ 0, 0, 66 },
		{ 0, 0, 67 },
		{ 0, 0, 68 },
		{ 0, 0, 69 },
		{ 0, 0, 70 },
		{ 0, 0, 71 },
		{ 89, 0, 72 },
		{ 44, 11, 72 },
		{ 89, 12, 73 },
		{ 89, 0, 75 },
		{ 0, 0, 74 },
		{ 0, 0, 75 },
		{ -48, 12, 1 },
		{ 0, 0, 2 },
		{ 0, 0, 50 },
		{ 126, 35, 38 },
		{ 126, 27, 38 },
		{ 126, 36, 38 },
		{ 126, 0, 20 },
		{ 126, 35, 38 },
		{ 126, 0, 29 },
		{ 126, 21, 38 },
		{ 126, 31, 38 },
		{ 126, 49, 38 },
		{ 126, 46, 38 },
		{ 126, 0, 26 },
		{ 126, 37, 38 },
		{ 0, 180, 0 },
		{ 74, 0, 37 },
		{ 0, 0, 63 },
		{ 101, 6, -1 },
		{ 0, 0, 54 },
		{ -68, 757, 0 },
		{ 104, 791, 0 },
		{ 0, 0, 33 },
		{ -71, 3, 0 },
		{ 138, 92, 0 },
		{ -73, 384, 36 },
		{ 76, 787, 0 },
		{ 108, 49, 0 },
		{ 108, 864, 0 },
		{ 134, 459, 39 },
		{ -78, 534, 40 },
		{ 0, 0, 41 },
		{ 0, 0, 47 },
		{ 0, 0, 42 },
		{ 0, 0, 48 },
		{ 0, 0, 49 },
		{ 0, 0, 51 },
		{ 0, 0, 52 },
		{ 0, 0, 56 },
		{ 0, 0, 57 },
		{ 0, 0, 58 },
		{ 115, 876, 0 },
		{ 126, 37, 38 },
		{ 126, 0, 19 },
		{ 126, 0, 28 },
		{ 126, 0, 21 },
		{ 126, 54, 38 },
		{ 126, 41, 38 },
		{ 126, 86, 38 },
		{ 126, 76, 38 },
		{ 126, 84, 38 },
		{ 115, 867, 30 },
		{ 115, 930, 31 },
		{ -101, 734, -2 },
		{ 0, 0, 32 },
		{ 116, 0, 34 },
		{ 71, 707, 0 },
		{ 0, 0, 34 },
		{ 0, 0, 35 },
		{ 108, 0, 0 },
		{ 0, 874, 37 },
		{ 126, 72, 38 },
		{ 126, 0, 22 },
		{ 126, 87, 38 },
		{ 126, 109, 38 },
		{ 126, 116, 38 },
		{ 126, 0, 27 },
		{ 0, 935, 30 },
		{ -116, 758, 0 },
		{ 122, 754, 0 },
		{ 126, 103, 38 },
		{ 126, 0, 23 },
		{ 126, 0, 24 },
		{ 126, 0, 25 },
		{ 108, 730, 0 },
		{ 126, 114, 38 },
		{ 126, 102, 38 },
		{ 126, 120, 38 },
		{ 134, 609, 18 },
		{ -127, 17, 3 },
		{ 0, 0, 4 },
		{ 130, 229, 5 },
		{ -130, 300, 5 },
		{ 0, 0, 6 },
		{ 0, 0, 7 },
		{ -133, 925, 12 },
		{ 138, 697, 16 },
		{ 0, 0, 14 },
		{ 0, 0, 15 },
		{ 0, 0, 17 },
		{ 122, 180, 0 },
		{ 0, 0, 13 },
		{ 0, 0, 8 },
		{ 144, 0, 11 },
		{ 0, 0, 10 },
		{ 0, 0, 11 },
		{ 0, 843, 0 },
		{ 0, 0, 9 }
	};
	yystate = state;

	static const yybackup_t YYNEARFAR YYBASED_CODE backup[] = {
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		1,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0
	};
	yybackup = backup;
}
