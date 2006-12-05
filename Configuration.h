#pragma once

#include "bestlyrics.h"

// Configuracion:
extern char Updated[20];

extern char ServerActive[20];
extern char CacheActive[20];
extern char EnablePlugin[20];

extern TCHAR *CacheDir;
extern TCHAR CacheDirA[_MAX_PATH];
extern TCHAR CacheDirB[_MAX_PATH];
extern int CacheDirLen;

extern LPSTR AszAppName;
extern LPSTR AszVersion;
extern LPSTR AszBuild;
extern LPSTR AszCompany;

extern LPTSTR TszAppName;
extern LPTSTR TszVersion;
extern LPTSTR TszBuild;
extern LPTSTR TszCompany;

extern LPSTR szAppName;
extern LPSTR szVersion;
extern LPSTR szBuild;
extern LPSTR szCompany;

extern LPTSTR szAppCaption;
extern TCHAR szAppURL[];

// Agregado en la Version 2.0:
extern char cssAlFont[80];
extern char cssAlSize[10];
extern char cssAlColor[8];
extern char cssAlStyle[30];

extern char cssArFont[80];
extern char cssArSize[10];
extern char cssArColor[8];
extern char cssArStyle[30];

extern char cssTiFont[80];
extern char cssTiSize[10];
extern char cssTiColor[8];
extern char cssTiStyle[30];

extern char cssLyFont[80];
extern char cssLySize[10];
extern char cssLyColor[8];
extern char cssLyStyle[30];

extern char cssLiFont[80];
extern char cssLiSize[10];
extern char cssLiColor[8];
extern char cssLiStyle[30];

extern char cssBackground[8];
extern char cssColor[8];
extern char cssScroll[8];

extern char cssScroll8[8];
extern char cssScroll2[8];
extern char cssTAColor[8];
extern char cssINColor[8];
extern char cssCoColor[8];
extern char cssCoBackground[8];

extern TCHAR gPLFormat[80];
extern char gPort[10];
extern char gOP[10];
extern char gSA[10];

extern TCHAR gScriptA[_MAX_PATH];
extern TCHAR gScriptB[_MAX_PATH];
extern TCHAR *gScript;

extern TCHAR gLangA[_MAX_PATH];
extern TCHAR gLangB[_MAX_PATH];
extern TCHAR *gLang;
extern char *tLang;

extern bool lang_cert;
extern bool script_cert;

extern char gAgents[6][100];
extern char *gAgent;

extern TCHAR oldLang[_MAX_PATH];
void Atributes();

void config_write();
void config_read();
