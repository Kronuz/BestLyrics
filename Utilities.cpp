#include "utilities.h"
#include "crypt.h"
#include <share.h>

LPSTR strdup_new(LPCSTR str)
{
	if(!str) return NULL;
	if(!*str) return NULL;
	LPSTR ret = new char[strlen(str)+1];
	strcpy(ret, str);
	return ret;
}

LPTSTR _tcsdup_new(LPCTSTR str)
{
	if(!str) return NULL;
	if(!*str) return NULL;
	LPTSTR ret = new TCHAR[lstrlen(str)+1];
	_tcscpy(ret, str);
	return ret;
}

int FileExistsU(LPTSTR file)
{
	if(!file) return 0;
	ARCHIVO arch = ARCHIVO_INVALIDO;
	if(file) {
#ifdef _UNICODE
		LPTSTR tFilename = file;
#else
		LPTSTR tFilename = tsUTF8toANSI(file);
#endif
		arch = FileOpen(tFilename, _T("rb"));
		if(arch != ARCHIVO_INVALIDO) FileClose(arch);
#ifndef _UNICODE
		delete []tFilename;
#endif
	} else arch = ARCHIVO_INVALIDO;
	return (arch!=ARCHIVO_INVALIDO)?1:0;
}

int ForEachFile(LPCTSTR lpFileName, FILESPROC ForEach, LPARAM lParam, int flags)
{
	int files=0;
	TCHAR filename[_MAX_PATH];
	lstrcpy(filename, lpFileName);
	LPTSTR fin = _tcschr(filename, _T('\0'));

	while(fin!=filename && *fin!=_T('\\')) fin = CharPrev(filename, fin);
	if(*fin == _T('\\')) fin = CharNext(fin);

	WIN32_FIND_DATA FindData;
	HANDLE FindHandle = FindFirstFile(lpFileName, &FindData);
	if(INVALID_HANDLE_VALUE != FindHandle) {
		do {
			if (0 == lstrcmp(FindData.cFileName, _T("..")) ||
				0 == lstrcmp(FindData.cFileName, _T("."))) continue;
			if(FindData.dwFileAttributes == FILE_ATTRIBUTE_DIRECTORY) continue;

			*fin = _T('\0');
			lstrcat(filename, FindData.cFileName);

			LPTSTR aux = _tcschr(filename, _T('\0'));
			if(flags & FEF_NOEXT) {
				while(aux!=filename && *aux!=_T('\\') && *aux!=_T('.')) aux = CharPrev(filename, aux);
				if(*aux==_T('.')) { *aux = _T('\0'); aux = CharPrev(filename, aux); }
			}
			if(flags & FEF_NODIR) {
				while(aux!=filename && *aux!=_T('\\')) aux = CharPrev(filename, aux);
				if(*aux==_T('\\')) aux = CharNext(aux);
			} else aux = filename;
			if(*aux != _T('\0')) {
				files++;
				if((flags & FEF_LOWERCASE) == FEF_LOWERCASE) CharLower(aux);
				else if((flags & FEF_UPPERCASE) == FEF_UPPERCASE) CharUpper(aux);
				if((flags & FEF_BEAUTIFY) == FEF_BEAUTIFY) *aux = _totupper(*aux);
				if(!ForEach(aux, lParam)) break;
			}
		} while(FindNextFile(FindHandle, &FindData));
		FindClose(FindHandle);
	}
	return files;
}
LPTSTR CharAdd(LPTSTR lpsz, int chars)
{
	for(int i=0; i<chars && *lpsz; i++) {
		lpsz = CharNext(lpsz);
	}
	return lpsz;
}
LPTSTR CharSub(LPTSTR lpszStart, LPTSTR lpszCurrent, int chars)
{
	for(int i=0; i<chars && lpszCurrent!=lpszStart; i++) {
		lpszCurrent = CharPrev(lpszStart, lpszCurrent);
	}
	return lpszCurrent;
}

LPWSTR tsANSItoUNICODE(LPSTR szStr, LPWSTR wszDest)
{
	if(wszDest) {
		if(!szStr) { *wszDest=L'\0'; return wszDest; }
	} else {
		if(!szStr) return NULL;
		if(*szStr) wszDest = new WCHAR[strlen(szStr)+1];
		else return NULL;
	}
	MultiByteToWideChar(CP_THREAD_ACP, 0, szStr, -1, wszDest, strlen(szStr)+1);
	return wszDest;
}

