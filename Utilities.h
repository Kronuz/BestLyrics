#pragma once

#include <errno.h>
#include "bestlyrics.h"

#define hex2bin(h) ((h>='a'&&h<='f')?(h-'a'+10):((h>='A'&&h<='F')?(h-'A'+10):((h>='0'&&h<='9')?h-'0':-1)))

#define FEF_NOEXT		0x01
#define FEF_NODIR		0x02

#define FEF_LOWERCASE	0x10
#define FEF_BEAUTIFY	0x14
#define FEF_UPPERCASE	0x20

typedef int CALLBACK FILESPROC(LPCTSTR lpFile, LPARAM lParam);
int ForEachFile(LPCTSTR lpFileName, FILESPROC ForEach, LPARAM lParam, int flags = FEF_BEAUTIFY);
int FileExistsU(LPTSTR file);

LPTSTR GetWithPath(LPCTSTR file);
LPSTR trim(LPSTR str);
LPTSTR _ttrim(LPTSTR str);
LPTSTR _tcsends(LPTSTR str, LPTSTR sstr);
LPTSTR CharSub(LPTSTR lpszStart, LPTSTR lpszCurrent, int chars);
LPTSTR CharAdd(LPTSTR lpsz, int chars);

#define ARCHIVO_INVALIDO 0
#define FilePrint fprintf

#ifdef _UNICODE
	#define ANSItoT ANSItoUNICODE
	#define tsANSItoT tsANSItoUNICODE

	#define UTF8toT UTF8toUNICODE
	#define tsUTF8toT tsUTF8toUNICODE

	#define TtoANSI UNICODEtoANSI
	#define tsTtoANSI tsUNICODEtoANSI

	#define TtoUTF8 UNICODEtoUTF8
	#define tsTtoUTF8 tsUNICODEtoUTF8
#else
	#define ANSItoT ANSItoANSI
	#define tsANSItoT tsANSItoANSI

	#define UTF8toT UTF8toANSI
	#define tsUTF8toT tsUTF8toANSI

	#define TtoANSI ANSItoANSI
	#define tsTtoANSI tsANSItoANSI

	#define TtoUTF8 ANSItoUTF8
	#define tsTtoUTF8 tsANSItoUTF8

#endif

LPSTR ANSItoANSI(LPSTR szStr);
LPSTR ANSItoUTF8(LPSTR szStr);
LPWSTR ANSItoUNICODE(LPSTR szStr);

LPSTR UTF8toANSI(LPSTR szStr);
LPWSTR UTF8toUNICODE(LPSTR szStr);

LPSTR UNICODEtoANSI(LPWSTR wszStr);
LPSTR UNICODEtoUTF8(LPWSTR szStr);

LPSTR tsANSItoANSI(LPSTR szStr, LPSTR szDest=NULL);
LPSTR tsANSItoUTF8(LPSTR szStr, LPSTR szDest=NULL);
LPWSTR tsANSItoUNICODE(LPSTR szStr, LPWSTR wszDest=NULL);

LPSTR tsUTF8toANSI(LPSTR szStr, LPSTR szDest=NULL);
LPWSTR tsUTF8toUNICODE(LPSTR szStr, LPWSTR wszDest=NULL);

LPSTR tsUNICODEtoANSI(LPWSTR wszStr, LPSTR szDest=NULL);
LPSTR tsUNICODEtoUTF8(LPWSTR wszStr, LPSTR szDest=NULL);

LPSTR tstranslate(LPSTR eng, LPSTR buffer, int buffsize);
LPTSTR translate(LPSTR eng);
//LPSTR stristr(LPSTR a, LPSTR b);
LPSTR strdup_new(LPCSTR str);
LPTSTR _tcsdup_new(LPCTSTR str);

char * stristr ( const char * str1, const char * str2 );


int valido(CHAR c);

int ThreadPos(HANDLE *pThreads, int MaxThreads);
struct thread_context {
	int thread_num;
	void *value;
	thread_context(int num, void *val) : thread_num(num), value(val) {}
};

#ifndef SHARING
void encrypt();
#endif

__forceinline FILE* FileOpen(LPCTSTR lpFileName, LPTSTR lpOpenMode)
{
	LPTSTR read = _tcschr(lpOpenMode, 'r');
	LPTSTR write = _tcschr(lpOpenMode, 'w');
	LPTSTR append = _tcschr(lpOpenMode, 'a');
	LPTSTR binary = _tcschr(lpOpenMode, 'b');
	LPTSTR plus = _tcschr(lpOpenMode, '+');
	int times = 0;
	FILE *ret=NULL;
	while(ret==NULL) {
		if(read) {
			ret = _tfsopen(lpFileName, lpOpenMode, _SH_DENYWR);
			if(errno == ENOENT) break;
			if(times++ > 50) break;
		}
		else {
			ret = _tfsopen(lpFileName, lpOpenMode, _SH_DENYRW);
			if(times++ > 200) break;
		}
		assert(times < 20);
		Sleep(10);
	}
	return ret;
}
__forceinline int FileClose(FILE *File)
{
	return fclose(File);
}
__forceinline size_t FileRead(void *lpBuff, size_t dwSize, FILE *File)
{
	return fread(lpBuff, 1, dwSize, File);
}
__forceinline size_t FileWrite(void *lpBuff, size_t dwSize, FILE *File)
{
	return fwrite(lpBuff, 1, dwSize, File);
}
__forceinline size_t FileGetSize(FILE *File)
{
	if(!File) return 0;
	size_t actual = ftell(File);
	fseek(File, 0, SEEK_END);
	size_t size = ftell(File);
	fseek(File, actual, SEEK_SET);
	return size;
}
