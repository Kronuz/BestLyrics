#include "song.h"
#include "net.h"
#include "rbl.h"

CSong::CSong()
{
	m_sArtist = NULL;
	m_sTitle = NULL;
	m_sAlbum = NULL;
	m_sYear = NULL;
	m_sGenere = NULL;
	m_sWASong = NULL;
	m_sLyrics = NULL;
	m_sFilename = NULL;
	m_sSongID = NULL;
	m_SongID = 0;
	m_ToDo = nothing;
}

CSong::CSong(CSong *song)
{
	m_sArtist = _tcsdup_new(song->m_sArtist);
	m_sTitle = _tcsdup_new(song->m_sTitle);
	m_sAlbum = _tcsdup_new(song->m_sAlbum);
	m_sYear = _tcsdup_new(song->m_sYear);
	m_sGenere = _tcsdup_new(song->m_sGenere);
	m_sWASong = _tcsdup_new(song->m_sWASong);
	m_sLyrics = _tcsdup_new(song->m_sLyrics);
	m_sFilename = _tcsdup_new(song->m_sFilename);
	m_sSongID = strdup_new(song->m_sSongID);
	m_SongID = song->m_SongID;
	m_ToDo = song->m_ToDo;
}

CSong::CSong(LPCTSTR song, DWORD songid, action todo)
{
	m_sArtist = NULL;
	m_sTitle = NULL;
	m_sAlbum = NULL;
	m_sYear = NULL;
	m_sGenere = NULL;
	m_sLyrics = NULL;
	m_sFilename = NULL;
	m_sSongID = NULL;

	m_sWASong = _tcsdup_new(song);
	m_SongID = songid;
	m_ToDo = todo;
}