LPSTR tsANSItoUTF8(LPSTR szStr, LPSTR szDest)
{
	if(szDest) {
		if(!szStr) { *szDest='\0'; return szDest; }
	} else {
		if(!szStr) return NULL;
		if(*szStr) szDest = new CHAR[strlen(szStr)*sizeof(WCHAR)+1];
		else return NULL;
	}
	LPWSTR wszStr = new WCHAR[strlen(szStr)+1];
	MultiByteToWideChar(CP_THREAD_ACP, 0, szStr, -1, wszStr,  strlen(szStr)+1);
	WideCharToMultiByte(CP_UTF8, 0, wszStr, -1, szDest,  strlen(szStr)*sizeof(WCHAR)+1, NULL, NULL);
	delete []wszStr;
	return szDest;
}
LPSTR tsUTF8toANSI(LPSTR szStr, LPSTR szDest)
{
	if(szDest) {
		if(!szStr) { *szDest='\0'; return szDest; }
	} else {
		if(!szStr) return NULL;
		if(*szStr) szDest = new CHAR[strlen(szStr)+1];
		else return NULL;
	}
	LPWSTR wszStr = new WCHAR[strlen(szStr)+1];
	MultiByteToWideChar(CP_UTF8, 0, szStr, -1, wszStr,  strlen(szStr)+1);
	WideCharToMultiByte(CP_THREAD_ACP, 0, wszStr, -1, szDest,  strlen(szStr)+1, NULL, NULL);
	delete []wszStr;
	return szDest;
}
LPSTR tsUNICODEtoUTF8(LPWSTR wszStr, LPSTR szDest)
{
	if(szDest) {
		if(!wszStr) { *szDest='\0'; return szDest; }
	} else {
		if(!wszStr) return NULL;
		if(*wszStr) szDest = new CHAR[wcslen(wszStr)*sizeof(WCHAR)+sizeof(WCHAR)];
		else return NULL;
	}
	WideCharToMultiByte(CP_UTF8, 0, wszStr, -1, szDest,  wcslen(wszStr)*sizeof(WCHAR)+sizeof(WCHAR), NULL, NULL);
	return szDest;
}
LPSTR tsANSItoANSI(LPSTR szStr, LPSTR szDest)
{
	if(szDest) {
		if(!szStr) { *szDest='\0'; return szDest; }
	} else {
		if(!szStr) return NULL;
		if(*szStr) szDest = new CHAR[strlen(szStr)+1];
		else return NULL;
	}
	strcpy(szDest, szStr);
	return szDest;
}
LPSTR tsUNICODEtoANSI(LPWSTR wszStr, LPSTR szDest)
{
	if(szDest) {
		if(!wszStr) { *szDest='\0'; return szDest; }
	} else {
		if(!wszStr) return NULL;
		if(*wszStr) szDest = new CHAR[wcslen(wszStr)+1];
		else return NULL;
	}
	WideCharToMultiByte(CP_THREAD_ACP, 0, wszStr, -1, szDest, wcslen(wszStr)+1, NULL, NULL);
	return szDest;
}
LPWSTR tsUTF8toUNICODE(LPSTR szStr, LPWSTR wszDest)
{
	if(wszDest) {
		if(!szStr) { *wszDest=L'\0'; return wszDest; }
	} else {
		if(!szStr) return NULL;
		if(*szStr) wszDest = new WCHAR[strlen(szStr)+1];
		else return NULL;
	}
	MultiByteToWideChar(CP_UTF8, 0, szStr, -1, wszDest, strlen(szStr)+1);
	return wszDest;
}

