#pragma once
#include "bestlyrics.h"

#define HASH_SIZE 31 // prime number

class CSong
{
public:
	LPTSTR m_sArtist;
	LPTSTR m_sTitle;
	LPTSTR m_sAlbum;
	LPTSTR m_sYear;
	LPTSTR m_sGenere;
	LPTSTR m_sWASong;
	LPTSTR m_sLyrics;
	LPTSTR m_sFilename;
	
	LPSTR m_sSongID;

	DWORD m_SongID;
	action m_ToDo;

	DWORD Hash();
	LPSTR SongID();
	LPTSTR SongFile();
	int comp(LPSTR buff);
	int fuzzycomp(LPSTR buff);

	CSong(LPCTSTR song, DWORD songid, action todo);
	CSong(CSong *song);
	CSong();
	~CSong();

	int FillData();
	int FillDataURL(LPSTR urlargs);
};