CSong::~CSong(void)
{
	delete []m_sArtist;
	delete []m_sTitle;
	delete []m_sAlbum;
	delete []m_sYear;
	delete []m_sGenere;
	delete []m_sWASong;
	delete []m_sLyrics;
	delete []m_sFilename;
	delete []m_sSongID;
}
DWORD CSong::Hash()
{
	DWORD index = 0;
#ifdef _UNICODE
	LPSTR tAuxT = tsUNICODEtoANSI(m_sTitle);
	LPSTR tArtist = tsUNICODEtoANSI(m_sArtist);
#else
	LPSTR tAuxT = tsUTF8toANSI(m_sTitle);
	LPSTR tArtist = tsUTF8toANSI(m_sArtist);
#endif
	LPSTR sAuxT = tAuxT;
	LPSTR sArtist = tArtist;

	LPSTR tTitle = new char[strlen(tAuxT)+1];
	LPSTR sTitle = tTitle;

	int par = 0;
	while(*sAuxT) {
		if(*sAuxT == '(') par++;
		else if(*sAuxT == ')') par--;
		else if(par<=0)  {
			*sTitle++ = *sAuxT;
		}
		sAuxT++;
	}
	*sTitle = '\0';
	sTitle = trim(tTitle);
	delete []tAuxT;

	if(sTitle) while(*sTitle) {
		if(isalnum((int)(*sTitle&0xff))) index = index << 1 ^ tolower(*sTitle);
		else index = index << 1 ^ '.';
		sTitle++;
	}
	if(sArtist) while(*sArtist) {
		if(isalnum((int)(*sArtist&0xff))) index = index << 1 ^ tolower(*sArtist);
		else index = index << 1 ^ '.';
		sArtist++;
	}
	index %= HASH_SIZE;

	delete []tTitle;
	delete []tArtist;
	return index;
}
int CSong::fuzzycomp(LPSTR buff)
{
	LPSTR sArtist=NULL, sTitle=NULL, sAlbum=NULL, sYear=NULL, sGenere=NULL;
	LPSTR dArtist=NULL, dTitle=NULL, dAlbum=NULL, dYear=NULL, dGenere=NULL;
	bool bAr=true, bTi=true, bAl=true, bYe=true, bGe=true;

	int ret = 1;
	LPSTR tmp = strdup_new(buff);
	LPSTR p = tmp;

	if(*p) {			p++; sArtist = m_sArtist?p:NULL;	if(*p=='#') bAr=false; while(*p!='#' && *p) p++; }
	if(*p) { *p='\0';	p++; sTitle = m_sTitle?p:NULL;		if(*p=='#') bTi=false; while(*p!='#' && *p) p++; }
	if(*p) { *p='\0';	p++; sAlbum = m_sAlbum?p:NULL;		if(*p=='#') bAl=false; while(*p!='#' && *p) p++; }
	if(*p) { *p='\0';	p++; sYear = m_sYear?p:NULL;		if(*p=='#') bYe=false; while(*p!='#' && *p) p++; }
	if(*p) { *p='\0';	p++; sGenere = m_sGenere?p:NULL;	if(*p=='#') bGe=false; while(*p!='#' && *p) p++; }
	if(*p) { *p='\0';	p++; }

	if(*p) { if(*p!='#') *p='\0'; else p++; }
	if(*p) { if(*p!='#') *p='\0'; else p++; }
	if(*p) { if(*p!='#') *p='\0'; else p++; }

	sTitle = urldecode(VALUE(trim(sTitle)));
	sAlbum = urldecode(VALUE(trim(sAlbum)));
	sArtist = urldecode(VALUE(trim(sArtist)));
	sYear = urldecode(VALUE(trim(sYear)));
	sGenere = urldecode(VALUE(trim(sGenere)));

	dTitle = tsTtoUTF8(m_sTitle);
	dAlbum = tsTtoUTF8(m_sAlbum);
	dArtist = tsTtoUTF8(m_sArtist);
	dYear = tsTtoUTF8(m_sYear);
	dGenere = tsTtoUTF8(m_sGenere);

	double per = 1;
	int q=0;
	if(sTitle && dTitle) { per *= ::fuzzycmp(sTitle, dTitle); q++; }
	if(sArtist && dArtist) { per *= ::fuzzycmp(sArtist, dArtist); q++; }
	if(sAlbum && dAlbum) { per *= ::fuzzycmp(sAlbum, dAlbum); q++; }
	if(sYear && dYear) { per *= ::fuzzycmp(sYear, dYear); q++; }
	if(sGenere && dGenere) { per *= ::fuzzycmp(sGenere, dGenere); q++; }
	//if(q) per/=q;

	if(!sArtist && !sTitle && !sAlbum && !sYear && !sGenere) ret=0;
	if(!*p) ret = 0;

	if(per < 0.60) ret = 0;
	if(per==1 && 
		(sTitle && !m_sTitle	|| !sTitle && m_sTitle) &&
		(sArtist && !m_sArtist	|| !sArtist && m_sArtist) &&
		(sAlbum && !m_sAlbum	|| !sAlbum && m_sAlbum) &&
		(sYear && !m_sYear		|| !sYear && m_sYear) &&
		(sGenere && !m_sGenere	|| !sGenere && m_sGenere) ) ret=0;

	if(ret) ret = p - tmp;
	
	delete []sArtist;
	delete []sTitle;
	delete []sAlbum;
	delete []sYear;
	delete []sGenere;
	
	delete []dArtist;
	delete []dTitle;
	delete []dAlbum;
	delete []dYear;
	delete []dGenere;

	delete []tmp;
	return ret;
}

