#pragma once
#include "bestlyrics.h"

#include "Song.h"
#include "symbol.h"

#define _MSG_NONET			0x0100
#define _MSG_NOTFOUND		0x0200
#define _MSG_SERVER			0x0400

#define MSG_WELCOME			1
#define MSG_ABOUT			2
#define MSG_UPDATE			3
#define MSG_WRITECSS		4
#define MSG_SEARCHING		5
#define MSG_SHOW			6

#define MSG_NNSEARCHING		MSG_SEARCHING | _MSG_NONET

#define MSG_ERASED			16
#define MSG_NOTERASED		MSG_ERASED | _MSG_NOTFOUND

#define MSG_NONET			17 | _MSG_NONET
#define MSG_NONET_ADD		MSG_NONET | _MSG_NONET | _MSG_SERVER

#define MSG_NOTFOUND		18 | _MSG_NOTFOUND
#define MSG_NOTFOUND_ADD	MSG_NOTFOUND | _MSG_NOTFOUND | _MSG_SERVER

#define MSG_SHOW_CORRECT	19 | _MSG_SERVER
#define MSG_SHOW_ADD		MSG_SHOW_CORRECT | _MSG_NOTFOUND | _MSG_SERVER

#define MSG_ADDED			20 | _MSG_SERVER
#define MSG_NOTADDED		MSG_ADDED | _MSG_SERVER | _MSG_NOTFOUND


struct UpdateDB {
	LPTSTR CacheDir;
	int files;
	int totfiles;
	bool first;
	bool update;
	enum {head, body, foot} action;
};

class CLyricsCache
{
	HANDLE m_hFilesMutex;
	HANDLE m_hURLMutex;
	bool volatile m_vive;
	LPTSTR m_sHomeDir;
	LPTSTR m_sSearchFile;
	LPTSTR m_sMainScript;
	LPTSTR m_sStatusFile;

	LPTSTR m_file;
	CSong *m_sng;

	void showFile(LPTSTR file);
public:
	CLyricsCache();
	~CLyricsCache(void);

	void create(LPTSTR home);
	int LocalSearch(CSong *song, LPTSTR *filename);
	int Update(CSong *song, LPTSTR filename, LPTSTR newfilename, UpdateDB *lpUDB);
	int NetSearch(CSong *song, LPTSTR filename);
	char* BuildAdd(CSong *song);
	char* ApplyAdd(CSong *song);
	int WriteCSS();
	void muestra(DWORD msg, CSong *song=NULL, LPTSTR filename=NULL);
	void refresh();

	bool vive() { return m_vive; }
};

void addConst(DWORD msg, symboltable *stable, CSong *song);
