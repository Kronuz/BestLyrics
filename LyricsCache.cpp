#include "lyricscache.h"
#include "symbol.h"
#include "parser.h"
#include "song.h"
#include "net.h"

#include <direct.h>

void CLyricsCache::create(LPTSTR home)
{
	assert(*home);
	
	delete []m_sHomeDir;
	delete []m_sSearchFile;
	delete []m_sMainScript;
	delete []m_sStatusFile;

	m_sHomeDir = _tcsdup_new(home);

	m_sSearchFile = new TCHAR[lstrlen(m_sHomeDir) + 50];
	wsprintf(m_sSearchFile, _T("%sBestLyrics.html"), m_sHomeDir);

	m_sMainScript = new TCHAR[lstrlen(m_sHomeDir) + 50];
	wsprintf(m_sMainScript, _T("%sBestLyrics.prg"), m_sHomeDir);

	m_sStatusFile = new TCHAR[lstrlen(m_sHomeDir) + 50];
	wsprintf(m_sStatusFile, _T("%sStatus.html"), m_sHomeDir);

	CreateDirectory(m_sHomeDir, NULL);
	WriteCSS(); // escribe el CSS
}

CLyricsCache::CLyricsCache() :
	m_file(NULL),
	m_sng(NULL),
	m_sHomeDir(NULL),
	m_sSearchFile(NULL),
	m_sMainScript(NULL),
	m_sStatusFile(NULL),
	m_vive(false),
	m_hFilesMutex(NULL),
	m_hURLMutex(NULL)
{
	m_hFilesMutex = CreateMutex( NULL, FALSE, NULL );
	m_hURLMutex = CreateMutex( NULL, FALSE, NULL );
}

CLyricsCache::~CLyricsCache()
{
	delete []m_sHomeDir;
	delete []m_sSearchFile;
	delete []m_sMainScript;
	delete []m_sStatusFile;
	delete []m_file;
	delete m_sng;

	if(m_hFilesMutex) CloseHandle(m_hFilesMutex);
	if(m_hURLMutex) CloseHandle(m_hURLMutex);
}

void CLyricsCache::showFile(LPTSTR file) 
{
	if(file) {
		char *Afile = tsTtoANSI(file);
		sprintf(URL, "file:///%s", Afile);
		delete []Afile;
	}
	if(*URL) SendMessage(plugin.hwndParent, WM_USER, (LPARAM)URL, IPC_MBOPENREAL);
}

void CLyricsCache::refresh()
{
	if(WaitForSingleObject( m_hURLMutex, 500 ) != WAIT_TIMEOUT) {
		showFile(NULL);
		ReleaseMutex(m_hURLMutex);
	}
}