LPWSTR ANSItoUNICODE(LPSTR szStr)
{
	assert(szStr);
	assert(strlen(szStr) <_MAX_PATH);
	static WCHAR wszRet[_MAX_PATH];
	tsANSItoUNICODE(szStr, wszRet);
	return wszRet;
}
LPSTR UTF8toANSI(LPSTR szStr)
{
	assert(szStr);
	assert(strlen(szStr) <_MAX_PATH);
	static CHAR szRet[_MAX_PATH];
	tsUTF8toANSI(szStr, szRet);
	return szRet;
}
LPSTR ANSItoUTF8(LPSTR szStr)
{
	assert(szStr);
	assert(strlen(szStr) <_MAX_PATH);
	static CHAR szRet[_MAX_PATH*sizeof(WCHAR)];
	tsANSItoUTF8(szStr, szRet);
	return szRet;
}

LPWSTR UTF8toUNICODE(LPSTR szStr)
{
	assert(szStr);
	assert(strlen(szStr) < _MAX_PATH);
	static WCHAR wszRet[_MAX_PATH];
	tsUTF8toUNICODE(szStr, wszRet);
	return wszRet;
}
LPSTR UNICODEtoUTF8(LPWSTR wszStr)
{
	assert(wszStr);
	assert(wcslen(wszStr) < _MAX_PATH);
	static CHAR szRet[_MAX_PATH*sizeof(WCHAR)];
	tsUNICODEtoUTF8(wszStr, szRet);
	return szRet;
}
LPSTR ANSItoANSI(LPSTR szStr)
{
	assert(szStr);
	assert(strlen(szStr) < _MAX_PATH);
	static CHAR szRet[_MAX_PATH];
	tsANSItoANSI(szStr, szRet);
	return szRet;
}
LPSTR UNICODEtoANSI(LPWSTR wszStr)
{
	assert(wszStr);
	assert(wcslen(wszStr) < _MAX_PATH);
	static CHAR szRet[_MAX_PATH];
	tsUNICODEtoANSI(wszStr, szRet);
	return szRet;
}

LPTSTR GetWithPath(LPCTSTR file)
{
	LPTSTR p;
	static TCHAR path[_MAX_PATH] = _T("");

	if(!*path) {
		GetModuleFileName(plugin.hDllInstance, path, _MAX_PATH);
		p = _tcschr(path, _T('\0'));
		while(p != path && *p != _T('\\')) p = CharPrev(path, p);
		if(*p == _T('\\')) p = CharNext(p);
		*p = _T('\0');

		if(_tcsends(path,_T("\\Plugins\\"))) {
			while(p != path && *p != _T('\\')) p = CharPrev(path, p);
			if(*p == _T('\\')) p = CharPrev(path, p);
			while(p != path && *p != _T('\\')) p = CharPrev(path, p);
			if(*p == _T('\\')) p = CharNext(p);
			*p = _T('\0');
		}
	}

	p = new TCHAR[lstrlen(path) + lstrlen(file) + 1];
	lstrcpy(p, path);
	lstrcat(p, file);
	return p;
}

LPTSTR _tcsends(LPTSTR str, LPTSTR sstr)
{
	LPTSTR seek = _tcschr(str, _T('\0'));
	size_t len = lstrlen(sstr);
	for(size_t i=0; i<len; i++)
		if(seek == str) return NULL;
		else seek = CharPrev(str, seek);
	if(!lstrcmpi(seek, sstr)) return seek;
	return NULL;
}

LPSTR trim(LPSTR str)
{
	if(!str) return NULL;
	LPSTR aux = str + strlen(str) - 1;
	while(aux>=str && ( *aux>=0 && *aux<=' ' || *aux=='"')) *aux-- = '\0';
	aux = str;
	while((*aux>=0 && *aux<=' ' || *aux=='"') && *aux) aux++;
	return aux;
}
LPTSTR _ttrim(LPTSTR str)
{
	if(!str) return NULL;
	LPTSTR aux = _tcschr(str, _T('\0'));
	aux = CharPrev(str, aux);
	while(aux!=str && ( *aux>_T('\0') && *aux<=_T(' ') || *aux==_T('"'))) { *aux = _T('\0'); aux = CharPrev(str, aux); }
	aux = str;
	while(*aux>_T('\0') && *aux<=_T(' ') || *aux==_T('"')) aux = CharNext(aux);
	return aux;
}

