#pragma once
#include <share.h>
#include <stdio.h>
#include <tchar.h>

#include <windows.h>
#include <assert.h>

typedef FILE *ARCHIVO;

#include "configuration.h"
#include "utilities.h"

#include "gen.h"
#include "wa_ipc.h"
#include "resource.h"

#ifdef _DEBUG
	#include <crtdbg.h>
	extern _CrtMemState s1, s2, s3;
	extern FILE *gLexLogFile;
	extern FILE *gParLogFile;
//	#define YYDEBUG
#else
	#define SHARING
#endif


#define MAX_THREADS 20

#define MAX_FILESIZE 5*1024*1024
#define MAX_RECURSIONS 4*1024

#define VALUE(a) ((a)?(a):"")
#define TVALUE(a) ((a)?(a):_T(""))

enum action{ nothing, load, cache, reload, erase, cacheNI, NI, NF, ANI, ANF, ENF};

extern bool gCertify;
extern winampGeneralPurposePlugin plugin;
extern LPSTR szAppName;
extern LPSTR szVersion;
extern LPSTR szCompany;
extern LPSTR szBuild;
extern TCHAR szAppURL[];
extern CHAR gPassword[];
extern CHAR URL[];
extern TCHAR cancion_activa[];
extern HANDLE Threads[MAX_THREADS];
extern int gParsing;

extern DWORD volatile gPantalla;
extern DWORD volatile gSongID;
extern HANDLE TranslateMutex;
extern HANDLE XMutex;

class CLyricsCache;
extern CLyricsCache Cache;