int CSong::comp(LPSTR buff)
{
	LPSTR sArtist=NULL, sTitle=NULL, sAlbum=NULL, sYear=NULL, sGenere=NULL;

	int ret = 1;
	LPSTR tmp = strdup_new(buff);
	LPSTR p = tmp;
	LPSTR otra = new CHAR[strlen(buff)+1];

	if(*p) {			p++; sArtist = m_sArtist?p:NULL;	while(*p!='#' && *p) p++; }
	if(*p) { *p='\0';	p++; sTitle = m_sTitle?p:NULL;		while(*p!='#' && *p) p++; }
	if(*p) { *p='\0';	p++; sAlbum = m_sAlbum?p:NULL;		while(*p!='#' && *p) p++; }
	if(*p) { *p='\0';	p++; sYear = m_sYear?p:NULL;		while(*p!='#' && *p) p++; }
	if(*p) { *p='\0';	p++; sGenere = m_sGenere?p:NULL;	while(*p!='#' && *p) p++; }
	if(*p) { *p='\0';	p++; }

	if(*p) { if(*p!='#') *p='\0'; else p++; }
	if(*p) { if(*p!='#') *p='\0'; else p++; }
	if(*p) { if(*p!='#') *p='\0'; else p++; }

	sprintf(otra, "#%s#%s#%s#%s#%s####",
		VALUE(sArtist),
		VALUE(sTitle),
		VALUE(sAlbum),
		VALUE(sYear),
		VALUE(sGenere) );

	LPSTR esta = SongID();
	if(strcmp(esta, otra)) ret = 0;

	if(!sArtist && !sTitle && !sAlbum && !sYear && !sGenere) ret=0;
	if(!*p) ret = 0;

	if(ret) ret = p - tmp;
	
	delete []tmp;
	delete []otra;

	return ret;
}

LPSTR CSong::SongID()
{
	if(m_sSongID) return m_sSongID;

	LPTSTR sTitle = NULL;

	if(m_sTitle) {
		sTitle = new TCHAR[lstrlen(m_sTitle)+1];
		LPTSTR auxs = m_sTitle;
		LPTSTR auxd = sTitle;
		int par=0;
		while(*auxs) {
			if(*auxs == _T('(')) par++;
			else if(*auxs == _T(')')) par--;
			else if(par<=0) {
				par=0;
				*auxd++ = *auxs;
			}
			auxs++;
		}
		*auxd = _T('\0');
	}
	
	size_t ArLen = lstrlen(TVALUE(m_sArtist));
	size_t TiLen = lstrlen(TVALUE(_ttrim(sTitle)));
	size_t AlLen = lstrlen(TVALUE(m_sAlbum));
	size_t YeLen = lstrlen(TVALUE(m_sYear));
	size_t GeLen = lstrlen(TVALUE(m_sGenere));

	LPTSTR tmp = new TCHAR[ArLen + TiLen + AlLen + YeLen + GeLen + 10];
	wsprintf(tmp, _T("#%s#%s#%s#%s#%s####"),
		TVALUE(m_sArtist),
		TVALUE(_ttrim(sTitle)),
		TVALUE(m_sAlbum),
		TVALUE(m_sYear),
		TVALUE(m_sGenere));
	int cal = ArLen + TiLen + AlLen + YeLen + GeLen + 10;

#ifdef _UNICODE
	LPSTR tmp2 = tsTtoUTF8(tmp);
	m_sSongID = urlencode(tmp2);
	delete []tmp2;
#else
	m_sSongID = urlencode(tmp);
#endif

	delete []tmp;
	delete []sTitle;
	return m_sSongID;
}