void addConst(DWORD msg, symboltable *stable, CSong *song)
{
	char snum[30];

	stable->addsymbol("#_pantalla#", _ltoa(msg, snum, 10));

	stable->addsymbol("#_port#", gOP);
	stable->addsymbol("#_server#", gSA);

	stable->addsymbol("#_build#", szBuild);
	stable->addsymbol("#_appname#", szAppName);
	stable->addsymbol("#_appurl#", szAppURL);
	stable->addsymbol("#_version#", szVersion);
	stable->addsymbol("#_password#", gPassword);

	if((msg&_MSG_NONET)==_MSG_NONET) {
		LPSTR tr1 = new char[1024];
		tstranslate("No Internet connection available!", tr1, 1024);
		stable->addsymbol("#_script#", tr1);
		delete []tr1;
	}
	else {
		stable->addsymbol("#_script#", gScript);
	}

	stable->addsymbol("#_cachedir#", CacheDir);
	stable->addsymbol("#return#", CacheDir);
	stable->addsymbol("#user_agent#", gAgent);

	stable->addsymbol("#_cssAlbumSize#",  cssAlSize);
	stable->addsymbol("#_cssArtistSize#", cssArSize);
	stable->addsymbol("#_cssTitleSize#",  cssTiSize);
	stable->addsymbol("#_cssLyricsSize#", cssLySize);
	stable->addsymbol("#_cssLinkSize#",   cssLiSize);

	stable->addsymbol("#_cssAlbumColor#",  cssAlColor);
	stable->addsymbol("#_cssArtistColor#", cssArColor);
	stable->addsymbol("#_cssTitleColor#",  cssTiColor);
	stable->addsymbol("#_cssLyricsColor#", cssLyColor);
	stable->addsymbol("#_cssLinkColor#",   cssLiColor);

	stable->addsymbol("#_cssAlbumFont#",  cssAlFont);
	stable->addsymbol("#_cssArtistFont#", cssArFont);
	stable->addsymbol("#_cssTitleFont#",  cssTiFont);
	stable->addsymbol("#_cssLyricsFont#", cssLyFont);
	stable->addsymbol("#_cssLinkFont#",	  cssLiFont);

	stable->addsymbol("#_cssAlbumStyle#",  cssAlStyle);
	stable->addsymbol("#_cssArtistStyle#", cssArStyle);
	stable->addsymbol("#_cssTitleStyle#",  cssTiStyle);
	stable->addsymbol("#_cssLyricsStyle#", cssLyStyle);
	stable->addsymbol("#_cssLinkStyle#",   cssLiStyle);

	stable->addsymbol("#_cssBestLyricsSize#",	cssLySize);
	stable->addsymbol("#_cssBestLyricsColor#",	cssArColor);
	stable->addsymbol("#_cssBestLyricsFont#",	cssLiFont);
	stable->addsymbol("#_cssBestLyricsStyle#",	cssLiStyle);

	stable->addsymbol("#_cssBackground#",		cssBackground);
	stable->addsymbol("#_cssColor#",			cssColor);
	stable->addsymbol("#_cssScrollFace#",		cssScroll);
	stable->addsymbol("#_cssScrollHighlight#",	cssScroll);
	stable->addsymbol("#_cssScrollShadow#",		cssScroll);
	stable->addsymbol("#_cssScroll3Dlight#",	cssScroll8);
	stable->addsymbol("#_cssScrollArrow#",		cssScroll8);
	stable->addsymbol("#_cssScrollTrack#",		cssScroll2);
	stable->addsymbol("#_cssScrollDarkshadow#",	cssScroll8);

	stable->addsymbol("#_cssInputSize#",			cssLySize);
	stable->addsymbol("#_cssInputColor#",			cssINColor);
	stable->addsymbol("#_cssInputFont#",			cssLyFont);
	stable->addsymbol("#_cssInputStyle#",			cssLyStyle);

	stable->addsymbol("#_cssTextareaSize#",			cssLySize);
	stable->addsymbol("#_cssTextareaColor#",		cssTAColor);
	stable->addsymbol("#_cssTextareaFont#",			cssLyFont);
	stable->addsymbol("#_cssTextareaStyle#",		cssLyStyle);

	stable->addsymbol("#_cssControlColor#",			cssCoColor);
	stable->addsymbol("#_cssControlBackground#",	cssCoBackground);
	
	if(song) {
		stable->addsymbol("#_artist#",	TVALUE(song->m_sArtist));
		stable->addsymbol("#_title#",	TVALUE(song->m_sTitle));
		stable->addsymbol("#_album#",	TVALUE(song->m_sAlbum));
		stable->addsymbol("#_genere#",	TVALUE(song->m_sGenere));
		stable->addsymbol("#_year#",	TVALUE(song->m_sYear));
		stable->addsymbol("#_SongID#",	_itoa(song->m_SongID, snum, 10));
	}

	// constantes:
	stable->addsymbol("ALL", "all");
	stable->addsymbol("RECURSIVE", "recursive");
	stable->addsymbol("ON", "on");
	stable->addsymbol("OFF", "off");
	stable->addsymbol("TRUE", "true");
	stable->addsymbol("FALSE", "false");

	stable->addsymbol("@ERRORS", "0");
	stable->addsymbol("@WARNINGS", "0");

	stable->addsymbol("@MSG_WELCOME", _itoa(MSG_WELCOME, snum, 10));
	stable->addsymbol("@MSG_NONET", _itoa(MSG_NONET, snum, 10));
	stable->addsymbol("@MSG_NONET_ADD", _itoa(MSG_NONET_ADD, snum, 10));
	stable->addsymbol("@MSG_NOTFOUND", _itoa(MSG_NOTFOUND, snum, 10));
	stable->addsymbol("@MSG_NOTFOUND_ADD", _itoa(MSG_NOTFOUND_ADD, snum, 10));
	stable->addsymbol("@MSG_ERASED", _itoa(MSG_ERASED, snum, 10));
	stable->addsymbol("@MSG_NOTERASED", _itoa(MSG_NOTERASED, snum, 10));
	stable->addsymbol("@MSG_SEARCHING", _itoa(MSG_SEARCHING, snum, 10));
	stable->addsymbol("@MSG_NNSEARCHING", _itoa(MSG_NNSEARCHING, snum, 10));
	stable->addsymbol("@MSG_SHOW", _itoa(MSG_SHOW, snum, 10));
	stable->addsymbol("@MSG_SHOW_ADD", _itoa(MSG_SHOW_ADD, snum, 10));
	stable->addsymbol("@MSG_SHOW_CORRECT", _itoa(MSG_SHOW_CORRECT, snum, 10));
	stable->addsymbol("@MSG_ADDED", _itoa(MSG_ADDED, snum, 10));
	stable->addsymbol("@MSG_NOTADDED", _itoa(MSG_NOTADDED, snum, 10));
	stable->addsymbol("@MSG_ABOUT", _itoa(MSG_ABOUT, snum, 10));
	stable->addsymbol("@MSG_UPDATE", _itoa(MSG_UPDATE, snum, 10));
	stable->addsymbol("@MSG_WRITECSS", _itoa(MSG_WRITECSS, snum, 10));

}