#ifndef SHARING
int CALLBACK CryptFilesProc(LPCTSTR lpFile, LPARAM lParam)
{
	LPSTR in, out;
	ARCHIVO arch = FileOpen(lpFile, _T("rb"));
	if(arch == ARCHIVO_INVALIDO) return 0;
	size_t sz = FileGetSize(arch);
	in = new char[sz+1];
	FileRead(in, sz, arch); *(in+sz) = '\0';
	FileClose(arch);

	if(*in != '%') {
		LPTSTR newname = _tcsdup_new(lpFile);
		LPTSTR aux = _tcschr(newname, _T('\0'));
		while(aux!=newname && *aux!=_T('\\')) aux = CharPrev(newname, aux);
		if(*aux==_T('\\')) aux = CharNext(aux);
		assert(*aux != _T('\0'));
		LPTSTR aux2 = CharNext(aux);

		while(*aux2 != _T('\0')) 
			*aux++ = *aux2++; // contemplado el multibyte, Unicode y char
		*aux = _T('\0');

		out = cifra(in);
		strncpy(out+1, (LPSTR)lParam, 4);
		sz = *((DWORD *)(out+5));
		arch = FileOpen(newname, _T("wb"));
		if(arch != ARCHIVO_INVALIDO) {
			FileWrite(out, sz, arch);
			FileClose(arch);
		}
		delete []out;
		delete []newname;
	}
	delete []in;
	return 1;
}

// 1255 = Hebreo
void fASCIItoUTF8(LPTSTR filename, UINT codepage)
{
	ARCHIVO in = FileOpen(filename, _T("rb"));
	if(in == ARCHIVO_INVALIDO) return;
	LPTSTR aux = _tcsends(filename,_T(".ANSI"));
	if(aux) *aux=_T('\0');
	ARCHIVO out = FileOpen(filename, _T("wb"));
	if(out == ARCHIVO_INVALIDO) {
		FileClose(in);
		return;
	}
	size_t sz = FileGetSize(in);

	LPSTR buffin = new char[sz+1];
	LPSTR buffout = new char[sz*sizeof(WCHAR)+sizeof(WCHAR)];

	FileRead(buffin, sz, in);
	buffin[sz]='\0';

	LPWSTR wszStr = new WCHAR[sz+1];
	MultiByteToWideChar(codepage, 0, buffin, -1, wszStr, sz);
	WideCharToMultiByte(CP_UTF8, 0, wszStr, -1, buffout, sz*sizeof(WCHAR), NULL, NULL);
	delete []wszStr;
	
	sz = strlen(buffout);
	FileWrite(buffout, sz, out);
	FileClose(in);
	FileClose(out);

	delete []buffin;
	delete []buffout;
}

void encrypt()
{
	TCHAR filename[_MAX_PATH];
	wsprintf(filename, _T("%ss*.site"), CacheDir);
	ForEachFile(filename, CryptFilesProc, (LPARAM)"site", 0);
	wsprintf(filename, _T("%ss*.prg"), CacheDir);
	ForEachFile(filename, CryptFilesProc, (LPARAM)"site", 0);
	wsprintf(filename, _T("%ss*.mod"), CacheDir);
	ForEachFile(filename, CryptFilesProc, (LPARAM)"lang", 0);
/*
	wsprintf(filename, _T("%ssHebrew.mod.ANSI"), CacheDir);
	fASCIItoUTF8(filename, 1255);
/*
	wsprintf(filename, _T("%ssRussian.mod.ANSI"), CacheDir);
	fASCIItoUTF8(filename, 1251);

/**/
}
#endif

char * __cdecl stristr (
        const char * str1,
        const char * str2
        )
{
	char *cp = (char *) str1;
	char *sub, *s1, *s2;

	if(!str1) return NULL;
	if(!str2 || !*str2) return((char *)str1);
	sub = new char[strlen(str2) + 1];

	s2 = (char *)str2;
	s1 = sub;
	while(*s2) {
		if(*s2>='a' && *s2<='z') *s1 = *s2 - ('a'-'A');
		else *s1 = *s2;
		s1++, s2++;
	}
	*s1 = '\0';

	while(*cp) {
		s1 = cp;
		s2 = sub;

		while(*s1 && *s2) {
			if(*s1>='a' && *s1<='z') { if( (*s1-('a'-'A')) != *s2 ) break; }
			else { if(*s1!=*s2) break; }
			s1++, s2++;
		}
		if (!*s2) {
			delete []sub;
			return cp;
		}
		cp++;
	}
	delete []sub;
	return NULL;

	/*
	int la,lb;
	la=strlen(a);
	lb=strlen(b);

	if(la<lb) return 0;
	for(int i=0;i<=la-lb;i++) {
		for(int j=0;j<lb;j++) {
			if(toupper(a[i+j])!=toupper(b[j])) break;
		}
		if(j==lb) return &a[i];
	}
	return 0;
	*/
}