LPTSTR CSong::SongFile()
{
	if(m_sFilename) return m_sFilename;

	size_t ArLen = lstrlen(TVALUE(m_sArtist));
	size_t TiLen = lstrlen(TVALUE(m_sTitle));
	size_t AlLen = lstrlen(TVALUE(m_sAlbum));
	size_t YeLen = lstrlen(TVALUE(m_sYear));
	size_t GeLen = lstrlen(TVALUE(m_sGenere));

	m_sFilename = new TCHAR[ArLen + TiLen + AlLen + YeLen + GeLen + 15];
	wsprintf( m_sFilename, _T("%s%s%s%s%s%s%s%s.lyr"),
		TVALUE(m_sArtist), (m_sArtist && (m_sTitle || m_sAlbum))?_T(" - "):_T(""),
		TVALUE(m_sTitle), (m_sTitle && m_sAlbum)?_T(" - "):_T(""),
		TVALUE(m_sAlbum), (m_sAlbum && m_sYear)?_T(" ("):_T(""),
		(m_sAlbum && m_sYear)?m_sYear:_T(""), (m_sAlbum && m_sYear)?_T(")"):_T("") );

	LPTSTR q=m_sFilename;
	while(*q) {
		if(	*q==_T('\\')	|| *q==_T('/')	|| *q==_T(':') || 
			*q==_T('*')		|| *q==_T('?')	|| *q==_T('"') || 
			*q==_T('<')		|| *q==_T('>')	|| *q==_T('|'))
			*q = _T('_');
		q = CharNext(q);
	}
	return m_sFilename;
}

#define AISLA(str) { \
	if(str) { \
		str = strchr(str, '=') + 1; \
		char *aux = strchr(str, '&'); \
		if(aux) *aux='\0'; \
	} \
}

int CSong::FillDataURL(LPSTR urlargs)
{
	if(!urlargs) return 0;
	LPSTR sArtist=NULL, sTitle=NULL, sAlbum=NULL, sYear=NULL, sGenere=NULL, sLyrics=NULL, sFilename=NULL, sSongId;
	
	sArtist = stristr(urlargs, "artist=");
	sTitle = stristr(urlargs, "title=");
	sAlbum = stristr(urlargs, "album=");
	sYear = stristr(urlargs, "year=");
	sGenere = stristr(urlargs, "genere=");
	sLyrics = stristr(urlargs, "lyrics=");
	sFilename = stristr(urlargs, "filename=");
	sSongId = stristr(urlargs, "songid=");
	
	AISLA(sArtist);
	AISLA(sTitle);
	AISLA(sAlbum);
	AISLA(sYear);
	AISLA(sGenere);
	AISLA(sLyrics);
	AISLA(sFilename);
	AISLA(sSongId);

	LPSTR SID = urldecode(trim(sSongId));
	if(SID) {
		m_SongID = atoi(SID);
		delete []SID;
	}

	delete []m_sArtist;
	delete []m_sTitle;
	delete []m_sAlbum;
	delete []m_sYear;
	delete []m_sGenere;

#ifdef _UNICODE
	LPSTR utf_sArtist = urldecode(trim(sArtist));
	LPSTR utf_sTitle = urldecode(trim(sTitle));
	LPSTR utf_sAlbum = urldecode(trim(sAlbum));
	LPSTR utf_sYear = urldecode(trim(sYear));
	LPSTR utf_sGenere = urldecode(trim(sGenere));
	LPSTR utf_sLyrics = urldecode(trim(sLyrics));
	LPSTR utf_sFilename = urldecode(trim(sFilename));

	m_sArtist = tsUTF8toUNICODE(utf_sArtist, m_sArtist);
	m_sTitle = tsUTF8toUNICODE(utf_sTitle, m_sTitle);
	m_sAlbum = tsUTF8toUNICODE(utf_sAlbum, m_sAlbum);
	m_sYear = tsUTF8toUNICODE(utf_sYear, m_sYear);
	m_sGenere = tsUTF8toUNICODE(utf_sGenere, m_sGenere);
	m_sLyrics = tsUTF8toUNICODE(utf_sLyrics, m_sLyrics);
	m_sFilename = tsUTF8toUNICODE(utf_sFilename, m_sFilename);

	delete []utf_sArtist;
	delete []utf_sTitle;
	delete []utf_sAlbum;
	delete []utf_sYear;
	delete []utf_sGenere;
	delete []utf_sLyrics;
	delete []utf_sFilename;
#else
	m_sArtist = urldecode(trim(sArtist));
	m_sTitle = urldecode(trim(sTitle));
	m_sAlbum = urldecode(trim(sAlbum));
	m_sYear = urldecode(trim(sYear));
	m_sGenere = urldecode(trim(sGenere));
	m_sLyrics = urldecode(trim(sLyrics));
	m_sFilename = urldecode(trim(sFilename));
#endif
	return (m_sArtist || m_sTitle || m_sAlbum || m_sYear || m_sGenere);
}