char* CLyricsCache::ApplyAdd(CSong *song)
{
	char *ret = NULL;
	DWORD msg = MSG_ADDED;

#ifdef _UNICODE
		LPWSTR tFilename = song->m_sFilename;
		LPSTR tArtist = tsUNICODEtoUTF8(song->m_sArtist);
		LPSTR tTitle = tsUNICODEtoUTF8(song->m_sTitle);
		LPSTR tLyrics = tsUNICODEtoUTF8(song->m_sLyrics);
		LPSTR tYear = tsUNICODEtoUTF8(song->m_sYear);
		LPSTR tAlbum = tsUNICODEtoUTF8(song->m_sAlbum);
#else
		LPSTR tFilename = tsUTF8toANSI(song->m_sFilename);
		LPSTR tArtist = song->m_sArtist;
		LPSTR tTitle = song->m_sTitle;
		LPSTR tLyrics = song->m_sLyrics;
		LPSTR tYear = song->m_sYear;
		LPSTR tAlbum = song->m_sAlbum;
#endif

	if(tArtist && tTitle && tLyrics) {
		ARCHIVO arch;
		arch = FileOpen(tFilename, _T("w"));
		if(arch == ARCHIVO_INVALIDO) msg = MSG_NOTADDED;
		else {
			FilePrint(arch, "%s\n", tArtist);
			FilePrint(arch, "%s\n", tTitle);
			if(tYear) {
				if(tAlbum) FilePrint(arch, "%s (%s)\n", tAlbum, tYear);
			} else {
				if(tAlbum) FilePrint(arch, "%s\n", tAlbum);
			}
			FilePrint(arch, "\n%s", tLyrics);
			FileClose(arch);
		}
	} else {
		msg = MSG_NOTADDED;
	}
	symboltable tabla;
	tabla.addsymbol("#_lyrics_filename#", song->m_sFilename);
	addConst(msg, &tabla, song);

	if(!Parse(m_sMainScript, 0, &tabla)) {
		symbol *sym = tabla.get("#return#");
		if(sym) {
			ret = sym->m_value;
			sym->m_value = NULL;
			sym->m_len = 0;
		}
		if(gSongID == song->m_SongID) muestra(MSG_SHOW, song, song->m_sFilename);
	}
#ifdef _UNICODE
	delete []tArtist;
	delete []tTitle;
	delete []tLyrics;
	delete []tYear;
	delete []tAlbum;
#else
	delete []tFilename;
#endif
	return ret;
}