int ThreadPos(HANDLE *pThreads, int MaxThreads)
{
	int Libre;
	if( (Libre=WaitForMultipleObjects(MaxThreads, pThreads, FALSE, 1000)) == WAIT_TIMEOUT) return -1;
	return Libre - WAIT_OBJECT_0 + 1;
}

LPTSTR translate(LPSTR eng)
{
	static TCHAR tszStr[1024];
	CHAR szStr[1024];
	tstranslate(eng, szStr, 1023);
	tsUTF8toT(szStr, tszStr);
	return tszStr;
}
LPSTR tstranslate(LPSTR eng, LPSTR buffer, int buffsize)
{
	if(eng==NULL && buffer==NULL && buffsize==0) {
		delete []tLang;
		tLang = NULL;
		return NULL;
	}
	LPSTR ret = eng;
	static TCHAR lang[_MAX_PATH];
	TCHAR filename[_MAX_PATH];

	buffer[buffsize-1]='\0';

	WaitForSingleObject(TranslateMutex, INFINITE);
	wsprintf(filename, _T("%s%s"), CacheDir, gLang);
	if(!_tcsends(filename, _T(".mod"))) lstrcat(filename, _T(".mod"));

	if(CompareString(LOCALE_USER_DEFAULT,
					NORM_IGNORECASE | NORM_IGNOREKANATYPE | NORM_IGNOREWIDTH,
					lang, -1,
					filename, -1) != CSTR_EQUAL || !tLang) {
		lstrcpy(lang, filename);
		delete []tLang;
		tLang = NULL;
		ARCHIVO arch = FileOpen(filename, _T("rb"));
		if(arch != ARCHIVO_INVALIDO) {
			size_t sz = FileGetSize(arch);
			LPSTR buff = new char[sz];
			FileRead(buff, sz, arch);
			FileClose(arch);
			lang_cert = false;
			if(!strncmp(buff, "%lang", 5)) {
				lang_cert = true;
				tLang = decifra(buff);
				delete []buff;
			} else tLang = buff;
			if(lang_cert) lang_cert = gCertify;
			else gCertify = false;
		}
	}
	bool exact;
	int len = strlen(eng);
	LPSTR aux, aux2, next;
	if(tLang) {
		aux = stristr(tLang, eng);
		while(aux) {
			exact = false;
			if(aux>tLang) {
				aux2 = aux-1;
				while(aux2>tLang && *aux2>'\0' && *aux2<=' ' && *aux2!='\n') aux2--;
			} else aux2=tLang;
			aux+=len;
			next = aux;
			while(*aux!='=' && (*aux==' ' || *aux=='\t') && *aux) aux++;
			if(!*aux) break;
			else if(*aux != '=') {
				while(*aux!='=' && *aux && *aux!='\n') aux++;
			} else if(*aux2=='\n' || aux2==tLang) exact=true;

			if(*aux == '=') {
				aux++;
				while(*aux<=' ' && *aux>'\0') aux++;
				aux2 = strchr(aux, '\n');
				char tmp = '\0';
				if(aux2) {
					tmp = *aux2;
					*aux2='\0';
				}
				strncpy(buffer, aux, buffsize-1);
				ret=buffer;
				if(aux2) *aux2=tmp;
				if(exact) break;
			} 
			aux = stristr(next, eng);
		}
	}
	ReleaseMutex(TranslateMutex);

	if(ret==eng) {
		strcpy(buffer, eng);
		ret=buffer;
	}
	aux = ret + strlen(ret) - 1;
	while(aux>=ret && *aux>='\0' && *aux<=' ') *aux--='\0';
	if(!_strnicmp(ret, "translator", 10)) 
		*ret = '\0';

	return ret;
}