#ifdef _UNICODE
	#define DUPT _tcsdup_new
#else
	#define DUPT tsANSItoUTF8
#endif
int CSong::FillData()
{
	if(!m_sWASong) return 0;

	LPTSTR sArtist=NULL, sTitle=NULL, sAlbum=NULL, sYear=NULL, sGenere=NULL;

	LPTSTR PLFormat = _tcsdup_new(gPLFormat);
	LPTSTR format_aux = PLFormat;

	LPTSTR song = _tcsdup_new(m_sWASong);

	LPTSTR song_aux = _tcsends(song, _T(" - Winamp"));
	if(song_aux) *song_aux = _T('\0');
	else song_aux = _tcschr(song, _T('\0'));

	song_aux = CharSub(song, song_aux, 4);
	if(*song_aux == _T('.')) *song_aux = _T('\0');
	else song_aux = CharPrev(song_aux, song);
	if(*song_aux == _T('.')) *song_aux = _T('\0');

	if(isdigit(*song)) {
		song_aux = _tcschr(song, _T(' '));
		if(!song_aux) return 0;
		song_aux = _ttrim(song_aux);
	} else 
		song_aux = _ttrim(song);

	LPTSTR the_song = song_aux;

	while(*format_aux) {
		if(*format_aux == _T('%')) {
			format_aux++;
			switch(*format_aux) {
				case _T('1'): sArtist = song_aux;	break;
				case _T('2'): sTitle = song_aux;	break;
				case _T('3'): sAlbum = song_aux;	break;
				case _T('4'): sYear = song_aux;		break;
				case _T('6'): sGenere = song_aux;	break;
			}
		} else {
			LPTSTR tmp = format_aux;
			tmp=_tcschr(format_aux, _T('%'));
			if(tmp) {
				*tmp = _T('\0');
				song_aux = _tcsstr(song_aux, format_aux);
				if(!song_aux) {
					int ret = 0;
					if(*TVALUE(the_song)) {
						delete []m_sArtist;		m_sArtist = NULL;
						delete []m_sAlbum;		m_sAlbum = NULL;
						delete []m_sYear;		m_sYear = NULL;
						delete []m_sGenere;		m_sGenere = NULL;
						delete []m_sTitle;		m_sTitle = DUPT(the_song);
						ret = 1;
					}
					delete []song;
					delete []PLFormat;
					return ret;
				}
				*song_aux = _T('\0');
				song_aux += lstrlen(format_aux);
				*tmp = _T('%');
				format_aux = CharPrev(format_aux, tmp);
			}
		}
		format_aux = CharNext(format_aux);
	}

	delete []m_sArtist;
	delete []m_sTitle;
	delete []m_sAlbum;
	delete []m_sYear;
	delete []m_sGenere;

	if(*TVALUE(sArtist)) m_sArtist = DUPT(TVALUE(sArtist));
	else m_sArtist = NULL;

	if(*TVALUE(sTitle)) m_sTitle = DUPT(TVALUE(sTitle));
	else m_sTitle = NULL;

	if(*TVALUE(sAlbum)) m_sAlbum = DUPT(TVALUE(sAlbum));
	else m_sAlbum = NULL;

	if(*TVALUE(sYear)) m_sYear = DUPT(TVALUE(sYear));
	else m_sYear = NULL;

	if(*TVALUE(sGenere)) m_sGenere = DUPT(TVALUE(sGenere));
	else m_sGenere = NULL;

	delete []song;
	delete []PLFormat;

	return 1;
}

