#include <cyacc.h>

#line 1 "c:\\Programming\\BestLyrics\\Parser.y"

/****************************************************************************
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

#line 29 "c:\\Programming\\BestLyrics\\Parser.cpp"
// repeated because of possible precompiled header
#include <cyacc.h>

#include "Parser.h"

/////////////////////////////////////////////////////////////////////////////
// constructor

YYPARSENAME::YYPARSENAME()
{
	yytables();
#line 191 "c:\\Programming\\BestLyrics\\Parser.y"

#ifdef YYDEBUG
	yydebugout=gParLogFile;
#ifdef YYLOG
	yydebug=1;
#endif
#endif

#line 50 "c:\\Programming\\BestLyrics\\Parser.cpp"
}

#ifndef YYSTYPE
#define YYSTYPE int
#endif
#ifndef YYSTACK_SIZE
#define YYSTACK_SIZE 100
#endif

// yyattribute
#ifdef YYDEBUG
void YYFAR* YYPARSENAME::yyattribute1(int index) const
{
	YYSTYPE YYFAR* p = &((YYSTYPE YYFAR*)yyattributestackptr)[yytop + index];
	return p;
}
#define yyattribute(index) (*(YYSTYPE YYFAR*)yyattribute1(index))
#else
#define yyattribute(index) (((YYSTYPE YYFAR*)yyattributestackptr)[yytop + (index)])
#endif

#ifdef YYDEBUG
void YYPARSENAME::yyinitdebug(void YYFAR** p, int count) const
{
	yyassert(p != NULL);
	yyassert(count >= 1);

	YYSTYPE YYFAR** p1 = (YYSTYPE YYFAR**)p;
	for (int i = 0; i < count; i++) {
		p1[i] = &((YYSTYPE YYFAR*)yyattributestackptr)[yytop + i - (count - 1)];
	}
}
#endif

void YYPARSENAME::yyaction(int action)
{
	switch (action) {
	case 0:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 203 "c:\\Programming\\BestLyrics\\Parser.y"
 mmerrok(); 
#line 97 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 1:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[2];
			yyinitdebug((void YYFAR**)yya, 2);
#endif
			{
#line 208 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = yyattribute(1 - 1).symbol; synchgoto(); 
#line 110 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 2:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[2];
			yyinitdebug((void YYFAR**)yya, 2);
#endif
			{
#line 210 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = yyattribute(1 - 1).symbol; synchgoto(); 
#line 123 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 3:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 214 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = yyattribute(2 - 3).symbol; 
#line 136 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 4:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[2];
			yyinitdebug((void YYFAR**)yya, 2);
#endif
			{
#line 216 "c:\\Programming\\BestLyrics\\Parser.y"
 synchgoto(); 
#line 149 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 5:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[2];
			yyinitdebug((void YYFAR**)yya, 2);
#endif
			{
#line 217 "c:\\Programming\\BestLyrics\\Parser.y"
 synchgoto(); 
#line 162 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 6:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 221 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = yyattribute(2 - 2).symbol; 
#line 175 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 7:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 224 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = state(yyattribute(1 - 2).symbol); synchgoto(); 
#line 188 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 8:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 225 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: syntax error", 0); 
#line 201 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 9:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[2];
			yyinitdebug((void YYFAR**)yya, 2);
#endif
			{
#line 230 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = whilebreak(); 
#line 214 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 10:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 233 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = whileend(); 
#line 227 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 11:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 234 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: invalid 'while' statement", 0); 
#line 240 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 12:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 237 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = ifend(); 
#line 253 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 13:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[6];
			yyinitdebug((void YYFAR**)yya, 6);
#endif
			{
#line 238 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = ifend(); 
#line 266 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 14:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 239 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: invalid 'if' statement", 0); 
#line 279 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 15:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[2];
			yyinitdebug((void YYFAR**)yya, 2);
#endif
			{
#line 242 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = ifsw(yyattribute(1 - 1).symbol); 
#line 292 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 16:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 245 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = ifbegin(yyattribute(2 - 3).symbol); 
#line 305 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 17:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 246 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = ifbegin(NULL); mmerror("Error: invalid selection statement", 0); 
#line 318 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 18:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 247 "c:\\Programming\\BestLyrics\\Parser.y"
 mmerror("Error: missing ')'", 0); yythrowerror(1); 
#line 331 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 19:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 250 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = whilebegin(yyattribute(2 - 3).symbol); 
#line 344 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 20:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 251 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = whilebegin(NULL); mmerror("Error: invalid selection statement", 0); 
#line 357 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 21:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 252 "c:\\Programming\\BestLyrics\\Parser.y"
 mmerror("Error: missing ')'", 0); yythrowerror(1); 
#line 370 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 22:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 256 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = assign(yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 383 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 23:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 257 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: invalid expression"); 
#line 396 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 24:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 259 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = append(yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 409 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 25:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 260 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = appendX('+', yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 422 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 26:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 261 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = appendX('-', yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 435 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 27:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 262 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = appendX('*', yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 448 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 28:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 263 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = appendX('/', yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 461 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 29:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 264 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: invalid expression"); 
#line 474 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 30:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 265 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: invalid expression"); 
#line 487 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 31:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 266 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: invalid expression"); 
#line 500 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 32:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 267 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: invalid expression"); 
#line 513 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 33:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 268 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: invalid expression"); 
#line 526 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 34:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 270 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = cmpX(OR, yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 539 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 35:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 271 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = cmpX(AND, yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 552 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 36:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 272 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = cmpX(EQ, yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 565 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 37:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 273 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = cmpX(NE, yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 578 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 38:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 274 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = cmpX(LT, yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 591 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 39:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 275 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = cmpX(LE, yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 604 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 40:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 276 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = cmpX(GT, yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 617 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 41:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 277 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = cmpX(GE, yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 630 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 42:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 279 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = operaX('+', yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 643 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 43:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 280 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = operaX('-', yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 656 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 44:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 281 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = operaX('*', yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 669 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 45:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 282 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = operaX('/', yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 682 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 46:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 283 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = concat(yyattribute(1 - 3).symbol, yyattribute(3 - 3).symbol); 
#line 695 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 47:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 284 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: invalid expression"); 
#line 708 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 48:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 285 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: invalid expression"); 
#line 721 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 49:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 286 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: invalid expression"); 
#line 734 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 50:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 287 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: invalid expression"); 
#line 747 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 51:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 288 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: invalid expression"); 
#line 760 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 52:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 290 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = yyattribute(2 - 3).symbol; 
#line 773 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 53:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 291 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("Error: missing ')'"); 
#line 786 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 54:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 293 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = cmpX(NOT, yyattribute(2 - 2).symbol, NULL); 
#line 799 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 55:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 294 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = operaX(UMINUS, yyattribute(2 - 2).symbol, NULL); 
#line 812 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 56:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 295 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = NULL; mmerror("invalid expression"); 
#line 825 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 57:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 296 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = operaX(INCL, yyattribute(1 - 2).symbol, NULL); 
#line 838 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 58:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 297 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = operaX(DECL, yyattribute(1 - 2).symbol, NULL); 
#line 851 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 59:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 298 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = operaX(INC, yyattribute(2 - 2).symbol, NULL); 
#line 864 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 60:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 299 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = operaX(DEC, yyattribute(2 - 2).symbol, NULL); 
#line 877 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 61:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[2];
			yyinitdebug((void YYFAR**)yya, 2);
#endif
			{
#line 304 "c:\\Programming\\BestLyrics\\Parser.y"
 mmerror("Error: Invalid expression"); yythrowerror(0); 
#line 890 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 62:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 305 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).symbol = dispatch(yyattribute(1 - 2).symbol, yyattribute(2 - 2).args); 
#line 903 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 63:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[3];
			yyinitdebug((void YYFAR**)yya, 3);
#endif
			{
#line 309 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).args = (LPPARAMS)-1; 
#line 916 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 64:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 310 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).args = yyattribute(2 - 3).args; 
#line 929 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 65:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[5];
			yyinitdebug((void YYFAR**)yya, 5);
#endif
			{
#line 311 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).args = addparam(yyattribute(2 - 4).args, (symbol *)-1); 
#line 942 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 66:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 312 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).args = NULL; delete yyattribute(2 - 3).args; mmerror("Error: missing ')'"); 
#line 955 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 67:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[5];
			yyinitdebug((void YYFAR**)yya, 5);
#endif
			{
#line 313 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).args = NULL; delete yyattribute(2 - 4).args; mmerror("Error: missing ')'"); 
#line 968 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 68:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 317 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).args = NULL; delete yyattribute(1 - 3).args; 
#line 981 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 69:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[4];
			yyinitdebug((void YYFAR**)yya, 4);
#endif
			{
#line 318 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).args = addparam(yyattribute(1 - 3).args, yyattribute(3 - 3).symbol); 
#line 994 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	case 70:
		{
#ifdef YYDEBUG
			YYSTYPE YYFAR* yya[2];
			yyinitdebug((void YYFAR**)yya, 2);
#endif
			{
#line 319 "c:\\Programming\\BestLyrics\\Parser.y"
 (*(YYSTYPE YYFAR*)yyvalptr).args = addparam(NULL, yyattribute(1 - 1).symbol); 
#line 1007 "c:\\Programming\\BestLyrics\\Parser.cpp"
			}
		}
		break;
	default:
		yyassert(0);
		break;
	}
}
#line 325 "c:\\Programming\\BestLyrics\\Parser.y"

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

#line 2495 "c:\\Programming\\BestLyrics\\Parser.cpp"
void YYPARSENAME::yytables()
{
	yyattribute_size = sizeof(YYSTYPE);
	yysstack_size = YYSTACK_SIZE;

#ifdef YYDEBUG
	static const yysymbol_t YYNEARFAR YYBASED_CODE symbol[] = {
		{ "$end", 0 },
		{ "\'(\'", 40 },
		{ "\')\'", 41 },
		{ "\'*\'", 42 },
		{ "\'+\'", 43 },
		{ "\',\'", 44 },
		{ "\'-\'", 45 },
		{ "\'.\'", 46 },
		{ "\'/\'", 47 },
		{ "\';\'", 59 },
		{ "\'=\'", 61 },
		{ "\'\?\'", 63 },
		{ "\'{\'", 123 },
		{ "\'}\'", 125 },
		{ "error", 256 },
		{ "INVALID", 257 },
		{ "CONSTANTE", 258 },
		{ "STRING", 259 },
		{ "ID", 260 },
		{ "FUNCT", 261 },
		{ "IF", 262 },
		{ "ELSE", 263 },
		{ "WHILE", 264 },
		{ "INC", 265 },
		{ "DEC", 266 },
		{ "BREAK", 267 },
		{ "AND", 268 },
		{ "OR", 269 },
		{ "APPEND", 270 },
		{ "APPENDA", 271 },
		{ "APPENDS", 272 },
		{ "APPENDM", 273 },
		{ "APPENDD", 274 },
		{ "NOT", 275 },
		{ "EQ", 276 },
		{ "NE", 277 },
		{ "LT", 278 },
		{ "LE", 279 },
		{ "GT", 280 },
		{ "GE", 281 },
		{ "UMINUS", 282 },
		{ "INCL", 283 },
		{ "DECL", 284 },
		{ "LOWER_THAN_ELSE", 285 },
		{ NULL, 0 }
	};
	yysymbol = symbol;

	static const char* const YYNEARFAR YYBASED_CODE rule[] = {
		"$accept: program",
		"program: program statement",
		"program:",
		"statement: compound_statement",
		"statement: selection_statement",
		"statement: expression_statement",
		"statement: iteration_statement",
		"compound_statement: statement_start statement_list_opt statement_end",
		"statement_start: \'{\'",
		"statement_end: \'}\'",
		"statement_list_opt:",
		"statement_list_opt: statement_list_opt statement",
		"expression_statement: expression_opt \';\'",
		"expression_statement: error \';\'",
		"expression_opt:",
		"expression_opt: expr",
		"expression_opt: BREAK",
		"iteration_statement: WHILE whilecmp statement",
		"iteration_statement: WHILE error",
		"selection_statement: IF ifcmp ifblock",
		"selection_statement: IF ifcmp ifblock ELSE statement",
		"selection_statement: IF error",
		"ifblock: statement",
		"ifcmp: \'(\' expr \')\'",
		"ifcmp: \'(\' error \')\'",
		"ifcmp: \'(\' expr error",
		"whilecmp: \'(\' expr \')\'",
		"whilecmp: \'(\' error \')\'",
		"whilecmp: \'(\' expr error",
		"expr: ID \'=\' expr",
		"expr: ID \'=\' error",
		"expr: ID APPEND expr",
		"expr: ID APPENDA expr",
		"expr: ID APPENDS expr",
		"expr: ID APPENDM expr",
		"expr: ID APPENDD expr",
		"expr: ID APPEND error",
		"expr: ID APPENDA error",
		"expr: ID APPENDS error",
		"expr: ID APPENDM error",
		"expr: ID APPENDD error",
		"expr: expr OR expr",
		"expr: expr AND expr",
		"expr: expr EQ expr",
		"expr: expr NE expr",
		"expr: expr LT expr",
		"expr: expr LE expr",
		"expr: expr GT expr",
		"expr: expr GE expr",
		"expr: expr \'+\' expr",
		"expr: expr \'-\' expr",
		"expr: expr \'*\' expr",
		"expr: expr \'/\' expr",
		"expr: expr \'.\' expr",
		"expr: expr \'+\' error",
		"expr: expr \'-\' error",
		"expr: expr \'*\' error",
		"expr: expr \'/\' error",
		"expr: expr \'.\' error",
		"expr: \'(\' expr \')\'",
		"expr: \'(\' expr error",
		"expr: NOT expr",
		"expr: \'-\' expr",
		"expr: \'-\' error",
		"expr: expr INC",
		"expr: expr DEC",
		"expr: INC expr",
		"expr: DEC expr",
		"expr: STRING",
		"expr: ID",
		"expr: CONSTANTE",
		"expr: INVALID",
		"expr: FUNCT parameter_type",
		"parameter_type: \'(\' \')\'",
		"parameter_type: \'(\' parameter_list \')\'",
		"parameter_type: \'(\' parameter_list \'\?\' \')\'",
		"parameter_type: \'(\' parameter_list error",
		"parameter_type: \'(\' parameter_list \'\?\' error",
		"parameter_list: parameter_list \',\' error",
		"parameter_list: parameter_list \',\' expr",
		"parameter_list: expr"
	};
	yyrule = rule;
#endif

	static const yyreduction_t YYNEARFAR YYBASED_CODE reduction[] = {
		{ 0, 1, -1 },
		{ 1, 2, 0 },
		{ 1, 0, -1 },
		{ 2, 1, -1 },
		{ 2, 1, 1 },
		{ 2, 1, -1 },
		{ 2, 1, 2 },
		{ 3, 3, 3 },
		{ 4, 1, 4 },
		{ 5, 1, 5 },
		{ 6, 0, -1 },
		{ 6, 2, 6 },
		{ 7, 2, 7 },
		{ 7, 2, 8 },
		{ 8, 0, -1 },
		{ 8, 1, -1 },
		{ 8, 1, 9 },
		{ 9, 3, 10 },
		{ 9, 2, 11 },
		{ 10, 3, 12 },
		{ 10, 5, 13 },
		{ 10, 2, 14 },
		{ 11, 1, 15 },
		{ 12, 3, 16 },
		{ 12, 3, 17 },
		{ 12, 3, 18 },
		{ 13, 3, 19 },
		{ 13, 3, 20 },
		{ 13, 3, 21 },
		{ 14, 3, 22 },
		{ 14, 3, 23 },
		{ 14, 3, 24 },
		{ 14, 3, 25 },
		{ 14, 3, 26 },
		{ 14, 3, 27 },
		{ 14, 3, 28 },
		{ 14, 3, 29 },
		{ 14, 3, 30 },
		{ 14, 3, 31 },
		{ 14, 3, 32 },
		{ 14, 3, 33 },
		{ 14, 3, 34 },
		{ 14, 3, 35 },
		{ 14, 3, 36 },
		{ 14, 3, 37 },
		{ 14, 3, 38 },
		{ 14, 3, 39 },
		{ 14, 3, 40 },
		{ 14, 3, 41 },
		{ 14, 3, 42 },
		{ 14, 3, 43 },
		{ 14, 3, 44 },
		{ 14, 3, 45 },
		{ 14, 3, 46 },
		{ 14, 3, 47 },
		{ 14, 3, 48 },
		{ 14, 3, 49 },
		{ 14, 3, 50 },
		{ 14, 3, 51 },
		{ 14, 3, 52 },
		{ 14, 3, 53 },
		{ 14, 2, 54 },
		{ 14, 2, 55 },
		{ 14, 2, 56 },
		{ 14, 2, 57 },
		{ 14, 2, 58 },
		{ 14, 2, 59 },
		{ 14, 2, 60 },
		{ 14, 1, -1 },
		{ 14, 1, -1 },
		{ 14, 1, -1 },
		{ 14, 1, 61 },
		{ 14, 2, 62 },
		{ 15, 2, 63 },
		{ 15, 3, 64 },
		{ 15, 4, 65 },
		{ 15, 3, 66 },
		{ 15, 4, 67 },
		{ 16, 3, 68 },
		{ 16, 3, 69 },
		{ 16, 1, 70 }
	};
	yyreduction = reduction;

	static const yytokenaction_t YYNEARFAR YYBASED_CODE tokenaction[] = {
		{ 85, YYAT_SHIFT, 117 },
		{ 85, YYAT_SHIFT, 47 },
		{ 85, YYAT_SHIFT, 48 },
		{ 96, YYAT_SHIFT, 50 },
		{ 85, YYAT_SHIFT, 49 },
		{ 85, YYAT_SHIFT, 50 },
		{ 85, YYAT_SHIFT, 51 },
		{ 120, YYAT_SHIFT, 47 },
		{ 120, YYAT_SHIFT, 48 },
		{ 84, YYAT_SHIFT, 116 },
		{ 120, YYAT_SHIFT, 49 },
		{ 120, YYAT_SHIFT, 50 },
		{ 120, YYAT_SHIFT, 51 },
		{ 82, YYAT_SHIFT, 115 },
		{ 79, YYAT_SHIFT, 108 },
		{ 80, YYAT_SHIFT, 112 },
		{ 12, YYAT_SHIFT, 40 },
		{ 79, YYAT_SHIFT, 109 },
		{ 94, YYAT_SHIFT, 52 },
		{ 94, YYAT_SHIFT, 53 },
		{ 44, YYAT_SHIFT, 52 },
		{ 44, YYAT_SHIFT, 53 },
		{ 43, YYAT_SHIFT, 52 },
		{ 43, YYAT_SHIFT, 53 },
		{ 78, YYAT_SHIFT, 47 },
		{ 78, YYAT_SHIFT, 48 },
		{ 62, YYAT_SHIFT, 105 },
		{ 78, YYAT_SHIFT, 49 },
		{ 78, YYAT_SHIFT, 50 },
		{ 78, YYAT_SHIFT, 51 },
		{ 76, YYAT_SHIFT, 47 },
		{ 76, YYAT_SHIFT, 48 },
		{ 61, YYAT_ERROR, 0 },
		{ 76, YYAT_SHIFT, 49 },
		{ 76, YYAT_SHIFT, 50 },
		{ 76, YYAT_SHIFT, 51 },
		{ 79, YYAT_SHIFT, 110 },
		{ 110, YYAT_SHIFT, 121 },
		{ 51, YYAT_SHIFT, 95 },
		{ 11, YYAT_SHIFT, 37 },
		{ 27, YYAT_SHIFT, 52 },
		{ 27, YYAT_SHIFT, 53 },
		{ 50, YYAT_SHIFT, 93 },
		{ 49, YYAT_SHIFT, 91 },
		{ 48, YYAT_SHIFT, 89 },
		{ 47, YYAT_SHIFT, 87 },
		{ 40, YYAT_SHIFT, 84 },
		{ 74, YYAT_SHIFT, 47 },
		{ 74, YYAT_SHIFT, 48 },
		{ 37, YYAT_SHIFT, 80 },
		{ 74, YYAT_SHIFT, 49 },
		{ 74, YYAT_SHIFT, 50 },
		{ 74, YYAT_SHIFT, 51 },
		{ 72, YYAT_SHIFT, 47 },
		{ 72, YYAT_SHIFT, 48 },
		{ 35, YYAT_SHIFT, 77 },
		{ 72, YYAT_SHIFT, 49 },
		{ 72, YYAT_SHIFT, 50 },
		{ 72, YYAT_SHIFT, 51 },
		{ 34, YYAT_SHIFT, 75 },
		{ 81, YYAT_SHIFT, 113 },
		{ 33, YYAT_SHIFT, 73 },
		{ 32, YYAT_SHIFT, 71 },
		{ 25, YYAT_SHIFT, 63 },
		{ 31, YYAT_SHIFT, 69 },
		{ 30, YYAT_SHIFT, 67 },
		{ 29, YYAT_SHIFT, 65 },
		{ 19, YYAT_SHIFT, 46 },
		{ 10, YYAT_SHIFT, 35 },
		{ 5, YYAT_SHIFT, 28 },
		{ 70, YYAT_SHIFT, 47 },
		{ 70, YYAT_SHIFT, 48 },
		{ 3, YYAT_SHIFT, 26 },
		{ 70, YYAT_SHIFT, 49 },
		{ 70, YYAT_SHIFT, 50 },
		{ 70, YYAT_SHIFT, 51 },
		{ 68, YYAT_SHIFT, 47 },
		{ 68, YYAT_SHIFT, 48 },
		{ 1, YYAT_ACCEPT, 0 },
		{ 68, YYAT_SHIFT, 49 },
		{ 68, YYAT_SHIFT, 50 },
		{ 68, YYAT_SHIFT, 51 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 66, YYAT_SHIFT, 47 },
		{ 66, YYAT_SHIFT, 48 },
		{ -1, YYAT_ERROR, 0 },
		{ 66, YYAT_SHIFT, 49 },
		{ 66, YYAT_SHIFT, 50 },
		{ 66, YYAT_SHIFT, 51 },
		{ 23, YYAT_SHIFT, 47 },
		{ 23, YYAT_SHIFT, 48 },
		{ -1, YYAT_ERROR, 0 },
		{ 23, YYAT_SHIFT, 49 },
		{ 23, YYAT_SHIFT, 50 },
		{ 23, YYAT_SHIFT, 51 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 115, YYAT_SHIFT, 2 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 115, YYAT_SHIFT, 3 },
		{ 98, YYAT_SHIFT, 47 },
		{ 98, YYAT_SHIFT, 48 },
		{ -1, YYAT_ERROR, 0 },
		{ 98, YYAT_SHIFT, 49 },
		{ 98, YYAT_SHIFT, 50 },
		{ 98, YYAT_SHIFT, 51 },
		{ -1, YYAT_ERROR, 0 },
		{ 97, YYAT_SHIFT, 47 },
		{ 97, YYAT_SHIFT, 48 },
		{ 92, YYAT_SHIFT, 47 },
		{ 97, YYAT_SHIFT, 49 },
		{ 97, YYAT_SHIFT, 50 },
		{ 97, YYAT_SHIFT, 51 },
		{ 92, YYAT_SHIFT, 50 },
		{ 92, YYAT_SHIFT, 51 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 45, YYAT_SHIFT, 47 },
		{ 45, YYAT_SHIFT, 48 },
		{ -1, YYAT_ERROR, 0 },
		{ 45, YYAT_SHIFT, 49 },
		{ 45, YYAT_SHIFT, 50 },
		{ 45, YYAT_SHIFT, 51 },
		{ 99, YYAT_SHIFT, 47 },
		{ 99, YYAT_SHIFT, 48 },
		{ 90, YYAT_SHIFT, 47 },
		{ 99, YYAT_SHIFT, 49 },
		{ 99, YYAT_SHIFT, 50 },
		{ 99, YYAT_SHIFT, 51 },
		{ 90, YYAT_SHIFT, 50 },
		{ 90, YYAT_SHIFT, 51 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 109, YYAT_SHIFT, 2 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 88, YYAT_SHIFT, 50 },
		{ -1, YYAT_ERROR, 0 },
		{ 109, YYAT_SHIFT, 3 },
		{ 104, YYAT_SHIFT, 47 },
		{ 104, YYAT_SHIFT, 48 },
		{ -1, YYAT_ERROR, 0 },
		{ 104, YYAT_SHIFT, 49 },
		{ 104, YYAT_SHIFT, 50 },
		{ 104, YYAT_SHIFT, 51 },
		{ -1, YYAT_ERROR, 0 },
		{ 103, YYAT_SHIFT, 47 },
		{ 103, YYAT_SHIFT, 48 },
		{ -1, YYAT_ERROR, 0 },
		{ 103, YYAT_SHIFT, 49 },
		{ 103, YYAT_SHIFT, 50 },
		{ 103, YYAT_SHIFT, 51 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 102, YYAT_SHIFT, 47 },
		{ 102, YYAT_SHIFT, 48 },
		{ 115, YYAT_SHIFT, 4 },
		{ 102, YYAT_SHIFT, 49 },
		{ 102, YYAT_SHIFT, 50 },
		{ 102, YYAT_SHIFT, 51 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 101, YYAT_SHIFT, 47 },
		{ 101, YYAT_SHIFT, 48 },
		{ 85, YYAT_SHIFT, 118 },
		{ 101, YYAT_SHIFT, 49 },
		{ 101, YYAT_SHIFT, 50 },
		{ 101, YYAT_SHIFT, 51 },
		{ -1, YYAT_ERROR, 0 },
		{ 9, YYAT_SHIFT, 29 },
		{ -1, YYAT_ERROR, 0 },
		{ 96, YYAT_SHIFT, 52 },
		{ 96, YYAT_SHIFT, 53 },
		{ 85, YYAT_SHIFT, 52 },
		{ 85, YYAT_SHIFT, 53 },
		{ -1, YYAT_ERROR, 0 },
		{ 85, YYAT_SHIFT, 54 },
		{ 85, YYAT_SHIFT, 55 },
		{ 79, YYAT_SHIFT, 111 },
		{ 120, YYAT_SHIFT, 52 },
		{ 120, YYAT_SHIFT, 53 },
		{ 12, YYAT_SHIFT, 41 },
		{ 120, YYAT_SHIFT, 54 },
		{ 120, YYAT_SHIFT, 55 },
		{ 85, YYAT_SHIFT, 56 },
		{ 85, YYAT_SHIFT, 57 },
		{ 85, YYAT_SHIFT, 58 },
		{ 85, YYAT_SHIFT, 59 },
		{ 85, YYAT_SHIFT, 60 },
		{ 85, YYAT_SHIFT, 61 },
		{ 120, YYAT_SHIFT, 56 },
		{ 120, YYAT_SHIFT, 57 },
		{ 120, YYAT_SHIFT, 58 },
		{ 120, YYAT_SHIFT, 59 },
		{ 120, YYAT_SHIFT, 60 },
		{ 120, YYAT_SHIFT, 61 },
		{ 78, YYAT_SHIFT, 52 },
		{ 78, YYAT_SHIFT, 53 },
		{ -1, YYAT_ERROR, 0 },
		{ 78, YYAT_SHIFT, 54 },
		{ 78, YYAT_SHIFT, 55 },
		{ 110, YYAT_SHIFT, 122 },
		{ 76, YYAT_SHIFT, 52 },
		{ 76, YYAT_SHIFT, 53 },
		{ 11, YYAT_SHIFT, 38 },
		{ 76, YYAT_SHIFT, 54 },
		{ 76, YYAT_SHIFT, 55 },
		{ 78, YYAT_SHIFT, 56 },
		{ 78, YYAT_SHIFT, 57 },
		{ 78, YYAT_SHIFT, 58 },
		{ 78, YYAT_SHIFT, 59 },
		{ 78, YYAT_SHIFT, 60 },
		{ 78, YYAT_SHIFT, 61 },
		{ 76, YYAT_SHIFT, 56 },
		{ 76, YYAT_SHIFT, 57 },
		{ 76, YYAT_SHIFT, 58 },
		{ 76, YYAT_SHIFT, 59 },
		{ 76, YYAT_SHIFT, 60 },
		{ 76, YYAT_SHIFT, 61 },
		{ 74, YYAT_SHIFT, 52 },
		{ 74, YYAT_SHIFT, 53 },
		{ -1, YYAT_ERROR, 0 },
		{ 74, YYAT_SHIFT, 54 },
		{ 74, YYAT_SHIFT, 55 },
		{ 81, YYAT_SHIFT, 114 },
		{ 72, YYAT_SHIFT, 52 },
		{ 72, YYAT_SHIFT, 53 },
		{ 25, YYAT_SHIFT, 64 },
		{ 72, YYAT_SHIFT, 54 },
		{ 72, YYAT_SHIFT, 55 },
		{ 74, YYAT_SHIFT, 56 },
		{ 74, YYAT_SHIFT, 57 },
		{ 74, YYAT_SHIFT, 58 },
		{ 74, YYAT_SHIFT, 59 },
		{ 74, YYAT_SHIFT, 60 },
		{ 74, YYAT_SHIFT, 61 },
		{ 72, YYAT_SHIFT, 56 },
		{ 72, YYAT_SHIFT, 57 },
		{ 72, YYAT_SHIFT, 58 },
		{ 72, YYAT_SHIFT, 59 },
		{ 72, YYAT_SHIFT, 60 },
		{ 72, YYAT_SHIFT, 61 },
		{ 70, YYAT_SHIFT, 52 },
		{ 70, YYAT_SHIFT, 53 },
		{ -1, YYAT_ERROR, 0 },
		{ 70, YYAT_SHIFT, 54 },
		{ 70, YYAT_SHIFT, 55 },
		{ -1, YYAT_ERROR, 0 },
		{ 68, YYAT_SHIFT, 52 },
		{ 68, YYAT_SHIFT, 53 },
		{ -1, YYAT_ERROR, 0 },
		{ 68, YYAT_SHIFT, 54 },
		{ 68, YYAT_SHIFT, 55 },
		{ 70, YYAT_SHIFT, 56 },
		{ 70, YYAT_SHIFT, 57 },
		{ 70, YYAT_SHIFT, 58 },
		{ 70, YYAT_SHIFT, 59 },
		{ 70, YYAT_SHIFT, 60 },
		{ 70, YYAT_SHIFT, 61 },
		{ 68, YYAT_SHIFT, 56 },
		{ 68, YYAT_SHIFT, 57 },
		{ 68, YYAT_SHIFT, 58 },
		{ 68, YYAT_SHIFT, 59 },
		{ 68, YYAT_SHIFT, 60 },
		{ 68, YYAT_SHIFT, 61 },
		{ 66, YYAT_SHIFT, 52 },
		{ 66, YYAT_SHIFT, 53 },
		{ -1, YYAT_ERROR, 0 },
		{ 66, YYAT_SHIFT, 54 },
		{ 66, YYAT_SHIFT, 55 },
		{ -1, YYAT_ERROR, 0 },
		{ 23, YYAT_SHIFT, 52 },
		{ 23, YYAT_SHIFT, 53 },
		{ -1, YYAT_ERROR, 0 },
		{ 23, YYAT_SHIFT, 54 },
		{ 23, YYAT_SHIFT, 55 },
		{ 66, YYAT_SHIFT, 56 },
		{ 66, YYAT_SHIFT, 57 },
		{ 66, YYAT_SHIFT, 58 },
		{ 66, YYAT_SHIFT, 59 },
		{ 66, YYAT_SHIFT, 60 },
		{ 66, YYAT_SHIFT, 61 },
		{ 23, YYAT_SHIFT, 56 },
		{ 23, YYAT_SHIFT, 57 },
		{ 23, YYAT_SHIFT, 58 },
		{ 23, YYAT_SHIFT, 59 },
		{ 23, YYAT_SHIFT, 60 },
		{ 23, YYAT_SHIFT, 61 },
		{ 115, YYAT_SHIFT, 5 },
		{ 115, YYAT_SHIFT, 6 },
		{ 115, YYAT_SHIFT, 7 },
		{ 115, YYAT_SHIFT, 8 },
		{ 115, YYAT_SHIFT, 9 },
		{ 115, YYAT_SHIFT, 10 },
		{ 115, YYAT_SHIFT, 11 },
		{ -1, YYAT_ERROR, 0 },
		{ 115, YYAT_SHIFT, 12 },
		{ 115, YYAT_SHIFT, 13 },
		{ 115, YYAT_SHIFT, 14 },
		{ 115, YYAT_SHIFT, 15 },
		{ -1, YYAT_ERROR, 0 },
		{ 98, YYAT_SHIFT, 52 },
		{ 98, YYAT_SHIFT, 53 },
		{ -1, YYAT_ERROR, 0 },
		{ 98, YYAT_SHIFT, 54 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 115, YYAT_SHIFT, 16 },
		{ 97, YYAT_SHIFT, 52 },
		{ 97, YYAT_SHIFT, 53 },
		{ 92, YYAT_SHIFT, 52 },
		{ 92, YYAT_SHIFT, 53 },
		{ 98, YYAT_SHIFT, 56 },
		{ 98, YYAT_SHIFT, 57 },
		{ 98, YYAT_SHIFT, 58 },
		{ 98, YYAT_SHIFT, 59 },
		{ 98, YYAT_SHIFT, 60 },
		{ 98, YYAT_SHIFT, 61 },
		{ -1, YYAT_ERROR, 0 },
		{ 97, YYAT_SHIFT, 56 },
		{ 97, YYAT_SHIFT, 57 },
		{ 97, YYAT_SHIFT, 58 },
		{ 97, YYAT_SHIFT, 59 },
		{ 97, YYAT_SHIFT, 60 },
		{ 97, YYAT_SHIFT, 61 },
		{ 45, YYAT_SHIFT, 52 },
		{ 45, YYAT_SHIFT, 53 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 99, YYAT_SHIFT, 52 },
		{ 99, YYAT_SHIFT, 53 },
		{ 90, YYAT_SHIFT, 52 },
		{ 90, YYAT_SHIFT, 53 },
		{ -1, YYAT_ERROR, 0 },
		{ 45, YYAT_SHIFT, 56 },
		{ 45, YYAT_SHIFT, 57 },
		{ 45, YYAT_SHIFT, 58 },
		{ 45, YYAT_SHIFT, 59 },
		{ 45, YYAT_SHIFT, 60 },
		{ 45, YYAT_SHIFT, 61 },
		{ -1, YYAT_ERROR, 0 },
		{ 99, YYAT_SHIFT, 57 },
		{ 99, YYAT_SHIFT, 58 },
		{ 99, YYAT_SHIFT, 59 },
		{ 99, YYAT_SHIFT, 60 },
		{ 99, YYAT_SHIFT, 61 },
		{ 109, YYAT_SHIFT, 119 },
		{ 109, YYAT_SHIFT, 6 },
		{ 109, YYAT_SHIFT, 7 },
		{ 109, YYAT_SHIFT, 8 },
		{ 109, YYAT_SHIFT, 9 },
		{ 109, YYAT_SHIFT, 10 },
		{ 88, YYAT_SHIFT, 52 },
		{ 88, YYAT_SHIFT, 53 },
		{ -1, YYAT_ERROR, 0 },
		{ 109, YYAT_SHIFT, 13 },
		{ 109, YYAT_SHIFT, 14 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 104, YYAT_SHIFT, 52 },
		{ 104, YYAT_SHIFT, 53 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 109, YYAT_SHIFT, 16 },
		{ 103, YYAT_SHIFT, 52 },
		{ 103, YYAT_SHIFT, 53 },
		{ 100, YYAT_SHIFT, 47 },
		{ 100, YYAT_SHIFT, 48 },
		{ -1, YYAT_ERROR, 0 },
		{ 100, YYAT_SHIFT, 49 },
		{ 100, YYAT_SHIFT, 50 },
		{ 100, YYAT_SHIFT, 51 },
		{ 102, YYAT_SHIFT, 52 },
		{ 102, YYAT_SHIFT, 53 },
		{ 9, YYAT_SHIFT, 30 },
		{ 9, YYAT_SHIFT, 31 },
		{ 9, YYAT_SHIFT, 32 },
		{ 9, YYAT_SHIFT, 33 },
		{ 9, YYAT_SHIFT, 34 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 101, YYAT_SHIFT, 52 },
		{ 101, YYAT_SHIFT, 53 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ -1, YYAT_ERROR, 0 },
		{ 100, YYAT_SHIFT, 52 },
		{ 100, YYAT_SHIFT, 53 }
	};
	yytokenaction = tokenaction;
	yytokenaction_size = 646;

	static const yystateaction_t YYNEARFAR YYBASED_CODE stateaction[] = {
		{ 0, 0, YYAT_REDUCE, 2 },
		{ 78, 1, YYAT_DEFAULT, 115 },
		{ 0, 0, YYAT_DEFAULT, 61 },
		{ -184, 1, YYAT_DEFAULT, 109 },
		{ 0, 0, YYAT_REDUCE, 8 },
		{ 10, 1, YYAT_DEFAULT, 19 },
		{ 0, 0, YYAT_REDUCE, 71 },
		{ 0, 0, YYAT_REDUCE, 70 },
		{ 0, 0, YYAT_REDUCE, 68 },
		{ 159, 1, YYAT_REDUCE, 69 },
		{ 28, 1, YYAT_ERROR, 0 },
		{ -1, 1, YYAT_DEFAULT, 12 },
		{ -24, 1, YYAT_DEFAULT, 10 },
		{ 0, 0, YYAT_DEFAULT, 61 },
		{ 0, 0, YYAT_DEFAULT, 61 },
		{ 0, 0, YYAT_REDUCE, 16 },
		{ 0, 0, YYAT_DEFAULT, 61 },
		{ 0, 0, YYAT_REDUCE, 4 },
		{ 0, 0, YYAT_REDUCE, 6 },
		{ 8, 1, YYAT_ERROR, 0 },
		{ 0, 0, YYAT_REDUCE, 5 },
		{ 0, 0, YYAT_REDUCE, 3 },
		{ 0, 0, YYAT_REDUCE, 1 },
		{ 57, 1, YYAT_REDUCE, 15 },
		{ 0, 0, YYAT_REDUCE, 10 },
		{ 22, 1, YYAT_DEFAULT, 85 },
		{ 0, 0, YYAT_REDUCE, 63 },
		{ -225, 1, YYAT_REDUCE, 62 },
		{ 0, 0, YYAT_REDUCE, 13 },
		{ -190, 1, YYAT_DEFAULT, 109 },
		{ -191, 1, YYAT_DEFAULT, 109 },
		{ -192, 1, YYAT_DEFAULT, 109 },
		{ -194, 1, YYAT_DEFAULT, 109 },
		{ -195, 1, YYAT_DEFAULT, 109 },
		{ -197, 1, YYAT_DEFAULT, 109 },
		{ 14, 1, YYAT_DEFAULT, 61 },
		{ 0, 0, YYAT_REDUCE, 72 },
		{ -207, 1, YYAT_DEFAULT, 109 },
		{ 0, 0, YYAT_REDUCE, 21 },
		{ 0, 0, YYAT_DEFAULT, 115 },
		{ -210, 1, YYAT_DEFAULT, 109 },
		{ 0, 0, YYAT_REDUCE, 18 },
		{ 0, 0, YYAT_DEFAULT, 115 },
		{ -243, 1, YYAT_REDUCE, 66 },
		{ -245, 1, YYAT_REDUCE, 67 },
		{ 111, 1, YYAT_REDUCE, 61 },
		{ 0, 0, YYAT_REDUCE, 12 },
		{ -211, 1, YYAT_DEFAULT, 109 },
		{ -212, 1, YYAT_DEFAULT, 109 },
		{ -213, 1, YYAT_DEFAULT, 109 },
		{ -214, 1, YYAT_DEFAULT, 109 },
		{ -218, 1, YYAT_DEFAULT, 109 },
		{ 0, 0, YYAT_REDUCE, 64 },
		{ 0, 0, YYAT_REDUCE, 65 },
		{ 0, 0, YYAT_DEFAULT, 61 },
		{ 0, 0, YYAT_DEFAULT, 61 },
		{ 0, 0, YYAT_DEFAULT, 61 },
		{ 0, 0, YYAT_DEFAULT, 61 },
		{ 0, 0, YYAT_DEFAULT, 61 },
		{ 0, 0, YYAT_DEFAULT, 61 },
		{ 0, 0, YYAT_DEFAULT, 61 },
		{ -224, 1, YYAT_DEFAULT, 109 },
		{ -99, 1, YYAT_DEFAULT, 115 },
		{ 0, 0, YYAT_REDUCE, 59 },
		{ 0, 0, YYAT_REDUCE, 60 },
		{ 0, 0, YYAT_REDUCE, 30 },
		{ 51, 1, YYAT_REDUCE, 29 },
		{ 0, 0, YYAT_REDUCE, 36 },
		{ 34, 1, YYAT_REDUCE, 31 },
		{ 0, 0, YYAT_REDUCE, 37 },
		{ 28, 1, YYAT_REDUCE, 32 },
		{ 0, 0, YYAT_REDUCE, 38 },
		{ 11, 1, YYAT_REDUCE, 33 },
		{ 0, 0, YYAT_REDUCE, 39 },
		{ 5, 1, YYAT_REDUCE, 34 },
		{ 0, 0, YYAT_REDUCE, 40 },
		{ -12, 1, YYAT_REDUCE, 35 },
		{ 0, 0, YYAT_REDUCE, 73 },
		{ -18, 1, YYAT_REDUCE, 80 },
		{ -27, 1, YYAT_DEFAULT, 110 },
		{ -26, 1, YYAT_DEFAULT, 84 },
		{ 19, 1, YYAT_DEFAULT, 85 },
		{ -250, 1, YYAT_REDUCE, 19 },
		{ 0, 0, YYAT_REDUCE, 22 },
		{ -32, 1, YYAT_ERROR, 0 },
		{ -41, 1, YYAT_DEFAULT, 110 },
		{ 0, 0, YYAT_REDUCE, 17 },
		{ 0, 0, YYAT_REDUCE, 56 },
		{ 140, 1, YYAT_REDUCE, 51 },
		{ 0, 0, YYAT_REDUCE, 54 },
		{ 119, 1, YYAT_REDUCE, 49 },
		{ 0, 0, YYAT_REDUCE, 55 },
		{ 96, 1, YYAT_REDUCE, 50 },
		{ 0, 0, YYAT_REDUCE, 58 },
		{ -247, 1, YYAT_REDUCE, 53 },
		{ 0, 0, YYAT_REDUCE, 57 },
		{ -43, 1, YYAT_REDUCE, 52 },
		{ 94, 1, YYAT_REDUCE, 42 },
		{ 87, 1, YYAT_REDUCE, 41 },
		{ 117, 1, YYAT_REDUCE, 43 },
		{ 379, 1, YYAT_REDUCE, 44 },
		{ 171, 1, YYAT_REDUCE, 45 },
		{ 162, 1, YYAT_REDUCE, 46 },
		{ 154, 1, YYAT_REDUCE, 47 },
		{ 147, 1, YYAT_REDUCE, 48 },
		{ 0, 0, YYAT_REDUCE, 9 },
		{ 0, 0, YYAT_REDUCE, 11 },
		{ 0, 0, YYAT_REDUCE, 7 },
		{ 0, 0, YYAT_REDUCE, 74 },
		{ 143, 1, YYAT_DEFAULT, 12 },
		{ -4, 1, YYAT_DEFAULT, 84 },
		{ 0, 0, YYAT_REDUCE, 76 },
		{ 0, 0, YYAT_REDUCE, 24 },
		{ 0, 0, YYAT_REDUCE, 23 },
		{ 0, 0, YYAT_REDUCE, 25 },
		{ 83, 1, YYAT_REDUCE, 14 },
		{ 0, 0, YYAT_REDUCE, 27 },
		{ 0, 0, YYAT_REDUCE, 26 },
		{ 0, 0, YYAT_REDUCE, 28 },
		{ 0, 0, YYAT_REDUCE, 78 },
		{ -35, 1, YYAT_REDUCE, 79 },
		{ 0, 0, YYAT_REDUCE, 75 },
		{ 0, 0, YYAT_REDUCE, 77 },
		{ 0, 0, YYAT_REDUCE, 20 }
	};
	yystateaction = stateaction;

	static const yynontermgoto_t YYNEARFAR YYBASED_CODE nontermgoto[] = {
		{ 115, 123 },
		{ 115, 21 },
		{ 115, 24 },
		{ 109, 120 },
		{ 39, 83 },
		{ 115, 20 },
		{ 115, 19 },
		{ 115, 18 },
		{ 115, 17 },
		{ 61, 104 },
		{ 60, 103 },
		{ 62, 106 },
		{ 115, 23 },
		{ 39, 82 },
		{ 62, 107 },
		{ 35, 78 },
		{ 59, 102 },
		{ 35, 79 },
		{ 58, 101 },
		{ 57, 100 },
		{ 56, 99 },
		{ 55, 98 },
		{ 54, 97 },
		{ 51, 96 },
		{ 50, 94 },
		{ 49, 92 },
		{ 48, 90 },
		{ 47, 88 },
		{ 42, 86 },
		{ 40, 85 },
		{ 37, 81 },
		{ 34, 76 },
		{ 33, 74 },
		{ 32, 72 },
		{ 31, 70 },
		{ 30, 68 },
		{ 29, 66 },
		{ 24, 62 },
		{ 16, 45 },
		{ 14, 44 },
		{ 13, 43 },
		{ 12, 42 },
		{ 11, 39 },
		{ 10, 36 },
		{ 3, 27 },
		{ 2, 25 },
		{ 1, 22 },
		{ 0, 1 }
	};
	yynontermgoto = nontermgoto;
	yynontermgoto_size = 48;

	static const yystategoto_t YYNEARFAR YYBASED_CODE stategoto[] = {
		{ 46, -1 },
		{ 44, 115 },
		{ 31, -1 },
		{ 30, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 28, -1 },
		{ 30, -1 },
		{ 28, -1 },
		{ 26, -1 },
		{ 25, -1 },
		{ 0, -1 },
		{ 24, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 31, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 22, -1 },
		{ 21, -1 },
		{ 20, -1 },
		{ 19, -1 },
		{ 18, -1 },
		{ 17, -1 },
		{ 1, -1 },
		{ 0, -1 },
		{ 16, -1 },
		{ 0, -1 },
		{ 2, 115 },
		{ 15, -1 },
		{ 0, -1 },
		{ 26, 115 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 13, -1 },
		{ 12, -1 },
		{ 11, -1 },
		{ 10, -1 },
		{ 9, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 8, -1 },
		{ 7, -1 },
		{ 6, -1 },
		{ 5, -1 },
		{ 4, -1 },
		{ 2, -1 },
		{ -4, -1 },
		{ -5, -1 },
		{ 9, 115 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ -11, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ -2, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 },
		{ 0, -1 }
	};
	yystategoto = stategoto;

	yydestructorptr = NULL;

	yytokendestptr = NULL;
	yytokendest_size = 0;
	yytokendestbase = 0;
}