char* CLyricsCache::BuildAdd(CSong *song)
{
	LPTSTR filename = NULL;
	char *ret = NULL;
	int msg = MSG_SHOW_ADD;
	if(LocalSearch(song, &filename)) msg = MSG_SHOW_CORRECT;

	symboltable tabla;
	tabla.addsymbol("#_lyrics_filename#", filename);
	addConst(msg, &tabla, song);

	delete []filename;

	if(!Parse(m_sMainScript, 0, &tabla)) {
		symbol *sym = tabla.get("#return#");
		if(sym) {
			ret = sym->m_value;
			sym->m_value = NULL;
			sym->m_len = NULL;
		}
	}
	return ret;
}
int CLyricsCache::WriteCSS() 
{
	int ret = 0;
	DWORD msg = MSG_WRITECSS;
	symboltable tabla;
	TCHAR filename[_MAX_PATH];

	Atributes();
	wsprintf(filename, _T("%sstyle.css"), CacheDir);

	tabla.addsymbol("#_filename#", filename);
	addConst(msg, &tabla, NULL);

	if(!Parse(m_sMainScript, 0, &tabla)) {
		if(istrue(tabla.get("#return#"))) ret = 1;
	}
	return ret;
}
int CLyricsCache::NetSearch(CSong *song, LPTSTR filename)
{
	assert(song);
	assert(filename);

	int ret = 0;
	LPTSTR lScript = gScript;
	if(!*lScript) return 0;
	if(CompareString(LOCALE_USER_DEFAULT,
					NORM_IGNORECASE | NORM_IGNOREKANATYPE | NORM_IGNOREWIDTH,
					lScript, -1,
					_T("none, select one"), -1) == CSTR_EQUAL) return 0;

	LPTSTR script = new TCHAR[lstrlen(CacheDir) + lstrlen(lScript) + 6];
	wsprintf(script, _T("%s%s"), CacheDir, lScript);
	if(!_tcsends(script, _T(".site"))) lstrcat(script, _T(".site"));

	symboltable tabla;
	tabla.addsymbol("#_lyrics_filename#", filename);
	addConst(0, &tabla, song);

	if(!Parse(script, song->m_SongID, &tabla)) {
		if(song->m_SongID == gSongID) {
			if(istrue(tabla.get("#return#"))) ret = 1;
		}
	}

	delete []script;

	return ret;
}
void CLyricsCache::muestra(DWORD msg, CSong *song, LPTSTR filename) 
{
	int show = 0;
	gPantalla = msg;
	symboltable tabla;
	symbol *ret = NULL;

	if(WaitForSingleObject( m_hURLMutex, 50 ) != WAIT_TIMEOUT) {
		if(filename) {
			delete []m_file;
			m_file = _tcsdup_new(filename);
		}
		if(song) {
			delete m_sng;
			m_sng = new CSong(song);
		}

		tabla.addsymbol("#_lyrics_filename#", m_file);
		tabla.addsymbol("#_filename#", m_sSearchFile);
		tabla.addsymbol("#_status_filename#", m_sStatusFile);
		addConst(msg, &tabla, m_sng);

		int SongID = m_sng?m_sng->m_SongID:gSongID;
		if(!Cache.vive()) Cache.create(CacheDir);
		if(!Parse(m_sMainScript, SongID, &tabla)) {
			if(SongID == gSongID) {
				ret = tabla.get("#return#");
				if(istrue(ret)) show = 1;
			}
		}
		if(show) {
			if(FileExistsU(tsANSItoT(M_VALUE(ret)))) showFile(tsANSItoT(M_VALUE(ret)));
			else showFile(m_sSearchFile);
		}
		ReleaseMutex(m_hURLMutex);
	}
}
struct softsearch {
	bool fuzzy;
	volatile bool *vive;
	CSong *song;
	LPTSTR myIndex;
	LPTSTR *filename;
	LPTSTR *sHomeDir;
};

int CALLBACK EnumIndexSearch(LPCTSTR lpFile, LPARAM lParam)
{
	char buffer[1000];
	int cnt;
	softsearch *ss = (softsearch *)lParam;

	TCHAR Idx[4];
	LPTSTR aux = _tcschr((LPTSTR)lpFile, _T('\0'));
	aux = CharSub((LPTSTR)lpFile, aux, 7);
	_tcsncpy(Idx, aux, 3);
	Idx[3] = _T('\0');

	ARCHIVO arch = FileOpen(lpFile, _T("r"));
	if(arch == ARCHIVO_INVALIDO) return 1;

	LPSTR linea = NULL;
	while(*(ss->vive)) {
		if(!(linea = fgets(buffer, 1000, arch))) break;
		char *tbuff = trim(buffer);
		if(*tbuff == '#') { // todavia hay lineas:
			if(ss->fuzzy) cnt = ss->song->fuzzycomp(tbuff);
			else cnt = ss->song->comp(tbuff);
			if(cnt) {  //se encontro!!
#ifdef _UNICODE
				LPWSTR t_tbuff = tsUTF8toUNICODE(tbuff+cnt);
#else
				LPSTR t_tbuff = tbuff+cnt;
#endif
				*(ss->filename) = new TCHAR[lstrlen(*(ss->sHomeDir)) + lstrlen(t_tbuff) + 20];
				wsprintf(*(ss->filename), _T("%sCache\\%s\\%s"), *(ss->sHomeDir), Idx, t_tbuff);
#ifdef _UNICODE
				delete []t_tbuff;
#endif
				break;
			}
		}
	}
	FileClose(arch);
	if(!*(ss->filename)) return 1;
	return 0;

}
int CLyricsCache::Update(CSong *song, LPTSTR filename, LPTSTR newfilename, UpdateDB *lpUDB)
{
	char snum[30];
	int ret = 0;
	symboltable tabla;
	DWORD msg = MSG_UPDATE;
	static int init;
	static int qs;
	if(WaitForSingleObject( m_hURLMutex, 50 ) != WAIT_TIMEOUT) {

		if(!song) init = -1;

		tabla.addsymbol("#_UDB_files#", _itoa(lpUDB->files, snum, 10));
		tabla.addsymbol("#_UDB_total#", _itoa(lpUDB->totfiles, snum, 10));
		tabla.addsymbol("#_UDB_CacheDir#", lpUDB->CacheDir);
		switch(lpUDB->action) {
			case lpUDB->head: tabla.addsymbol("#_UDB_action#", "head"); break;
			case lpUDB->body: tabla.addsymbol("#_UDB_action#", "body"); break;
			case lpUDB->foot: tabla.addsymbol("#_UDB_action#", "foot"); break;
		}

		if(filename) tabla.addsymbol("#_lyrics_filename#", filename);
		if(newfilename) tabla.addsymbol("#_new_filename#", newfilename);
		tabla.addsymbol("#_update_filename#", m_sStatusFile);
		if(init<=0) tabla.addsymbol("#_filename#", m_sSearchFile);
		addConst(msg, &tabla, song);

		if(!Parse(m_sMainScript, 0, &tabla)) {
			if(istrue(tabla.get("#return#"))) ret = 1;
		}
		if(init<=0) {
			showFile(m_sSearchFile);
			qs = 0;
			if(lpUDB->totfiles > 10) qs = 10;
			if(lpUDB->totfiles > 100) qs = 50;
			if(lpUDB->totfiles > 1000) qs = 100;
		}
		if(init++ > qs) init=0;

		ReleaseMutex(m_hURLMutex);
	} 
	return ret;
}
int CLyricsCache::LocalSearch(CSong *song, LPTSTR *filename) 
{
	ARCHIVO arch = ARCHIVO_INVALIDO;
	
	LPTSTR filename_tmp = NULL;
	delete []*filename;
	*filename = NULL;

	if(WaitForSingleObject( m_hFilesMutex, 100 ) == WAIT_TIMEOUT) {
		m_vive=false;
		if(WaitForSingleObject( m_hFilesMutex, 5000 ) == WAIT_TIMEOUT) return 0;
	}
	m_vive=true;

	softsearch ss;
	ss.song = song;
	ss.vive = &m_vive;
	ss.sHomeDir = &m_sHomeDir;
	ss.myIndex = new TCHAR[lstrlen(m_sHomeDir) + 30];
	ss.filename = filename;

	wsprintf(ss.myIndex, _T("%sCache"), m_sHomeDir);
	CreateDirectory(ss.myIndex, NULL);

	wsprintf(ss.myIndex, _T("%sCache\\%03d"), m_sHomeDir, song->Hash());
	CreateDirectory(ss.myIndex, NULL);

	wsprintf(ss.myIndex, _T("%sCache\\Index-%03d.txt"), m_sHomeDir, song->Hash());

	// Buscamos si el archivo esta en cache (guardado en el indice)
	LPTSTR songFile = song->SongFile();
	LPSTR songID = song->SongID();
	size_t largo = strlen(songID);

	bool onIndex = false;

	ss.fuzzy = false;
	EnumIndexSearch(ss.myIndex, (LPARAM)&ss);
	if(*filename) onIndex = true;

	int ret;
	if(!(ret=FileExistsU(*filename))) {
		delete []*filename;
		*filename = NULL;
	}

	if(!*filename) {
		LPTSTR allIndex = new TCHAR[lstrlen(m_sHomeDir) + 20];
		wsprintf(allIndex, _T("%sCache\\Index-???.txt"), m_sHomeDir);
		ss.fuzzy = true;
		ForEachFile(allIndex, EnumIndexSearch, (LPARAM)&ss, 0);
		delete []allIndex;
		if(!(ret=FileExistsU(*filename))) {
			delete []*filename;
			*filename = NULL;
		}
	}

	if(!*filename) {
		*filename = new TCHAR[lstrlen(m_sHomeDir) + lstrlen(songFile) + 11];
		wsprintf(*filename, _T("%sCache\\%03d\\%s"), m_sHomeDir, song->Hash(), songFile);

		if(!onIndex && (ret=FileExistsU(*filename))) {
			arch = FileOpen(ss.myIndex, _T("a"));
			if(arch != ARCHIVO_INVALIDO) {
#ifdef _UNICODE
				LPSTR utf_song = tsTtoUTF8(songFile);
				FilePrint(arch, "%s%s\n", songID, utf_song);
				delete []utf_song;
#else
				FilePrint(arch, "%s%s\n", songID, songFile);
#endif
				FileClose(arch);
			}
		} else {
			for(int i=0; i<HASH_SIZE; i++) {
				filename_tmp = new TCHAR[lstrlen(m_sHomeDir) + lstrlen(songFile) + 11];
				wsprintf(filename_tmp, _T("%sCache\\%03d\\%s"), m_sHomeDir, i, songFile);
				if(!(ret=FileExistsU(filename_tmp))) {
					delete []filename_tmp;
					filename_tmp = NULL;
				} else break;
			}
			if(filename_tmp) {
				delete []*filename;
				*filename = filename_tmp;
				filename_tmp = NULL;
			}
		}
	}

	delete []ss.myIndex;
	ReleaseMutex(m_hFilesMutex);  // UNLOCK (1)
	return ret;
}

