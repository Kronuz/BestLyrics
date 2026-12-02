// Uses Bumble-Bee ParGen v1.13 for the lexer and parser
#include <afxmt.h>
#include <process.h>
#include <commdlg.h>
#include <shlobj.h>

//#include "winamp.h"

#include "bestlyrics.h"
#include "crypt.h"

#include "net.h"
#include "song.h"
#include "lyricscache.h"
#include "parser.h"

#define IDC_PLAYLIST_PLAY               40184

#ifdef _DEBUG
_CrtMemState s1, s2, s3;
#endif

CLyricsCache Cache;
// Variables unicas globales:
int gTab;
int gControl;
int gParsing = 0;
bool gCertify = true;
BOOL ServerChanged = FALSE;
// beta = ß
// alpha = a

CHAR PluginDesc[_MAX_PATH];
CHAR gPassword[80] = "PASS";
TCHAR cancion_activa[1024] = _T("");
CHAR URL[1024] = "";

#ifdef _DEBUG
	FILE *gLexLogFile=NULL;
	FILE *gParLogFile=NULL;
	FILE *gMsgLogFile=NULL;
#endif

HANDLE Threads[MAX_THREADS];

DWORD volatile gPantalla;
DWORD volatile gSongID = 1;

bool volatile Updating = false;

// Interface variables:
RECT grScreen;
HWND gPeeker=NULL;
HWND gPeeking=NULL;
COLORREF gInitColor;
COLORREF gColor;
HBITMAP ghBitmap;
BOOL gColorCh = FALSE;
BOOL gVoidFocus = FALSE;
HWND gVentana=NULL;
HANDLE TranslateMutex;
HANDLE XMutex;

LPVOID lpWndProcOldMB;
LPVOID lpWndProcOldIE;
LPVOID lpWndProcOldEQ;
LPVOID lpWndProcOldPE;
LPVOID lpWndProcOld;

typedef LONG (__stdcall *LLAMADA)(struct HWND__ *, unsigned int, unsigned int, long);
#ifdef __cplusplus
BOOL WINAPI _DllMainCRTStartup(HANDLE hInst, ULONG ul_reason_for_call, LPVOID lpReserved)
{
	return TRUE;
}
#endif

BOOL CALLBACK ConfigProc(HWND hwndDlg,UINT uMsg,WPARAM wParam,LPARAM lParam);
void EnableBestLyrics();
void configure(int tab, DWORD control);
void config();
void quit();
int init();
void config_write();
void config_read();

winampGeneralPurposePlugin plugin =
{
	GPPHDR_VER,
		"",
		init,
		config,
		quit,
};

int CALLBACK BrowseCallbackProc(HWND hwnd,
        UINT uMsg, LPARAM lParam, LPARAM lpData)
{
    switch (uMsg) {
		case BFFM_INITIALIZED: {
            /* change the selected folder. */
			LPSTR base, aux;
			base = aux = strdup_new((LPSTR)lpData);
			while(*aux) {
				while(*aux!='\\' && *aux) aux++;
				if(*aux) aux++;
				CHAR tmp = *aux;
				*aux = '\0';
				SendMessage(hwnd, BFFM_SETSELECTION, TRUE, (LPARAM)base);
				if(tmp) *aux++ = tmp;
			}
			delete []base;
            break;
							   }
        case BFFM_SELCHANGED:
            break;
        default:
            break;
    }
    return(0);
}
BOOL BrowseForFolder(HWND hwnd, // parent window.
        LPCSTR lpszRoot,        // root folder.
        LPCTSTR lpszDefault,    // default selection.
        LPTSTR lpszBuffer,      // return buffer.
        LPCTSTR lpszTitle,      // Title.
        UINT ulFlags)		    // Flags.
{
    LPMALLOC pMalloc;
    LPSHELLFOLDER pDesktop;
    LPITEMIDLIST pidlRoot, pidl;
    BROWSEINFO bi;
    BOOL bRet = FALSE;

    if (SHGetMalloc(&pMalloc) != NOERROR) return(FALSE);

    /* gets the ITEMIDLIST for the desktop folder. */
    if (SHGetDesktopFolder(&pDesktop) == NOERROR) {
          WCHAR wszPath[_MAX_PATH];
          ULONG cchEaten;
          ULONG dwAttr;

          /* converts the root path into unicode. */
          MultiByteToWideChar(CP_OEMCP, 0,
              lpszRoot, -1, wszPath, _MAX_PATH);

          /* translates the root path into ITEMIDLIST. */
          if(pDesktop->ParseDisplayName(NULL, NULL, wszPath, &cchEaten, &pidlRoot, &dwAttr) != NOERROR)
              pidlRoot = NULL;

          pDesktop->Release();
    }

    /* fills the structure. */
    bi.hwndOwner = hwnd;
    bi.pidlRoot = pidlRoot;
    bi.pszDisplayName = lpszBuffer;
    bi.lpszTitle = lpszTitle;
    bi.ulFlags = ulFlags;
	bi.lpfn = (BFFCALLBACK)BrowseCallbackProc;
    bi.lParam = (LPARAM)lpszDefault;
	bi.iImage = 0;

    /* invokes the dialog. */
    if ((pidl = SHBrowseForFolder(&bi)) != NULL) {
        bRet = SHGetPathFromIDList(pidl, lpszBuffer);
        pMalloc->Free(pidl);
    }

    /* clean up. */
    if (pidlRoot)
        pMalloc->Free(pidlRoot);
    pMalloc->Release();

    return(bRet);
}

DWORD WINAPI ThreadProc( LPVOID lpParameter )
{
	thread_context *tc = (thread_context *)lpParameter;
	CSong *song = (CSong *)tc->value;

	LPTSTR file = NULL;
	int found = Cache.LocalSearch(song, &file);
	if(!file) song->m_ToDo = nothing;

	if(found) {
		if(song->m_ToDo == cache) song->m_ToDo = cacheNI;
		if(song->m_ToDo == reload) {
			DeleteFile(file);
			song->m_ToDo = cache;
		}
	} else {//CWL
		if(song->m_ToDo == reload) song->m_ToDo = cache;
		if(song->m_ToDo == erase) song->m_ToDo = ENF;
		if(song->m_ToDo == cacheNI) song->m_ToDo = ANI;
	} //LC

	if(song->m_ToDo == load) {
		delete []file;
		file = _tcsdup_new(_T("\\temp.lyr"));
		if(Cache.NetSearch(song, file)) song->m_ToDo = cacheNI;
		else song->m_ToDo = NF;
	}
	if(song->m_ToDo == cache) {
		if(Cache.NetSearch(song, file)) song->m_ToDo = cacheNI;
		else song->m_ToDo = ANF;
	}

	if(song->m_ToDo == cacheNI) Cache.muestra(MSG_SHOW, song, file);

	if(song->m_ToDo == erase) {
		if(!DeleteFile(file)) song->m_ToDo = ENF;
		else Cache.muestra(MSG_ERASED, song, file);
	}

	if(song->m_ToDo == NF) Cache.muestra(MSG_NOTFOUND, song);
	if(song->m_ToDo == ANF) {
		if(found) Cache.muestra(MSG_NOTFOUND_ADD, song, file);
		else Cache.muestra(MSG_NOTFOUND_ADD, song, _T(""));
	}
	if(song->m_ToDo == ANI) {
		if(found) Cache.muestra(MSG_NONET_ADD, song, file);
		else Cache.muestra(MSG_NONET_ADD, song, _T(""));
	}
	if(song->m_ToDo == ENF) Cache.muestra(MSG_NOTERASED, song, file);

	delete []file;
	delete song;
	Threads[tc->thread_num] = NULL;
	return 0;
}

void procesa(action todo)
{
	if(Updating) {
		Sleep(500);
		if(Updating) return;
	}
	// Hay conexion a internet?
	LRESULT Internet = SendMessage(plugin.hwndParent, WM_WA_IPC, 0, IPC_INETAVAILABLE);

	if(*CacheActive=='Y' || *CacheActive=='y') {
		if(todo == load) todo = cache;
	} else {
		if(todo == cache) todo = load;
		if(todo == reload) todo = load;
	}
	if(!Internet) {  // Si no hay creamos el aviso de que no hay:
		if(todo == cache) todo = cacheNI;
		if(todo == load) todo = NI;
		if(todo == reload) todo = ANI;
	} 
	if(todo == NI) Cache.muestra(MSG_NONET);
	if(todo == ANI) Cache.muestra(MSG_NONET_ADD);

	if(todo!=NI && todo!=ANI) {
		Cache.muestra( MSG_SEARCHING | (Internet?0:_MSG_NONET) );

		CSong *song = NULL;
		DWORD dwThreadID = 0;
		HANDLE hThread = NULL;
		thread_context *tc = NULL;
		int TPos;

		song = new CSong(cancion_activa, ++gSongID, todo);
		if(song->FillData()) {
			TPos = ThreadPos(Threads, MAX_THREADS);
			if(TPos!=-1) {
				tc = new thread_context(TPos, (void*)song);
				hThread = CreateThread(NULL, 0, ThreadProc, (void*)tc, 0, &dwThreadID);
			}
		}
		if(hThread == NULL) {
			delete tc;
			delete song;
		}
		else Threads[TPos] = hThread;
	} 
}

///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////

LRESULT CALLBACK WndProcIE(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if(message == WM_KEYDOWN) {
		if((CHAR)wParam=='B') {
			if( (GetAsyncKeyState(VK_CONTROL) & 0x8000) &&
				(GetAsyncKeyState(VK_SHIFT) & 0x8000) ) {
				config();
				return TRUE;
			}
		}
	} 
	LRESULT ret = CallWindowProc((LLAMADA)lpWndProcOldIE, hwnd, message, wParam, lParam);
	return ret;
}
HWND LookWindow(HWND hwnd, LPCTSTR wndclass) 
{
	while(hwnd) {
		TCHAR clase[51];
		GetClassName(hwnd, clase, 50);
		if(CompareString(LOCALE_USER_DEFAULT,
					NORM_IGNORECASE | NORM_IGNOREKANATYPE | NORM_IGNOREWIDTH,
					clase, -1,
					wndclass, -1) == CSTR_EQUAL)
			return hwnd;

		HWND hwnd_tmp = GetWindow(hwnd, GW_CHILD);
		if(hwnd_tmp) hwnd_tmp = LookWindow(hwnd_tmp, wndclass);
		if(hwnd_tmp) return hwnd_tmp;
		hwnd = GetWindow(hwnd, GW_HWNDNEXT);
	}
	return NULL;
}
LRESULT CALLBACK WndProcMB(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if(lpWndProcOldIE == NULL) {
		HWND hwnd_winampie = NULL;
		HWND hwnd_tmp = hwnd;
		// Locate the top window (should be "Winamp Gen")...
		hwnd_tmp = GetAncestor(hwnd, GA_ROOT);
		// now locate the first child of the topwindow...
		hwnd_tmp = GetWindow(hwnd_tmp, GW_CHILD);
		// and then find the explorer window in all its siblings and children...
		hwnd_winampie  = LookWindow(hwnd_tmp, _T("Internet Explorer_Server"));

		if(hwnd_winampie) {
			lpWndProcOldIE = (LPVOID)GetWindowLong(hwnd_winampie, GWL_WNDPROC);
			SetWindowLong(hwnd_winampie, GWL_WNDPROC,(LONG)WndProcIE);
		}
	}
	if(message == WM_KILLFOCUS && gVentana && gVoidFocus) {
		PostMessage(gVentana, WM_USER+100, 0, 0);
		gVoidFocus = FALSE;
	}
	if (message == WM_KEYDOWN) {
		if((CHAR)wParam=='B') {
			if( (GetAsyncKeyState(VK_CONTROL) & 0x8000) &&
				(GetAsyncKeyState(VK_SHIFT) & 0x8000) ) {
				config();
				return TRUE;
			}
		}
	}
	LRESULT ret = CallWindowProc((LLAMADA)lpWndProcOldMB, hwnd, message, wParam,lParam);
	return ret;
}
LRESULT CALLBACK WndProcEQ(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT ret=CallWindowProc((LLAMADA)lpWndProcOldEQ,hwnd,message,wParam,lParam);
	if (message == WM_KEYDOWN) {
		if((CHAR)wParam=='B') {
			if( (GetAsyncKeyState(VK_CONTROL) & 0x8000) &&
				(GetAsyncKeyState(VK_SHIFT) & 0x8000) ) {
				config();
				return TRUE;
			}
		}
	}
	return ret;
}

struct PopS {
	MENUITEMINFO *Item;
	HMENU *Menu;
	LPTSTR lScript;
};

int CALLBACK EnumPopScriptsProc(LPCTSTR lpFile, LPARAM lParam)
{
	PopS *PS = (PopS *)lParam;
					
	PS->Item->dwTypeData = (LPTSTR)lpFile;
	PS->Item->cch = lstrlen(lpFile);
	if(PS->Item->wID > 5110) return 0;

	if(CompareString(LOCALE_USER_DEFAULT,
					NORM_IGNORECASE | NORM_IGNOREKANATYPE | NORM_IGNOREWIDTH,
					lpFile, -1,
					PS->lScript, -1) == CSTR_EQUAL)
		PS->Item->fState = MFS_CHECKED;
	else 
		PS->Item->fState = MFS_UNCHECKED;

	InsertMenuItem(*(PS->Menu), 0, TRUE, PS->Item);

	PS->Item->wID++;
	return 1;
}
LRESULT CALLBACK WndProcPE(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	static HMENU Menu = NULL;
	static int firsttime = 1;
	int i, p;

	LRESULT ret = CallWindowProc((LLAMADA)lpWndProcOldPE,hwnd,message,wParam,lParam);

	if (message == WM_KEYDOWN) {
		if((CHAR)wParam=='B') {
			if( (GetAsyncKeyState(VK_CONTROL) & 0x8000) &&
				(GetAsyncKeyState(VK_SHIFT) & 0x8000) ) {
				config();
				return TRUE;
			}
		}
	}
	if (message == WM_COMMAND) {
		if(LOWORD(wParam) >= 5000 && LOWORD(wParam) <= 5500) {
			LRESULT pos = SendMessage(plugin.hwndParent, WM_WA_IPC, 0, IPC_GETLISTPOS);
			LPSTR pASong = (LPSTR)SendMessage(plugin.hwndParent, WM_WA_IPC, pos, IPC_GETPLAYLISTTITLE);
			LPTSTR pSong = ANSItoT(pASong);

			if (LOWORD(wParam) >= 5010 && LOWORD(wParam) <= 5110) {
				GetMenuString(Menu, LOWORD(wParam),((gScript==gScriptA)?gScriptB:gScriptA), sizeof(gScriptA), MF_BYCOMMAND);
				if(CompareString(LOCALE_USER_DEFAULT,
								NORM_IGNORECASE | NORM_IGNOREKANATYPE | NORM_IGNOREWIDTH,
								(gScript==gScriptA)?gScriptB:gScriptA, -1,
								_T("none"), -1) == CSTR_EQUAL) {
					lstrcpy((gScript==gScriptA)?gScriptB:gScriptA, _T("none, select one"));
					gScript = (gScript==gScriptA)?gScriptB:gScriptA;
				} else {
					gScript = (gScript==gScriptA)?gScriptB:gScriptA;
					wsprintf(cancion_activa, _T("0. %s - Winamp"), pSong);
					procesa(reload);
				}
			} else if (LOWORD(wParam) == 5008) {
				wsprintf(cancion_activa, _T("0. %s - Winamp"), pSong);
				procesa(cacheNI);
			} else if (LOWORD(wParam) == 5009) {
				wsprintf(cancion_activa, _T("0. %s - Winamp"), pSong);
				procesa(erase);
			}
		}
	}

	if (message == WM_INITMENUPOPUP) {
		TCHAR tbleh[_MAX_PATH] = _T("");
		UINT MenuID = GetMenuItemID((HMENU)wParam, 0); // Agregado en Version 1.3
		if(MenuID==IDC_PLAYLIST_PLAY || MenuID==5008) { // Agregado en Version 1.3 (es el menu adecuado?)
			LRESULT pos = SendMessage(plugin.hwndParent, WM_WA_IPC, 0, IPC_GETLISTPOS);
			LPSTR pSong = (LPSTR)SendMessage(plugin.hwndParent, WM_WA_IPC, pos, IPC_GETPLAYLISTTITLE);
			LPTSTR ptSong = ANSItoT(pSong);
			wsprintf(tbleh, _T("0. %s - Winamp"), ptSong);
			if(!*cancion_activa) lstrcpy(cancion_activa, tbleh);
			CSong S(tbleh, NULL, nothing);
			S.FillData();

			TCHAR Sng[50];

			LPTSTR s = Sng;
			ptSong = S.m_sArtist;
			if(!ptSong) ptSong = _T("Unknown Artist");
			for(p=0, i=0; i<20 && *ptSong; i++, ptSong++) {
				*s++ = *ptSong;
			}
			if(i==20) lstrcpy(s-3, _T("..."));
			lstrcpy(s, _T(" - ")); s = _tcschr(s, _T('\0'));
			ptSong = S.m_sTitle;
			if(!ptSong) ptSong = _T("Unknown Title");
			for(p=0, i=0; i<25 && *ptSong; i++, ptSong=CharNext(ptSong)) {
				if(*ptSong == _T('(')) p++;
				else if(*ptSong == _T(')')) p--;
				else if(p==0) {
					_tcsncpy(s, ptSong, 1);
					s = CharNext(s);
				}
			}
			if(i==25) lstrcpy(s-3, _T("..."));
			else *s='\0';
#ifdef _UNICODE
			LPWSTR tSng = Sng;
#else
			CHAR tSng[100];
			tsUTF8toANSI(Sng, tSng);
#endif

			if(Menu) DestroyMenu(Menu);
			Menu = CreatePopupMenu();
			MENUITEMINFO Item;

			memset(&Item, 0, sizeof(Item));
			Item.cbSize = sizeof(MENUITEMINFO);

			if(firsttime) {
				Item.fMask = MIIM_TYPE;
				Item.fType = MFT_SEPARATOR;
				InsertMenuItem((HMENU)wParam, 50, TRUE, &Item);
			}

			Item.fType = MFT_STRING;

			Item.fMask = MIIM_TYPE | MIIM_ID | MIIM_STATE;
			Item.wID = 5010;

			PopS PS;
			PS.Menu = &Menu;
			PS.Item = &Item;
			PS.lScript = gScript;

			wsprintf(tbleh, _T("%s*.site"), CacheDir);
			ForEachFile(tbleh, EnumPopScriptsProc, (LPARAM)&PS, FEF_NOEXT | FEF_NODIR);
			if(CompareString(LOCALE_USER_DEFAULT,
							NORM_IGNORECASE | NORM_IGNOREKANATYPE | NORM_IGNOREWIDTH,
							PS.lScript, -1,
							_T("none, select one"), -1) == CSTR_EQUAL)
				PS.Item->fState = MFS_CHECKED;
			else 
				PS.Item->fState = MFS_UNCHECKED;
			PS.Item->dwTypeData = _T("none");
			PS.Item->cch = lstrlen(_T("none"));
			InsertMenuItem(*(PS.Menu), 0, TRUE, PS.Item);

			Item.fMask = MIIM_TYPE | MIIM_ID | MIIM_STATE;
			Item.wID = 5008;
			if(*EnablePlugin=='Y' || *EnablePlugin=='y') {
				if(*CacheActive=='Y' ||	*CacheActive=='y') {
					wsprintf(tbleh, _T("%s"), translate("Local Refresh Lyrics"));
					Item.fState = 0;
				} else {
					wsprintf(tbleh, _T("%s %s"), translate("Local Refresh Lyrics"), translate("(Cache disabled)"));
					Item.fState = MFS_DISABLED;
				}
			} else {
				wsprintf(tbleh, _T("%s %s"), translate("Local Refresh Lyrics"), translate("(Plugin disabled)"));
				Item.fState = MFS_DISABLED;
			}
			Item.dwTypeData = tbleh;
			Item.cch = lstrlen(tbleh);
			
			int ccc = GetMenuItemCount((HMENU)wParam);
			if(firsttime) InsertMenuItem((HMENU)wParam, 50, TRUE, &Item);
			else SetMenuItemInfo((HMENU)wParam, 5008, FALSE, &Item);

			Item.fMask = MIIM_TYPE | MIIM_ID | MIIM_STATE;
			Item.wID = 5009;
			if(*EnablePlugin=='Y' || *EnablePlugin=='y') {
				if(*CacheActive=='Y' ||	*CacheActive=='y') {
					wsprintf(tbleh, _T("%s:  %s"), translate("Delete lyrics"), tSng);
					Item.fState = 0;
				} else {
					wsprintf(tbleh, _T("%s %s"), translate("Delete lyrics"), translate("(Cache disabled)"));
					Item.fState = MFS_DISABLED;
				}
			} else {
				wsprintf(tbleh, _T("%s %s"), translate("Delete lyrics"), translate("(Plugin disabled)"));
				Item.fState = MFS_DISABLED;
			}
			Item.dwTypeData = tbleh;
			Item.cch = lstrlen(tbleh);
			
			if(firsttime) InsertMenuItem((HMENU)wParam, 50, TRUE, &Item);
			else SetMenuItemInfo((HMENU)wParam, 5009, FALSE, &Item);

			Item.fMask = MIIM_TYPE | MIIM_ID | MIIM_SUBMENU | MIIM_STATE;
			Item.wID = 5007;
			Item.hSubMenu = Menu;
			if(*EnablePlugin=='Y' || *EnablePlugin=='y') {
				wsprintf(tbleh, _T("%s:  %s"), translate("Get lyrics"), tSng);
				Item.fState = 0;
			} else {
				wsprintf(tbleh, _T("%s %s"), translate("Get lyrics"), translate("(Plugin disabled)"));
				Item.fState = MFS_DISABLED;
			}
			Item.dwTypeData = tbleh;
			Item.cch = lstrlen(tbleh);
			if(firsttime) InsertMenuItem((HMENU)wParam, 50, TRUE, &Item);
			else SetMenuItemInfo((HMENU)wParam, 5007, FALSE, &Item);
			firsttime = 0;
		}
	}
	return ret;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	static int iq = 0;
	LPTSTR cancion=(LPTSTR)lParam;

	if (message == WM_TIMER && ++iq==3)
		EnableBestLyrics();

	if (message == WM_KEYDOWN) {
		if((CHAR)wParam=='B') {
			if( (GetAsyncKeyState(VK_CONTROL) & 0x8000) &&
				(GetAsyncKeyState(VK_SHIFT) & 0x8000) ) {
				config();
				return TRUE;
			}
		}
	}

	if(message==12 && (*EnablePlugin=='Y' || *EnablePlugin=='y') ) { 
#ifdef _DEBUG
		fprintf(gMsgLogFile, "Message: 0x%x, (0x%X: %s)", message, cancion, cancion);
#endif
		if(!_tcsends(cancion, _T("[Stopped]"))) {
			if(!_tcsends(cancion, _T("[Paused]"))) {
				if(lstrcmpi(cancion_activa, cancion)) {
					lstrcpy(cancion_activa, cancion);
					procesa(cache);
#ifdef _DEBUG
					fprintf(gMsgLogFile, " Procesada!");
#endif
				}
			}
		}
#ifdef _DEBUG
		fprintf(gMsgLogFile, "\n");
#endif
	}

	return CallWindowProc((LLAMADA)lpWndProcOld,hwnd,message,wParam,lParam);
}

////////////////////////////////////////////////////////////////////////////////////////////////////
void LockCBC(HWND hDlg, int nIDDlgItem)
{
	HWND hwndControl = GetDlgItem(hDlg, nIDDlgItem);
	SendMessage(hwndControl, WM_SETREDRAW, FALSE, 0L);
	SendDlgItemMessage(hDlg, nIDDlgItem, CB_RESETCONTENT, (WPARAM)0, (LPARAM) 0) ;
}
void UnlockCBC(HWND hDlg, int nIDDlgItem)
{
	HWND hwndControl = GetDlgItem(hDlg, nIDDlgItem);
	SendMessage(hwndControl, WM_SETREDRAW, TRUE, 0);
	InvalidateRect(hwndControl, NULL, FALSE);
}

void FillSize(HWND hDlg, int nIDDlgItem)
{
	LockCBC(hDlg, nIDDlgItem);
	for(int i=8;i<=40;i++) {
		TCHAR aux[10];
		wsprintf(aux, _T("%dpx"), i);
		SendDlgItemMessage(hDlg, nIDDlgItem, CB_ADDSTRING, 0, (LONG)(LPTSTR)aux);
		if(i>13	|| i<10) i++;
		if(i>25) i+=2;
	}
	UnlockCBC(hDlg, nIDDlgItem);
}
void FillSizes(HWND hDlg)
{
	FillSize(hDlg, IDC_ALSIZE);
	FillSize(hDlg, IDC_ARSIZE);
	FillSize(hDlg, IDC_TISIZE);
	FillSize(hDlg, IDC_LYSIZE);
	FillSize(hDlg, IDC_LISIZE);
	SetDlgItemTextA(hDlg, IDC_ALSIZE, cssAlSize); 
	SetDlgItemTextA(hDlg, IDC_ARSIZE, cssArSize); 
	SetDlgItemTextA(hDlg, IDC_TISIZE, cssTiSize); 
	SetDlgItemTextA(hDlg, IDC_LYSIZE, cssLySize); 
	SetDlgItemTextA(hDlg, IDC_LISIZE, cssLiSize); 
}

void FillStyle(HWND hDlg, int nIDDlgItem)
{
	LockCBC(hDlg, nIDDlgItem);

	SendDlgItemMessage(hDlg, nIDDlgItem, CB_ADDSTRING, 0, (LONG)(LPTSTR)_T("none"));
	SendDlgItemMessage(hDlg, nIDDlgItem, CB_ADDSTRING, 0, (LONG)(LPTSTR)_T("Capitalize"));
	SendDlgItemMessage(hDlg, nIDDlgItem, CB_ADDSTRING, 0, (LONG)(LPTSTR)_T("UPPERCASE"));
	SendDlgItemMessage(hDlg, nIDDlgItem, CB_ADDSTRING, 0, (LONG)(LPTSTR)_T("lowercase"));

	UnlockCBC(hDlg, nIDDlgItem);
}
void FillStyles(HWND hDlg)
{
	FillStyle(hDlg, IDC_ALSTYLE);
	FillStyle(hDlg, IDC_ARSTYLE);
	FillStyle(hDlg, IDC_TISTYLE);
	FillStyle(hDlg, IDC_LYSTYLE);
	FillStyle(hDlg, IDC_LISTYLE);
	SetDlgItemTextA(hDlg, IDC_ALSTYLE, cssAlStyle); 
	SetDlgItemTextA(hDlg, IDC_ARSTYLE, cssArStyle); 
	SetDlgItemTextA(hDlg, IDC_TISTYLE, cssTiStyle); 
	SetDlgItemTextA(hDlg, IDC_LYSTYLE, cssLyStyle); 
	SetDlgItemTextA(hDlg, IDC_LISTYLE, cssLiStyle); 
}

int CALLBACK EnumFontsProc(LPLOGFONT lplf, LPTEXTMETRIC lptm, DWORD dwStyle, LONG lParam)
{
	//if there is a font to be added, add it.
	if(*(lplf->lfFaceName)) {
		SendDlgItemMessage((HWND)lParam, IDC_ALFONT, CB_ADDSTRING, 0, (LONG)(LPTSTR)lplf->lfFaceName);
		SendDlgItemMessage((HWND)lParam, IDC_ARFONT, CB_ADDSTRING, 0, (LONG)(LPTSTR)lplf->lfFaceName);
		SendDlgItemMessage((HWND)lParam, IDC_TIFONT, CB_ADDSTRING, 0, (LONG)(LPTSTR)lplf->lfFaceName);
		SendDlgItemMessage((HWND)lParam, IDC_LYFONT, CB_ADDSTRING, 0, (LONG)(LPTSTR)lplf->lfFaceName);
		SendDlgItemMessage((HWND)lParam, IDC_LIFONT, CB_ADDSTRING, 0, (LONG)(LPTSTR)lplf->lfFaceName);
	}
	return 1 ;
}
void FillFonts(HWND hDlg)
{
	LockCBC(hDlg, IDC_ALFONT);
	LockCBC(hDlg, IDC_ARFONT);
	LockCBC(hDlg, IDC_TIFONT);
	LockCBC(hDlg, IDC_LYFONT);
	LockCBC(hDlg, IDC_LIFONT);

	SetDlgItemTextA(hDlg, IDC_ALFONT, cssAlFont); 
	SetDlgItemTextA(hDlg, IDC_ARFONT, cssArFont); 
	SetDlgItemTextA(hDlg, IDC_TIFONT, cssTiFont); 
	SetDlgItemTextA(hDlg, IDC_LYFONT, cssLyFont); 
	SetDlgItemTextA(hDlg, IDC_LIFONT, cssLiFont); 

	HDC hdc = GetDC(hDlg);
	EnumFontFamilies(hdc, (LPTSTR)NULL, (FONTENUMPROC)EnumFontsProc, (LONG)hDlg) ;
	ReleaseDC(hDlg, hdc) ;

	UnlockCBC(hDlg, IDC_ALFONT);
	UnlockCBC(hDlg, IDC_ARFONT);
	UnlockCBC(hDlg, IDC_TIFONT);
	UnlockCBC(hDlg, IDC_LYFONT);
	UnlockCBC(hDlg, IDC_LIFONT);
}
int CALLBACK EnumLanguagesProc(LPCTSTR lpFile, LPARAM lParam)
{
	if(CompareString(LOCALE_USER_DEFAULT,
					NORM_IGNORECASE | NORM_IGNOREKANATYPE | NORM_IGNOREWIDTH,
					lpFile, -1,
					_T("English"), -1) != CSTR_EQUAL) {
		SendDlgItemMessage((HWND)lParam, IDC_LANGUAGE, CB_ADDSTRING, 0, (LONG)(LPTSTR)lpFile);
		SendDlgItemMessage((HWND)lParam, IDC_COMBO_LAN1, CB_ADDSTRING, 0, (LONG)(LPTSTR)lpFile);
	}
	return 1;
}

void FillLang(HWND hDlg)
{
	LockCBC(hDlg, IDC_LANGUAGE);
	LockCBC(hDlg, IDC_COMBO_LAN1);

	SetDlgItemText(hDlg, IDC_LANGUAGE, gLang);
	SetDlgItemText(hDlg, IDC_COMBO_LAN1, gLang);

	SendDlgItemMessage(hDlg, IDC_LANGUAGE, CB_ADDSTRING, 0, (LONG)(LPTSTR)_T("English"));
	SendDlgItemMessage(hDlg, IDC_COMBO_LAN1, CB_ADDSTRING, 0, (LONG)(LPTSTR)_T("English"));

	if(*CacheDir) {
		TCHAR filename[_MAX_PATH];
		wsprintf(filename, _T("%s*.mod"), CacheDir);
		ForEachFile(filename, EnumLanguagesProc, (LPARAM)hDlg, FEF_NOEXT | FEF_NODIR | FEF_BEAUTIFY);
	}

	UnlockCBC(hDlg, IDC_LANGUAGE);
	UnlockCBC(hDlg, IDC_COMBO_LAN1);
}

int CALLBACK EnumScriptsProc(LPCTSTR lpFile, LPARAM lParam)
{
	SendDlgItemMessage((HWND)lParam, IDC_SCRIPT, CB_ADDSTRING, 0, (LONG)(LPTSTR)lpFile);
	SendDlgItemMessage((HWND)lParam, IDC_COMBO_SCR1, CB_ADDSTRING, 0, (LONG)(LPTSTR)lpFile);
	return 1;
}
int CALLBACK EnumProgsProc(LPCTSTR lpFile, LPARAM lParam)
{
	SendDlgItemMessage((HWND)lParam, IDC_COMBO_SCR1, CB_ADDSTRING, 0, (LONG)(LPTSTR)lpFile);
	return 1;
}

void FillScripts(HWND hDlg)
{
	LockCBC(hDlg, IDC_SCRIPT);
	LockCBC(hDlg, IDC_COMBO_SCR1);

	SetDlgItemText(hDlg, IDC_SCRIPT, gScript);
	SetDlgItemText(hDlg, IDC_COMBO_SCR1, gScript);

	int s = 0;
	if(*CacheDir) {
		TCHAR filename[_MAX_PATH];
		wsprintf(filename, _T("%s*.site"), CacheDir);
		s += ForEachFile(filename, EnumScriptsProc, (LPARAM)hDlg, FEF_NOEXT | FEF_NODIR);
		wsprintf(filename, _T("%s*.prg"), CacheDir);
		s += ForEachFile(filename, EnumProgsProc, (LPARAM)hDlg, FEF_NODIR);
	}
	if(s==0) {
		SendDlgItemMessage(hDlg, IDC_SCRIPT, CB_ADDSTRING, (WPARAM)0, (LPARAM)(LPTSTR)"");
		SendDlgItemMessage(hDlg, IDC_COMBO_SCR1, CB_ADDSTRING, (WPARAM)0, (LPARAM)(LPTSTR)"");
	} else SendDlgItemMessage(hDlg, IDC_SCRIPT, CB_INSERTSTRING, 0, (LONG)_T("none"));

	UnlockCBC(hDlg, IDC_SCRIPT);
	UnlockCBC(hDlg, IDC_COMBO_SCR1);
}

void LoadLanguage(HWND hwndDlg)
{
	TCHAR lang[_MAX_PATH];
	LPSTR lCont=NULL, aux, aux2, aux3;
	HWND hwndControlScript;

	while(true) {
		LPSTR data = (LPSTR)SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_GETITEMDATA, 0, 0);
		if((int)data == CB_ERR) break;
		delete []data;
		SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_DELETESTRING, 0, 0);
	}

	SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_RESETCONTENT, (WPARAM)0, (LPARAM) 0) ;
	hwndControlScript = GetDlgItem(hwndDlg, IDC_COMBO_LAN2);
	SendMessage(hwndControlScript, WM_SETREDRAW, FALSE, 0L) ;

	lstrcpy(lang, CacheDir);
	GetDlgItemText(hwndDlg, IDC_COMBO_LAN1, lang+CacheDirLen, _MAX_PATH-CacheDirLen);
	if(!_tcsends(lang, _T(".mod"))) lstrcat(lang, _T(".mod"));
	ARCHIVO arch = FileOpen(lang, _T("rb"));
	if(arch != ARCHIVO_INVALIDO) {
		size_t sz = FileGetSize(arch);
		LPSTR buff = new CHAR[sz];
		FileRead(buff, sz, arch);
		FileClose(arch);
		if(!strncmp(buff, "%lang", 5)) {
			lCont = decifra(buff);
			delete []buff;
		} else lCont = buff;
		if(lang_cert) lang_cert = gCertify;
		else gCertify = false;
	}

	aux3 = lCont;
	while(aux3) {
		aux = aux3;
		aux3 = strchr(aux,'\n'); if(aux3) *aux3++='\0';
		aux2 = strchr(aux,'='); if(aux2) *aux2++='\0';
		if(aux2) {
			if(!_strnicmp(trim(aux), "translator", 10)) {
				if(!_stricmp(trim(aux), "translator_by")) {
					SetDlgItemText(hwndDlg, IDC_EDIT_LAN1, _ttrim(UTF8toT(aux2)));
				} else if(!_stricmp(trim(aux), "translator_url")) {
					SetDlgItemText(hwndDlg, IDC_EDIT_LAN2, _ttrim(UTF8toT(aux2)));
				} else if(!_stricmp(trim(aux), "translator_email")) {
					SetDlgItemText(hwndDlg, IDC_EDIT_LAN3, _ttrim(UTF8toT(aux2)));
				} else if(!_stricmp(trim(aux), "translator_version")) {
					SetDlgItemText(hwndDlg, IDC_EDIT_LAN5, _ttrim(UTF8toT(aux2)));
				}
			} else {
				int index = SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_ADDSTRING,
					(WPARAM)0, (LPARAM)(LPTSTR)_ttrim(UTF8toT(aux)));
				SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_SETITEMDATA,
					(WPARAM)index, (LPARAM)(LPTSTR)_tcsdup_new(_ttrim(UTF8toT(aux2))));
			}
		}
	}

	EnableWindow(GetDlgItem(hwndDlg, IDC_COMBO_LAN2), TRUE);
	SendMessage(hwndControlScript, WM_SETREDRAW, TRUE, 0L) ;
	InvalidateRect(hwndControlScript, NULL, FALSE);

	delete []lCont;
}

LPSTR GetColor(HWND hwnd, LPSTR rgb)
{
	CHOOSECOLOR cc;                 // common dialog box structure 
	static COLORREF acrCustClr[16]; 
	static CHAR ret[10];
	DWORD actual=0;
	DWORD aux;

	if(rgb) {
		LPSTR aux=rgb+strlen(rgb)-1;
		DWORD mul=1, num;
		while(aux!=rgb) {
			num=0;
			if(*aux>='0' && *aux<='9') num=*aux-'0';
			else if(*aux>='A' && *aux<='F') num=*aux-'A'+10;
			else if(*aux>='a' && *aux<='f') num=*aux-'a'+10;
			else break;
			actual+=(num*mul);
			mul*=16;
			aux--;
		}
	}

	// Initialize CHOOSECOLOR 
	ZeroMemory(&cc, sizeof(CHOOSECOLOR));
	cc.lStructSize = sizeof(CHOOSECOLOR);
	cc.hwndOwner = hwnd;
	cc.lpCustColors = (LPDWORD) acrCustClr;
	cc.Flags = CC_RGBINIT | CC_FULLOPEN;

	cc.rgbResult=actual&0x00ff00;

	aux=actual&0x0000ff;
	aux<<=16;
	cc.rgbResult|=aux;

	aux=actual&0xff0000;
	aux>>=16;
	cc.rgbResult|=aux;

	if(ChooseColor(&cc)==TRUE) {
		actual=cc.rgbResult&0x00ff00;

		aux=cc.rgbResult&0x0000ff;
		aux<<=16;
		actual|=aux;

		aux=cc.rgbResult&0xff0000;
		aux>>=16;
		actual|=aux;

		sprintf(ret,"#%06X",actual);
	}
	else return 0;

	return ret;
}

HBITMAP CopyScreenToBitmap(LPRECT lpRect) {     
	HDC         hScrDC, hMemDC;         // screen DC and memory DC     
	HBITMAP     hBitmap, hOldBitmap;    // handles to deice-dependent bitmaps     
	int         nX, nY, nX2, nY2;       // coordinates of rectangle to grab     
	int         nWidth, nHeight;        // DIB width and height     
	int         xScrn, yScrn;           // screen resolution      
	// check for an empty rectangle      
	if (IsRectEmpty(lpRect))       
		return NULL;      

	// create a DC for the screen and create     
	// a memory DC compatible to screen DC          
	hScrDC = CreateDC(_T("DISPLAY"), NULL, NULL, NULL);     
	hMemDC = CreateCompatibleDC(hScrDC);      

	// get points of rectangle to grab      
	nX = lpRect->left;     
	nY = lpRect->top;     
	nX2 = lpRect->right;     
	nY2 = lpRect->bottom;      

	// get screen resolution      
	xScrn = GetDeviceCaps(hScrDC, HORZRES);     
	yScrn = GetDeviceCaps(hScrDC, VERTRES);      

	//make sure bitmap rectangle is visible      
	if (nX < 0) nX = 0;     
	if (nY < 0) nY = 0;     
	if (nX2 > xScrn) nX2 = xScrn;     
	if (nY2 > yScrn) nY2 = yScrn;      
	nWidth = nX2 - nX;     
	nHeight = nY2 - nY;      

	// create a bitmap compatible with the screen DC     
	hBitmap = CreateCompatibleBitmap(hScrDC, nWidth, nHeight);      

	// select new bitmap into memory DC     
	hOldBitmap = (HBITMAP)SelectObject(hMemDC, hBitmap);      

	// bitblt screen DC to memory DC     
	BitBlt(hMemDC, 0, 0, nWidth, nHeight, hScrDC, nX, nY, SRCCOPY);      

	// select old bitmap back into memory DC and get handle to     
	// bitmap of the screen          
	hBitmap = (HBITMAP)SelectObject(hMemDC, hOldBitmap);      

	// clean up      
	DeleteDC(hScrDC);     
	DeleteDC(hMemDC);      

	// return handle to the bitmap      
	return hBitmap; 
} 

BOOL PaintBitmap(HDC hDC, LPRECT lpDCRect, HBITMAP hDDB,  LPRECT lpDDBRect,
				 HPALETTE hPal)
{
	HDC         hMemDC;            // Handle to memory DC
	HBITMAP     hOldBitmap;        // Handle to previous bitmap
	HPALETTE    hOldPal1 = NULL;   // Handle to previous palette
	HPALETTE    hOldPal2 = NULL;   // Handle to previous palette
	BOOL        bSuccess = FALSE;  // Success/fail flag

	// Create a memory DC
	hMemDC = CreateCompatibleDC (hDC);
	// If this failed, return FALSE
	if (!hMemDC) return FALSE;

	// If we have a palette, select and realize it
	if (hPal) {
		hOldPal1 = SelectPalette(hMemDC, hPal, TRUE);
		hOldPal2 = SelectPalette(hDC, hPal, TRUE);
		RealizePalette(hDC);
	}

	// Select bitmap into the memory DC
	hOldBitmap = (HBITMAP)SelectObject (hMemDC, hDDB);

	// Make sure to use the stretching mode best for color pictures
	SetStretchBltMode (hDC, COLORONCOLOR);

	bSuccess = BitBlt(hDC, lpDCRect->left, lpDCRect->top,
		lpDCRect->right - lpDCRect->left,
		lpDCRect->bottom - lpDCRect->top, hMemDC, lpDDBRect->left,
		lpDDBRect->top, SRCCOPY);

	// Clean up
	SelectObject(hMemDC, hOldBitmap);
	if (hOldPal1) SelectPalette (hMemDC, hOldPal1, FALSE);
	if (hOldPal2) SelectPalette (hDC, hOldPal2, FALSE);
	DeleteDC (hMemDC);

	// Return with success/fail flag
	return bSuccess;
} 

void capt()
{
	grScreen.left = grScreen.top = 0;
	grScreen.right = GetSystemMetrics(SM_CXSCREEN);
	grScreen.bottom = GetSystemMetrics(SM_CYSCREEN);

	if(ghBitmap) {
		DeleteObject(ghBitmap);
		ghBitmap = NULL;
	}
	ghBitmap = CopyScreenToBitmap(&grScreen);
}

void DrawBoxDC(HDC hDC, int xx, int yy, COLORREF col) 
{
	for(int x=xx;x<=100+xx;x++)
		for(int y=yy;y<=19+yy;y++) {
			if(x==xx || x==100+xx || y==yy || y==19+yy )
				SetPixel(hDC,x,y,0);
			else
				SetPixel(hDC,x,y,col);
		}
}
void DrawBox(HWND hwnd, int xx, int yy, COLORREF col) 
{
	HDC hDC=GetDC(hwnd);
	DrawBoxDC(hDC, xx, yy, col);
	ReleaseDC(hwnd,hDC);
}

BOOL CALLBACK D3Proc(HWND hwndDlg,UINT uMsg,WPARAM wParam,LPARAM lParam)
{
	CHAR ret[10];
	DWORD actual, aux;

    PAINTSTRUCT ps; 
    HDC hdc = NULL; 

	switch (uMsg) {
		case 5001:
			actual=gColor&0x00ff00;

			aux=gColor&0x0000ff;
			aux<<=16;
			actual|=aux;

			aux=gColor&0xff0000;
			aux>>=16;
			actual|=aux;

			sprintf(ret,"#%06X",actual);
			DrawBox(hwndDlg,110,37,gColor);

			SetDlgItemTextA(hwndDlg, IDC_STATIC2, ret);
			return FALSE;

		case WM_NCPAINT:
		case WM_PAINT:
            hdc = BeginPaint(hwndDlg, &ps);
			actual=gColor&0x00ff00;

			aux=gColor&0x0000ff;
			aux<<=16;
			actual|=aux;

			aux=gColor&0xff0000;
			aux>>=16;
			actual|=aux;

			sprintf(ret,"#%06X",actual);
			if(hdc) DrawBoxDC(hdc,110,37,gColor);
			else DrawBox(hwndDlg,110,37,gColor);

			SetDlgItemTextA(hwndDlg, IDC_STATIC2, ret);
		case WM_INITDIALOG:
            if(hdc == NULL) hdc = BeginPaint(hwndDlg, &ps);
			gPeeker=hwndDlg;
			actual=gInitColor&0x00ff00;

			aux=gInitColor&0x0000ff;
			aux<<=16;
			actual|=aux;

			aux=gInitColor&0xff0000;
			aux>>=16;
			actual|=aux;

			sprintf(ret,"#%06X",actual);

			if(hdc) DrawBoxDC(hdc,110,11,gInitColor);
			else DrawBox(hwndDlg,110,11,gInitColor);

			SetDlgItemTextA(hwndDlg, IDC_STATIC1, ret);

			SetDlgItemText(hwndDlg, IDC_STATICsel, translate("Selected"));
			SetDlgItemText(hwndDlg, IDC_STATICpee, translate("Peek"));
			SetWindowText(hwndDlg, translate("Color Preview"));
			
            if(hdc) EndPaint(hwndDlg, &ps);
			return FALSE;
		case WM_DESTROY:
			gPeeker=NULL;
			return FALSE;
		case WM_COMMAND:
			switch (LOWORD(wParam)) {
				case IDCANCEL:
					if(gPeeking) EndDialog(gPeeking,0);
					return TRUE;
			}
	}
	return FALSE;
}

BOOL CALLBACK D2Proc(HWND hwndDlg,UINT uMsg,WPARAM wParam,LPARAM lParam)
{
	HDC hDC;
	static DWORD oldColor;
	switch (uMsg) {
		case WM_ERASEBKGND:
			hDC=GetDC(hwndDlg);
			PaintBitmap(hDC, &grScreen, ghBitmap, &grScreen, NULL);
			ReleaseDC(hwndDlg,hDC);
		case WM_NCPAINT:
		case WM_PAINT:
			return TRUE;

		case WM_SETCURSOR:
			SetCursor(LoadCursor(NULL, IDC_CROSS));
			return TRUE;

		case WM_INITDIALOG:
			gPeeking=hwndDlg;
			gColorCh=FALSE;
			SetCapture(hwndDlg);
			MoveWindow(hwndDlg,0,0,GetSystemMetrics(SM_CXSCREEN),GetSystemMetrics(SM_CYSCREEN),TRUE);
			CreateDialog(plugin.hDllInstance,MAKEINTRESOURCE(IDD_DIALOG3),hwndDlg,D3Proc);
			return FALSE;

		case WM_DESTROY:
			gPeeking=NULL;
			ReleaseCapture();
			return FALSE;

		case WM_MOUSEMOVE:
			hDC=GetDC(hwndDlg);
			gColor=GetPixel(hDC,LOWORD(lParam),HIWORD(lParam));
			ReleaseDC(hwndDlg,hDC);
			if(gPeeker && oldColor!=gColor) {
				SendMessage(gPeeker,5001,0,0);
				oldColor=gColor;
			}

			return TRUE;

		case WM_LBUTTONDOWN:
		case WM_LBUTTONDBLCLK:
			gColorCh=TRUE;
			hDC=GetDC(hwndDlg);
			gColor=GetPixel(hDC,LOWORD(lParam),HIWORD(lParam));
			ReleaseDC(hwndDlg,hDC);

		case WM_RBUTTONDOWN:
		case WM_MBUTTONDOWN:
		case WM_RBUTTONDBLCLK:
		case WM_MBUTTONDBLCLK:
			EndDialog(hwndDlg,0);
			return TRUE;

		case WM_COMMAND:
			switch (LOWORD(wParam)) {
		case IDCANCEL:
			EndDialog(hwndDlg,0);
			return TRUE;
			}
	}
	return FALSE;
}

LPSTR CaptColor(HWND hwnd, LPSTR rgb)
{
	static CHAR ret[10];
	DWORD actual=0;
	DWORD aux;

	if(rgb) {
		LPSTR aux=rgb+strlen(rgb)-1;
		DWORD mul=1, num;
		while(aux!=rgb) {
			num=0;
			if(*aux>='0' && *aux<='9') num=*aux-'0';
			else if(*aux>='A' && *aux<='F') num=*aux-'A'+10;
			else if(*aux>='a' && *aux<='f') num=*aux-'a'+10;
			else break;
			actual+=(num*mul);
			mul*=16;
			aux--;
		}
	}

	gInitColor=actual&0x00ff00;

	aux=actual&0x0000ff;
	aux<<=16;
	gInitColor|=aux;

	aux=actual&0xff0000;
	aux>>=16;
	gInitColor|=aux;

	capt();
	DialogBox(plugin.hDllInstance,MAKEINTRESOURCE(IDD_DIALOG2),hwnd,D2Proc);
	if(gColorCh) {
		actual=gColor&0x00ff00;

		aux=gColor&0x0000ff;
		aux<<=16;
		actual|=aux;

		aux=gColor&0xff0000;
		aux>>=16;
		actual|=aux;

		sprintf(ret,"#%06X",actual);
		return ret;
	}
	return 0;
}

void ColorButton(HWND hwnd, UINT idCtl, LPDRAWITEMSTRUCT lpdis)
{

	CHAR rgb[10];
	DWORD actual=0;
	DWORD aux;

	DWORD color;

	switch(idCtl) {
		case IDC_BUTTON11:
			GetDlgItemTextA(hwnd, IDC_ALCOLOR, rgb, sizeof(rgb));
			break;
		case IDC_BUTTON12:
			GetDlgItemTextA(hwnd, IDC_ARCOLOR, rgb, sizeof(rgb));
			break;
		case IDC_BUTTON13:
			GetDlgItemTextA(hwnd, IDC_TICOLOR, rgb, sizeof(rgb));
			break;
		case IDC_BUTTON14:
			GetDlgItemTextA(hwnd, IDC_LYCOLOR, rgb, sizeof(rgb));
			break;
		case IDC_BUTTON15:
			GetDlgItemTextA(hwnd, IDC_LICOLOR, rgb, sizeof(rgb));
			break;
		case IDC_BUTTON16:
			GetDlgItemTextA(hwnd, IDC_BGCOLOR, rgb, sizeof(rgb));
			break;
		case IDC_BUTTON17:
			GetDlgItemTextA(hwnd, IDC_SCCOLOR, rgb, sizeof(rgb));
			break;
	}

	{
		LPSTR aux=rgb+strlen(rgb)-1;
		DWORD mul=1, num;
		while(aux!=rgb) {
			num=0;
			if(*aux>='0' && *aux<='9') num=*aux-'0';
			else if(*aux>='A' && *aux<='F') num=*aux-'A'+10;
			else if(*aux>='a' && *aux<='f') num=*aux-'a'+10;
			else break;
			actual+=(num*mul);
			mul*=16;
			aux--;
		}
	} 

	color=actual&0x00ff00;

	aux=actual&0x0000ff;
	aux<<=16;
	color|=aux;

	aux=actual&0xff0000;
	aux>>=16;
	color|=aux;

	HBRUSH brush=CreateSolidBrush(color);
	HPEN pen=CreatePen(PS_NULL,1,0);

	HGDIOBJ oldbrush = SelectObject(lpdis->hDC, brush);
	HGDIOBJ oldpen = SelectObject(lpdis->hDC, pen);

	lpdis->rcItem.right++;
	lpdis->rcItem.bottom++;

	Rectangle(lpdis->hDC,lpdis->rcItem.left,lpdis->rcItem.top,lpdis->rcItem.right,lpdis->rcItem.bottom);

	SelectObject(lpdis->hDC, oldpen);
	SelectObject(lpdis->hDC, oldbrush);

	DeleteObject(pen);
	DeleteObject(brush);
}	

void CamaraButton(HWND hwnd, UINT idCtl, LPDRAWITEMSTRUCT lpdis)
{
	HDC hcDC=CreateCompatibleDC(lpdis->hDC);
	HBITMAP bitmap = LoadBitmap(plugin.hDllInstance, MAKEINTRESOURCE(IDB_CAMARA));
	HGDIOBJ pBitmap = SelectObject(hcDC, bitmap);

	BitBlt(lpdis->hDC,lpdis->rcItem.left,lpdis->rcItem.top,20,15,hcDC,0,0,SRCCOPY);

	SelectObject(hcDC, pBitmap);
	DeleteObject(bitmap);
	DeleteDC(hcDC);
}

#define TAB_BASIC		0
#define TAB_ADVANCED	1
#define TAB_LANGUAGES	5 // FIX ME! should be 2
#define TAB_SCRIPT		2
#define TAB_ACK			3

void CreateTabs(HWND hwndDlg) {
	TCITEM Item;
	Item.mask =	TCIF_TEXT;

	SendDlgItemMessage(hwndDlg,	IDC_TAB1, TCM_DELETEALLITEMS, 0, 0);
			
	Item.pszText = translate("Basic Configuration");
	SendDlgItemMessage(hwndDlg,	IDC_TAB1, TCM_INSERTITEM, (WPARAM)TAB_BASIC, (LPARAM)&Item);

	Item.pszText = translate("Advanced Configuration");
	SendDlgItemMessage(hwndDlg,	IDC_TAB1, TCM_INSERTITEM, (WPARAM)TAB_ADVANCED, (LPARAM)&Item);

//	Item.pszText = translate("Languages");
//	SendDlgItemMessage(hwndDlg,	IDC_TAB1, TCM_INSERTITEM, (WPARAM)TAB_LANGUAGES, (LPARAM)&Item);

	Item.pszText = translate("Scripts");
	SendDlgItemMessage(hwndDlg,	IDC_TAB1, TCM_INSERTITEM, (WPARAM)TAB_SCRIPT, (LPARAM)&Item);

	Item.pszText = translate("Acknowledges");
	SendDlgItemMessage(hwndDlg,	IDC_TAB1, TCM_INSERTITEM, (WPARAM)TAB_ACK, (LPARAM)&Item);

	SendDlgItemMessage(hwndDlg,	IDC_TAB1, TCM_SETCURSEL, (WPARAM)gTab, 0);
}

void Selecciona(HWND hwndDlg, int tab)
{
	int show, i;

#ifndef SHARING
	ShowWindow(GetDlgItem(hwndDlg, IDC_ENCRYPT), SW_SHOW);
#endif

	if(tab!=TAB_BASIC) show = SW_HIDE;
	else show = SW_SHOW;
	// Begin 'Basic configuration'
	for(i=DLG_BASIC; i<DLG_BASIC+100; i++) 
		ShowWindow(GetDlgItem(hwndDlg, i), show);

	// Begin 'About BestLyrics'
	for(i=DLG_ABOUT; i<DLG_ABOUT+100; i++) 
		ShowWindow(GetDlgItem(hwndDlg, i), show);

	if(tab!=TAB_ADVANCED) show = SW_HIDE;
	else show = SW_SHOW;
	// Begin 'Color configuration'
	for(i=DLG_COLOR; i<DLG_COLOR+100; i++) 
		ShowWindow(GetDlgItem(hwndDlg, i), show);

	// Begin 'Server Configuration'
	for(i=DLG_SERVER; i <DLG_SERVER+100; i++) 
		ShowWindow(GetDlgItem(hwndDlg, i), show);

	if(tab!=TAB_LANGUAGES) show = SW_HIDE;
	else show = SW_SHOW;
	// Begin 'Languages Configuration'
	for(i=DLG_LANGUAGES; i<DLG_LANGUAGES+100; i++) 
		if(i!=IDC_BUTTON_LAN3) // FIX ME!
		ShowWindow(GetDlgItem(hwndDlg, i), show);

	// End 'Scripts Configuration'
	if(tab!=TAB_SCRIPT) show = SW_HIDE;
	else show = SW_SHOW;
	for(i=DLG_SCRIPTS; i<DLG_SCRIPTS+100; i++) 
		ShowWindow(GetDlgItem(hwndDlg, i), show);

	if(tab!=TAB_LANGUAGES && tab!=TAB_SCRIPT) show = SW_HIDE;
	else show = SW_SHOW;
	ShowWindow(GetDlgItem(hwndDlg, IDC_STATIC_LAN8), show);

	if(tab!=TAB_ACK) show = SW_HIDE;
	else show = SW_SHOW;
	ShowWindow(GetDlgItem(hwndDlg, IDC_EDIT_ACK), show);

}

void Traduce(HWND hwndDlg, BOOL Dialog = TRUE)
{
	TCHAR tmp[1024];

	if(CompareString(LOCALE_USER_DEFAULT,
					NORM_IGNORECASE | NORM_IGNOREKANATYPE | NORM_IGNOREWIDTH,
					oldLang, -1,
					gLang, -1) == CSTR_EQUAL) return;
	lstrcpy(oldLang, gLang);
	if(Dialog) {
		CreateTabs(hwndDlg);
		SetDlgItemText(hwndDlg, IDC_STATICa, translate("Basic configuration"));
		SetDlgItemText(hwndDlg, IDC_STATICb, translate("Colors configuration"));
		SetDlgItemText(hwndDlg, IDC_STATIC2a, translate("Server configuration"));
		SetDlgItemText(hwndDlg, IDC_STATIC2b, translate("About BestLyrics"));
		SetDlgItemText(hwndDlg, IDC_STATIC_LAN1, translate("Language configuration"));
		SetDlgItemText(hwndDlg, IDC_STATIC2c, translate("Use port:"));
		SetDlgItemText(hwndDlg, IDC_CHECK21, translate("Use lyrics server (to be able to save and change lyrics)"));

		SetDlgItemText(hwndDlg, IDC_CHECK3, translate("Enabled Plug-In"));
		SetDlgItemText(hwndDlg, IDC_CHECK2, translate("Enable Cache"));
		SetDlgItemText(hwndDlg, IDC_STATICc, translate("Path:"));
		SetDlgItemText(hwndDlg, IDC_STATICd, translate("Language"));
		SetDlgItemText(hwndDlg, IDC_DEFAULT, translate("Default values"));
		SetDlgItemText(hwndDlg, IDC_STATICfo, translate("Font"));
		SetDlgItemText(hwndDlg, IDC_STATICsi, translate("Size"));
		SetDlgItemText(hwndDlg, IDC_STATICco, translate("Color"));
		SetDlgItemText(hwndDlg, IDC_STATICst, translate("Style"));
		SetDlgItemText(hwndDlg, IDC_STATICal, translate("Album:"));
		SetDlgItemText(hwndDlg, IDC_STATICar, translate("Artist:"));
		SetDlgItemText(hwndDlg, IDC_STATICti, translate("Title:"));
		SetDlgItemText(hwndDlg, IDC_STATICly, translate("Lyrics:"));
		SetDlgItemText(hwndDlg, IDC_STATICli, translate("Links:"));
		SetDlgItemText(hwndDlg, IDC_STATICbg, translate("Background:"));
		SetDlgItemText(hwndDlg, IDC_STATICsc, translate("Scrollbar:"));
		SetDlgItemText(hwndDlg, IDOK, translate("OK"));

		GetDlgItemText(hwndDlg, IDCANCEL, tmp, sizeof(tmp));
		LPSTR utf_tmp = tsTtoUTF8(tmp);
		SetDlgItemText(hwndDlg, IDCANCEL, translate(utf_tmp));
		delete []utf_tmp;
		SetDlgItemText(hwndDlg, IDAPPLY, translate("Apply"));

		lstrcpy(tmp, translate("translator_by"));
		LPTSTR aux=translate("translator_version");
		if(*aux) {
			if(lang_cert) wsprintf(tmp, _T("%s  (%s)"), tmp, aux);
			else wsprintf(tmp, _T("%s  (%s, not certified!)"), tmp, aux);
		}
		SetDlgItemText(hwndDlg, IDC_TRANSLATION, tmp);
		RedrawWindow(hwndDlg, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	}

	if(stristr(URL, "BestLyrics.html") && gPantalla) {
		Cache.muestra(gPantalla);
		gVoidFocus = TRUE;
	}
}

int UpdateLanguage(HWND hwndDlg, int langIndex, bool force=false) {
	TCHAR aux[_MAX_PATH];
	int index;
	if(force) { index = langIndex; }
	else index = SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_GETCURSEL, 0, 0);
	if(langIndex != -1 && (index != langIndex || force) && index != -1) {
		GetDlgItemText(hwndDlg, IDC_EDIT_LAN4, aux, _MAX_PATH);
		if(!*aux) return langIndex; // FIX ME!! (ahorita no hace nada si no hay valores)
		LPTSTR data = (LPTSTR)SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_GETITEMDATA, langIndex, 0);
		if(CompareString(LOCALE_USER_DEFAULT,
						NORM_IGNORECASE | NORM_IGNOREKANATYPE | NORM_IGNOREWIDTH,
						aux, -1,
						data, -1) != CSTR_EQUAL) {
			delete []data;
			data = _tcsdup_new(_ttrim(aux));
		}

		// FIX ME! (correccion temporal, no se hace nada)
		SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_SETITEMDATA,
			(WPARAM)langIndex, (LPARAM)(LPTSTR)_ttrim(data));

/*		SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_DELETESTRING, langIndex, 0);
		GetDlgItemText(hwndDlg, IDC_COMBO_LAN2, aux, _MAX_PATH);
		if(*_ttrim(aux) && *_ttrim(data)) {
			langIndex = SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_ADDSTRING,
				(WPARAM)0, (LPARAM)(LPTSTR)_ttrim(aux));
			SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_SETITEMDATA,
				(WPARAM)langIndex, (LPARAM)(LPTSTR)_ttrim(data));
		} else {
			delete []data;
			index = SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_GETCURSEL, 0, 0);
		}
		langIndex = index;
*/
	}
	return langIndex;
}

#define WM_REINITDIALOG 5500

BOOL CALLBACK ConfigProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	char aux[_MAX_PATH];
	TCHAR taux[_MAX_PATH];
	static TCHAR lLang[_MAX_PATH];
	static int langIndex=-1;
	static BOOL quiet = FALSE;
	static BOOL newtrans = FALSE;

	LPSTR aux2;
	LPTSTR taux2;
	switch (uMsg) {
		case WM_USER+100:
			BringWindowToTop(hwndDlg);
			return FALSE;
		case WM_NOTIFY:
			switch((UINT) wParam) {
				case IDC_TAB1:
					LPNMHDR Sel = (LPNMHDR)lParam;
					if(Sel->code == TCN_SELCHANGE) {
						gTab = TabCtrl_GetCurSel(Sel->hwndFrom);
						Selecciona(hwndDlg, gTab);
					}
					return FALSE;
			}
		case WM_DRAWITEM:
			switch((UINT) wParam) {
				case IDC_BUTTON11:
				case IDC_BUTTON12:
				case IDC_BUTTON13:
				case IDC_BUTTON14:
				case IDC_BUTTON15:
				case IDC_BUTTON16:
				case IDC_BUTTON17:
					ColorButton(hwndDlg, (UINT)	wParam,	(LPDRAWITEMSTRUCT) lParam);	return TRUE;
				case IDC_BUTTON1:
				case IDC_BUTTON2:
				case IDC_BUTTON3:
				case IDC_BUTTON4:
				case IDC_BUTTON5:
				case IDC_BUTTON6:
				case IDC_BUTTON7:
					CamaraButton(hwndDlg, (UINT) wParam, (LPDRAWITEMSTRUCT)	lParam); return TRUE;
			}
			return FALSE;
		case WM_DESTROY:
			gVentana=NULL;
			return FALSE;
		case WM_INITDIALOG:
			quiet=FALSE;
			newtrans=FALSE;
			
			SetDlgItemTextA(hwndDlg, IDC_EDIT_LAN6,
				"    To create a new language module, all you have to do is: a) select and load the English module from the list; b) change the language name; c) edit all fields and translate every sentence; and d) save the changes into the new module; e) test the module, share the module and enjoy."
				);
			SetDlgItemTextA(hwndDlg, IDC_EDIT_SCR2,
				"    To create a new script, all you have to do is: a) find a good internet site with plenty of lyrics; b) understand all the steps involved to successfully get a song's lyrics from the web site (get familiar with all the HTML pages the site sends along the path to the lyrics); c) build up a sequence of HTTP requests needed to get a given lyric from the target site; d) write the script (with the extension .site); e) test the script, share the script and enjoy.\r\n    (You can extract the source code from the scripts included with BestLyrics and learn all you can about them.) Good luck!"
				);

			SetDlgItemText(hwndDlg, IDC_EDIT_ACK, _T("\
I want to thank all people who helped me and collaborated in one way or the other and helped BestLyrics to become what it is today:\r\n\r\n\
	Vixbee for beta testing and support,\r\n\
	Mathieu Zegers for his Nederlands language module,\r\n\
	Roy Glaser for his Hebrew language module,\r\n\
	Vazzago for his Icelandic language module,\r\n\
	nonick for his Italian language module,\r\n\
	bOLo for his Polski language module,\r\n\
	!»»Ð¤®¦Tø$««! for his Português language module,\r\n\
	Yuri Samsonov for his Russian language module,\r\n\
	Zolin for his Swedish language module,\r\n\
	Guaynaiz for his Euskara language module,\r\n\
	Quetzalcoatl for his français language module,\r\n\
	PatPowerMan for his Deutsches language module,\r\n\r\n\
To all of you, thank you very much.\
"));

			lstrcpy(lLang, gLang);
			gVentana=hwndDlg;
			SetWindowText(hwndDlg, szAppCaption);
			SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_ADDSTRING, (WPARAM)0, (LPARAM)(LPTSTR)"");
			EnableWindow(GetDlgItem(hwndDlg, IDC_BUTTON_LAN3), FALSE);
		case WM_REINITDIALOG:
			FillFonts(hwndDlg);
			FillStyles(hwndDlg);
			FillSizes(hwndDlg);
			FillLang(hwndDlg);
			FillScripts(hwndDlg);
			if(!*CacheDir) {
				LPTSTR p = GetWithPath(_T("BestLyrics"));
				SetDlgItemText(hwndDlg, IDC_EDIT1, p);
				delete []p;
			} else SetDlgItemText(hwndDlg, IDC_EDIT1,	CacheDir);
			if(*CacheActive=='Y' ||	*CacheActive=='y') 
				CheckDlgButton(hwndDlg,	IDC_CHECK2,	BST_CHECKED);
			else
				CheckDlgButton(hwndDlg,	IDC_CHECK2,	BST_UNCHECKED);

			if(*EnablePlugin=='Y' || *EnablePlugin=='y') 
				CheckDlgButton(hwndDlg,	IDC_CHECK3,	BST_CHECKED);
			else
				CheckDlgButton(hwndDlg,	IDC_CHECK3,	BST_UNCHECKED);

			if(*ServerActive=='Y' || *ServerActive=='y') 
				CheckDlgButton(hwndDlg,	IDC_CHECK21, BST_CHECKED);
			else
				CheckDlgButton(hwndDlg,	IDC_CHECK21, BST_UNCHECKED);

			SetDlgItemTextA(hwndDlg, IDC_EDIT21, gPort); //Agregado	en la Version 2.6

			SetDlgItemTextA(hwndDlg, IDC_ALCOLOR, cssAlColor); //Agregado en	la Version 2.0
			SetDlgItemTextA(hwndDlg, IDC_ARCOLOR, cssArColor); //Agregado en	la Version 2.0
			SetDlgItemTextA(hwndDlg, IDC_TICOLOR, cssTiColor); //Agregado en	la Version 2.0
			SetDlgItemTextA(hwndDlg, IDC_LYCOLOR, cssLyColor); //Agregado en	la Version 2.0
			SetDlgItemTextA(hwndDlg, IDC_LICOLOR, cssLiColor); //Agregado en	la Version 2.0

			SetDlgItemTextA(hwndDlg, IDC_BGCOLOR, cssBackground); //Agregado	en la Version 2.0
			SetDlgItemTextA(hwndDlg, IDC_SCCOLOR, cssScroll); //Agregado	en la Version 2.0

			ServerChanged = FALSE;
			EnableWindow(GetDlgItem(hwndDlg, IDAPPLY), FALSE);
			EnableWindow(GetDlgItem(hwndDlg, IDC_BUTTON_LAN2), FALSE);
			{
				*oldLang='\0';
				int gP = gPantalla;
				gPantalla = 0;
				Traduce(hwndDlg, !quiet);
				gPantalla = gP;

				symboltable tabla;
				lstrcpy(taux, CacheDir);
				LPTSTR aux2 = _tcschr(taux, _T('\0'));

				GetDlgItemText(hwndDlg,	IDC_COMBO_SCR1, aux2, _MAX_PATH-CacheDirLen);
				if(!_tcsends(taux, _T(".prg")))
					if(!_tcsends(taux,_T(".site")))
						lstrcat(taux, _T(".site"));
					
				symbol *ret = NULL;
				addConst(MSG_ABOUT, &tabla, NULL);
				if(!Parse(taux, NULL, &tabla))
					ret = tabla.get("#return#");
				LPTSTR tmp = tsUTF8toT(trim(M_VALUE(ret)));
				SetDlgItemText(hwndDlg, IDC_EDIT_SCR1, tmp);
				delete []tmp;

				lstrcpy(CharAdd(taux, CacheDirLen), _T("BestLyrics.prg"));
				addConst(MSG_ABOUT, &tabla, NULL);
				ret = NULL;
				if(!Parse(taux, NULL, &tabla))
					ret = tabla.get("#return#");
				tmp = tsUTF8toT(trim(M_VALUE(ret)));
				SetDlgItemText(hwndDlg, IDC_EDIT2, tmp);
				delete []tmp;
			}

			SendDlgItemMessage(hwndDlg,	IDC_TAB1, TCM_SETCURSEL, (WPARAM)gTab, 0);
			Selecciona(hwndDlg, gTab);
			if(gControl) SetFocus(GetDlgItem(hwndDlg, gControl));
			gControl=0;
			SetDlgItemText(hwndDlg, IDCANCEL, translate("Close"));
			return FALSE;
		case WM_COMMAND:
			switch (LOWORD(wParam))	{
				case IDC_LANGUAGE:
					if(HIWORD(wParam) == CBN_SELCHANGE)	{
						LRESULT	nCurrentSelection;
						nCurrentSelection =	SendDlgItemMessage(hwndDlg,
							IDC_LANGUAGE, CB_GETCURSEL,	0, 0);

						SendDlgItemMessage(hwndDlg,	IDC_LANGUAGE,
							CB_GETLBTEXT, nCurrentSelection,
							(LPARAM) (LPCTSTR)((gLang==gLangA)?gLangB:gLangA));
						
						WaitForSingleObject(TranslateMutex, INFINITE);
						gLang = ((gLang==gLangA)?gLangB:gLangA);
						ReleaseMutex(TranslateMutex);

						Traduce(hwndDlg);
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
					}
					if(HIWORD(wParam) == CBN_EDITUPDATE) {
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
					}
					return FALSE;
				case IDC_ALFONT:
				case IDC_ALSIZE:
				case IDC_ALSTYLE:
				case IDC_ARFONT:
				case IDC_ARSIZE:
				case IDC_ARSTYLE:
				case IDC_TIFONT:
				case IDC_TISIZE:
				case IDC_TISTYLE:
				case IDC_LYFONT:
				case IDC_LYSIZE:
				case IDC_LYSTYLE:
				case IDC_LIFONT:
				case IDC_LISIZE:
				case IDC_LISTYLE:
				case IDC_SCRIPT:
					if(HIWORD(wParam) == CBN_EDITUPDATE	|| HIWORD(wParam) == CBN_SELCHANGE) {
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
					}
					return FALSE;
				case IDC_CHECK21: ServerChanged = TRUE;
				case IDC_CHECK2:
				case IDC_CHECK3:
					if(!quiet) {
						SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
						EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
					}
					return FALSE;
				case IDC_EDIT21: if(HIWORD(wParam) == EN_CHANGE) ServerChanged = TRUE;
				case IDC_EDIT1:
				case IDC_EDIT2:
					if(HIWORD(wParam) == EN_CHANGE) {
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
					}
					return FALSE;
#ifndef SHARING
				case IDC_ENCRYPT:
					encrypt();
					return FALSE;
#endif
				case IDC_BUTTON1:
					GetDlgItemText(hwndDlg,	IDC_ALCOLOR, taux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2 = CaptColor(hwndDlg, aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg, IDC_ALCOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
					}
					return FALSE;
				case IDC_BUTTON2:
					GetDlgItemText(hwndDlg,	IDC_ARCOLOR, taux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2=CaptColor(hwndDlg,aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg, IDC_ARCOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
					}
					return FALSE;
				case IDC_BUTTON3:
					GetDlgItemText(hwndDlg,	IDC_TICOLOR, taux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2=CaptColor(hwndDlg,aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg, IDC_TICOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
					}
					return FALSE;
				case IDC_BUTTON4:
					GetDlgItemText(hwndDlg,	IDC_LYCOLOR, taux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2=CaptColor(hwndDlg,aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg, IDC_LYCOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
					}
					return FALSE;
				case IDC_BUTTON5:
					GetDlgItemText(hwndDlg,	IDC_LICOLOR, taux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2=CaptColor(hwndDlg,aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg, IDC_LICOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
					}
					return FALSE;
				case IDC_BUTTON6:
					GetDlgItemText(hwndDlg,	IDC_BGCOLOR, taux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2=CaptColor(hwndDlg,aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg, IDC_BGCOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
					}
					return FALSE;
				case IDC_BUTTON7:
					GetDlgItemText(hwndDlg, IDC_SCCOLOR, taux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2=CaptColor(hwndDlg,aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg, IDC_SCCOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
					}
					return FALSE;

				case IDC_BUTTON11:
					GetDlgItemTextA(hwndDlg, IDC_ALCOLOR, aux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2=GetColor(hwndDlg, aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg, IDC_ALCOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
						RedrawWindow(hwndDlg,NULL,NULL,RDW_INVALIDATE |	RDW_UPDATENOW);
					}
					return FALSE;
				case IDC_BUTTON12:
					GetDlgItemTextA(hwndDlg, IDC_ARCOLOR, aux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2=GetColor(hwndDlg, aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg, IDC_ARCOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
						RedrawWindow(hwndDlg,NULL,NULL,RDW_INVALIDATE |	RDW_UPDATENOW);
					}
					return FALSE;
				case IDC_BUTTON13:
					GetDlgItemTextA(hwndDlg, IDC_TICOLOR, aux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2=GetColor(hwndDlg,aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg,	IDC_TICOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
						RedrawWindow(hwndDlg,NULL,NULL,RDW_INVALIDATE |	RDW_UPDATENOW);
					}
					return FALSE;
				case IDC_BUTTON14:
					GetDlgItemTextA(hwndDlg, IDC_LYCOLOR, aux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2=GetColor(hwndDlg,aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg, IDC_LYCOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
						RedrawWindow(hwndDlg,NULL,NULL,RDW_INVALIDATE |	RDW_UPDATENOW);
					}
					return FALSE;
				case IDC_BUTTON15:
					GetDlgItemTextA(hwndDlg,	IDC_LICOLOR, aux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2=GetColor(hwndDlg,aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg, IDC_LICOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
						RedrawWindow(hwndDlg,NULL,NULL,RDW_INVALIDATE |	RDW_UPDATENOW);
					}
					return FALSE;
				case IDC_BUTTON16:
					GetDlgItemTextA(hwndDlg,	IDC_BGCOLOR, aux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2=GetColor(hwndDlg,aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg, IDC_BGCOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
						RedrawWindow(hwndDlg,NULL,NULL,RDW_INVALIDATE |	RDW_UPDATENOW);
					}
					return FALSE;
				case IDC_BUTTON17:
					GetDlgItemTextA(hwndDlg,	IDC_SCCOLOR, aux, _MAX_PATH);	//Agregado en la Version 2.0
					aux2=GetColor(hwndDlg,aux);
					if(aux2) {
						SetDlgItemTextA(hwndDlg, IDC_SCCOLOR, aux2);	//Agregado en la Version 2.0
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
						RedrawWindow(hwndDlg,NULL,NULL,RDW_INVALIDATE |	RDW_UPDATENOW);
					}
					return FALSE;
				case IDC_DEFAULT:
					SetDlgItemTextA(hwndDlg,	IDC_ALFONT,	 "Verdana"); //Agregado	en la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_ALSIZE,	 "14px"); //Agregado en	la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_ALCOLOR, "#FF0000"); //Agregado	en la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_ALSTYLE, "Capitalize");	//Agregado en la Version 2.0

					SetDlgItemTextA(hwndDlg,	IDC_ARFONT,	 "Verdana"); //Agregado	en la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_ARSIZE,	 "14px"); //Agregado en	la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_ARCOLOR, "#00FF00"); //Agregado	en la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_ARSTYLE, "Capitalize");	//Agregado en la Version 2.0

					SetDlgItemTextA(hwndDlg,	IDC_TIFONT,	 "Verdana"); //Agregado	en la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_TISIZE,	 "15px"); //Agregado en	la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_TICOLOR, "#FFFFFF"); //Agregado	en la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_TISTYLE, "Capitalize");	//Agregado en la Version 2.0

					SetDlgItemTextA(hwndDlg,	IDC_LYFONT,	 "Verdana"); //Agregado	en la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_LYSIZE,	 "13px"); //Agregado en	la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_LYCOLOR, "#FFFFFF"); //Agregado	en la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_LYSTYLE, "none"); //Agregado en	la Version 2.0

					SetDlgItemTextA(hwndDlg,	IDC_LIFONT,	 "Verdana"); //Agregado	en la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_LISIZE,	 "15px"); //Agregado en	la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_LICOLOR, "#FF9900"); //Agregado	en la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_LISTYLE, "none"); //Agregado en	la Version 2.0

					SetDlgItemTextA(hwndDlg,	IDC_BGCOLOR, "#000000"); //Agregado	en la Version 2.0
					SetDlgItemTextA(hwndDlg,	IDC_SCCOLOR, "#000000"); //Agregado	en la Version 2.0
					RedrawWindow(hwndDlg,NULL,NULL,RDW_INVALIDATE |	RDW_UPDATENOW);
					//UpdateWindow(hwndDlg);
					if(!quiet) {
						SetDlgItemText(hwndDlg, IDCANCEL, translate("Cancel"));
						EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
					}
					return FALSE;
				case IDC_BUTTON_LAN1: // Load
					{
						langIndex=0;
						LoadLanguage(hwndDlg);
						if(SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_GETLBTEXT, langIndex, (LPARAM)(LPTSTR)taux) != CB_ERR)
							SetDlgItemText(hwndDlg, IDC_COMBO_LAN2, taux);
						LPTSTR tdata = (LPTSTR)SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_GETITEMDATA, langIndex, 0);
						if((int)tdata!=CB_ERR) SetDlgItemText(hwndDlg, IDC_EDIT_LAN4, tdata);
						SetFocus(GetDlgItem(hwndDlg, IDC_COMBO_LAN2));
						EnableWindow(GetDlgItem(hwndDlg, IDC_BUTTON_LAN2), FALSE);
						EnableWindow(GetDlgItem(hwndDlg, IDC_BUTTON_LAN3), FALSE);
						newtrans=FALSE;
						return FALSE;
					}
				case IDC_BUTTON_LAN2: // Save
					{
						CHAR aux2[5];
						GetDlgItemText(hwndDlg, IDC_COMBO_LAN1, taux, _MAX_PATH);
						if(*taux) GetDlgItemText(hwndDlg, IDC_EDIT_LAN1, taux, _MAX_PATH);
						if(*taux) GetDlgItemText(hwndDlg, IDC_EDIT_LAN2, taux, _MAX_PATH);
						if(*taux) GetDlgItemText(hwndDlg, IDC_EDIT_LAN3, taux, _MAX_PATH);
						if(*taux) GetDlgItemText(hwndDlg, IDC_EDIT_LAN5, taux, _MAX_PATH);
						if(!*taux) {
							MessageBox(hwndDlg, _T("You must fill all translator fields before saving."), _T("BestLyrics Warning"), MB_OK | MB_ICONWARNING);
							return FALSE;
						}

						langIndex = UpdateLanguage(hwndDlg, langIndex, true);
						if(langIndex == CB_ERR) langIndex = 0;

						lstrcpy(taux, CacheDir);
						GetDlgItemText(hwndDlg, IDC_COMBO_LAN1, CharAdd(taux, CacheDirLen), _MAX_PATH-CacheDirLen);
						if(!_tcsends(taux,_T(".mod"))) lstrcat(taux, _T(".mod"));
						ARCHIVO arch = FileOpen(taux, _T("rb"));
						if(arch != ARCHIVO_INVALIDO) {
							FileRead(aux2, 5, arch);
							FileClose(arch);
							if(!_strnicmp(aux2, "%lang", 5)) {
								int ret = MessageBox(hwndDlg, _T("The language module already exists and it is certified!\nAre you sure you want to continue and overwrite the certified module?"), _T("BestLyrics Warning"), MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2);
								if(ret==IDNO) return FALSE;
							}
						}
						arch = FileOpen(taux, _T("w"));
						if(arch == ARCHIVO_INVALIDO) {
							MessageBox(hwndDlg, _T("The language module can not be saved,\n check the filename and try again."), _T("BestLyrics Warning"), MB_OK | MB_ICONWARNING);
							return FALSE;
						}
						while(true) {
							if(SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_GETLBTEXT , 0, (WPARAM)taux) == CB_ERR) break;
							LPTSTR tdata = (LPTSTR)SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_GETITEMDATA, 0, 0);
							if((int)tdata == CB_ERR) break;
							LPSTR aux2 = strdup_new(trim(TtoUTF8(taux)));
							LPSTR data2 = trim(TtoUTF8(tdata));
							if(*aux2 && *data2)
								FilePrint(arch, "%s=%s\n", aux2, data2);
							delete []aux2;
							delete []tdata;
							SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_DELETESTRING, 0, 0);
						}
						GetDlgItemText(hwndDlg, IDC_COMBO_LAN1, taux, _MAX_PATH);
						SetDlgItemText(hwndDlg, IDC_LANGUAGE, taux);
						FilePrint(arch, "translator_language=%s\n", trim(TtoUTF8(taux)));

						GetDlgItemText(hwndDlg, IDC_EDIT_LAN1, taux, _MAX_PATH);
						SetDlgItemText(hwndDlg, IDC_EDIT_LAN1, _T(""));
						FilePrint(arch, "translator_by=%s\n", trim(TtoUTF8(taux)));

						GetDlgItemText(hwndDlg, IDC_EDIT_LAN2, taux, _MAX_PATH);
						SetDlgItemText(hwndDlg, IDC_EDIT_LAN2, _T(""));
						FilePrint(arch, "translator_url=%s\n", trim(TtoUTF8(taux)));

						GetDlgItemText(hwndDlg, IDC_EDIT_LAN3, taux, _MAX_PATH);
						SetDlgItemText(hwndDlg, IDC_EDIT_LAN3, _T(""));
						FilePrint(arch, "translator_email=%s\n", trim(TtoUTF8(taux)));

						GetDlgItemText(hwndDlg, IDC_EDIT_LAN5, taux, _MAX_PATH);
						SetDlgItemText(hwndDlg, IDC_EDIT_LAN5, _T(""));
						FilePrint(arch, "translator_version=%s\n", trim(TtoUTF8(taux)));
						FileClose(arch);

						SetDlgItemText(hwndDlg, IDC_COMBO_LAN2, _T(""));
						SetDlgItemText(hwndDlg, IDC_EDIT_LAN4, _T(""));

						SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_ADDSTRING, (WPARAM)0, (LPARAM)(LPTSTR)_T(""));
						
						EnableWindow(GetDlgItem(hwndDlg, IDC_BUTTON_LAN2), FALSE);
						EnableWindow(GetDlgItem(hwndDlg, IDC_BUTTON_LAN3), FALSE);
						if(!quiet) {
							SetDlgItemText(hwndDlg, IDCANCEL, translate("Close"));
							EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), TRUE);
						}
						return FALSE;
					}
				case IDC_BUTTON_LAN3: // Add
					{
						int data = SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_GETITEMDATA, 0, 0);
						if(data == 0) SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_DELETESTRING, 0, 0);

						GetDlgItemText(hwndDlg, IDC_COMBO_LAN2, taux, _MAX_PATH);
						langIndex = SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_FINDSTRINGEXACT, -1, (LPARAM)(LPTSTR)taux);
						if(langIndex != CB_ERR) {
							LPSTR data = (LPSTR)SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_GETITEMDATA, langIndex, 0);
							delete []data;
						} else {
							LPTSTR taux2 = _ttrim(taux);
							if(!*taux2) langIndex = CB_ERR;
							langIndex = SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_ADDSTRING,
								(WPARAM)0, (LPARAM)taux2);
						}
						if(langIndex != CB_ERR) {
							GetDlgItemText(hwndDlg, IDC_EDIT_LAN4, taux, _MAX_PATH);
							LPTSTR taux2 = _ttrim(taux);
							if(*taux2) {
								SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_SETITEMDATA,
									(WPARAM)langIndex, (LPARAM)_tcsdup_new(taux2));

								SetDlgItemText(hwndDlg, IDC_EDIT_LAN4, _T(""));
								SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_SETCURSEL, -1, 0);
								
								EnableWindow(GetDlgItem(hwndDlg, IDC_BUTTON_LAN3), FALSE);
								EnableWindow(GetDlgItem(hwndDlg, IDC_BUTTON_LAN2), TRUE);
								SetFocus(GetDlgItem(hwndDlg, IDC_COMBO_LAN2));
								newtrans=FALSE;
							} else {
								langIndex = CB_ERR;
								SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_DELETESTRING, langIndex, 0);
							}
						}
						if(langIndex == CB_ERR) {
							SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_ADDSTRING, (WPARAM)0, (LPARAM)(LPTSTR)"");
							MessageBeep(0);
							langIndex = 0;
						} else langIndex = -1;
					}
					return FALSE;
				case IDC_COMBO_LAN2: // Este es el combo que tiene las cadenas a traducir
					quiet=TRUE;
					if(HIWORD(wParam) == CBN_CLOSEUP) {
						GetDlgItemText(hwndDlg, IDC_COMBO_LAN2, taux, _MAX_PATH);
						if(*taux) SetFocus(GetDlgItem(hwndDlg, IDC_EDIT_LAN4));
					}
					if(HIWORD(wParam) == CBN_SELCHANGE)	{
						langIndex = UpdateLanguage(hwndDlg, langIndex);
						LPTSTR tdata = NULL;
						if(langIndex != CB_ERR) {
							tdata = (LPTSTR)SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_GETITEMDATA, langIndex, 0);
						} else langIndex = 0;
						SetDlgItemText(hwndDlg, IDC_EDIT_LAN4, TVALUE(tdata));
						EnableWindow(GetDlgItem(hwndDlg, IDC_BUTTON_LAN3), FALSE);
						newtrans=FALSE;
					}
					quiet=FALSE;
					if(HIWORD(wParam) == CBN_EDITUPDATE) {
						EnableWindow(GetDlgItem(hwndDlg, IDC_BUTTON_LAN3), TRUE);
					}
				case IDC_COMBO_LAN1: // Este combo contiene la lista de modulos de idioma
					if(HIWORD(wParam) == CBN_EDITUPDATE && !quiet)
						EnableWindow(GetDlgItem(hwndDlg, IDC_BUTTON_LAN2), TRUE);
					return FALSE;
				case IDC_EDIT_LAN1:
				case IDC_EDIT_LAN2:
				case IDC_EDIT_LAN3:
				case IDC_EDIT_LAN5:
					if(HIWORD(wParam) == EN_CHANGE && !quiet)
						EnableWindow(GetDlgItem(hwndDlg, IDC_BUTTON_LAN2), TRUE);
					return FALSE;
				case IDC_EDIT_LAN4:
					if(HIWORD(wParam) == EN_CHANGE && !quiet && newtrans==FALSE) {
						GetDlgItemText(hwndDlg, IDC_COMBO_LAN2, taux, _MAX_PATH);
						if(*taux) {
							EnableWindow(GetDlgItem(hwndDlg, IDC_BUTTON_LAN2), TRUE);
						}
					}
					return FALSE;
				case IDC_COMBO_SCR1:
					if(HIWORD(wParam) == CBN_SELCHANGE)	{
						lstrcpy(taux, CacheDir);

						LRESULT	nCurrentSelection;
						nCurrentSelection =	SendDlgItemMessage(hwndDlg,
							IDC_COMBO_SCR1, CB_GETCURSEL,	0, 0);

						SendDlgItemMessage(hwndDlg,	IDC_COMBO_SCR1,
							CB_GETLBTEXT, nCurrentSelection,
							(LPARAM)(LPCTSTR)CharAdd(taux, CacheDirLen));

						if(!_tcsends(taux,_T(".prg")))
							if(!_tcsends(taux,_T(".site")))
								lstrcat(taux, _T(".site"));

						symboltable tabla;
						addConst(MSG_ABOUT, &tabla, NULL);

						symbol *ret = NULL;
						//MessageBox(0,"About to parse","",MB_OK);
						if(!Parse(taux, NULL, &tabla))
							ret = tabla.get("#return#");
						//MessageBox(0,"Parsed","",MB_OK);
						LPTSTR tmp = tsUTF8toT(trim(M_VALUE(ret)));
						SetDlgItemText(hwndDlg, IDC_EDIT_SCR1, tmp);
						delete []tmp;
					}
					return FALSE;
				case IDC_BUTTON_SCR1:
					{
						lstrcpy(taux, CacheDir);
						GetDlgItemText(hwndDlg,	IDC_COMBO_SCR1, CharAdd(taux, CacheDirLen), _MAX_PATH-CacheDirLen);

						if(!_tcsends(taux,_T(".prg")))
							if(!_tcsends(taux,_T(".site")))
								lstrcat(taux, _T(".site"));

						ARCHIVO arch = FileOpen(taux, _T("rb"));
						if(arch == ARCHIVO_INVALIDO) return FALSE;
	
						size_t filesize = FileGetSize(arch);
						if(filesize > MAX_FILESIZE) filesize = MAX_FILESIZE;
						char *file_buffer = new char[filesize+1];
						int r = FileRead(file_buffer, filesize, arch);
						FileClose(arch);

						file_buffer[r] = '\0';
						if(!strncmp(file_buffer, "%site", 5)) {
							char *dec = decifra(file_buffer);
							delete []file_buffer;
							file_buffer = dec;
						}
						if(file_buffer) {
							*CharAdd(taux, CacheDirLen) = _T('s');
							GetDlgItemText(hwndDlg,	IDC_COMBO_SCR1, CharAdd(taux, CacheDirLen+1), _MAX_PATH-CacheDirLen-1);

							if(!_tcsends(taux,_T(".prg")))
								if(!_tcsends(taux,_T(".site")))
									lstrcat(taux, _T(".site"));

							arch = FileOpen(taux, _T("r"));
							if(arch != ARCHIVO_INVALIDO) {
								FileClose(arch);
								int ret = MessageBox(hwndDlg, _T("The source file for the requested script already exists!\nAre you sure you want to continue and overwrite it?"), _T("BestLyrics Warning"), MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON1);
								if(ret==IDNO) {
									delete []file_buffer;
									return FALSE;
								}
							}
							arch = FileOpen(taux, _T("wb"));
							if(arch != ARCHIVO_INVALIDO) {
								FileWrite(file_buffer, strlen(file_buffer), arch);
								FileClose(arch);
								MessageBox(hwndDlg, taux, _T("Source file successfully saved as:"), MB_OK);
							} else {
								MessageBox(hwndDlg, _T("The script module can not be saved,\n check the filename and try again."), _T("BestLyrics Warning"), MB_OK | MB_ICONWARNING);
							}
							delete []file_buffer;
						}
						return FALSE;
					}
				case IDC_BUTTON_SCR2:
					{
						lstrcpy(taux, CacheDir);
						GetDlgItemText(hwndDlg,	IDC_COMBO_SCR1, CharAdd(taux, CacheDirLen), _MAX_PATH-CacheDirLen);

						if((taux2=_tcsends(taux,_T(".prg")))) *taux2 = _T('\0');
						lstrcat(taux, _T(".log"));
						ARCHIVO arch = FileOpen(taux, _T("rb"));
						if(arch != ARCHIVO_INVALIDO) {
							size_t sz = FileGetSize(arch);
							LPSTR tmp = new char[sz+1];
							FileRead(tmp, sz, arch);
							tmp[sz]='\0';
							FileClose(arch);
							LPTSTR tmp2 = tsUTF8toT(trim(tmp));
							SetDlgItemText(hwndDlg, IDC_EDIT_SCR1, tmp2);
							delete []tmp;
							delete []tmp2;
						} else
							SetDlgItemText(hwndDlg, IDC_EDIT_SCR1, _T("No log file!"));
					}
					return FALSE;
				case IDC_BUTTON_PATH:
					if(BrowseForFolder(hwndDlg, 0, CacheDir, taux, translate("Please select the folder where BestLyrics' folder is to be stored:"), 0)) {
						if(!(taux2=_tcsends(taux, _T("\\BestLyrics")))) lstrcat(taux, _T("\\BestLyrics"));
						SetDlgItemText(hwndDlg, IDC_EDIT1, taux);
					}
					return FALSE;
				case IDAPPLY:
					quiet=TRUE;
					tstranslate(NULL,NULL,0);

					EnableWindow(GetDlgItem(hwndDlg,IDAPPLY), FALSE);
				case IDOK:
					GetDlgItemText(hwndDlg,	IDC_EDIT1, taux, _MAX_PATH);
					taux2 = _ttrim(taux);
					if(!_tcsends(taux, _T("\\"))) lstrcat(taux, _T("\\"));
					SetDlgItemText(hwndDlg, IDC_EDIT1, taux);
					lstrcpy((CacheDir==CacheDirA)?CacheDirB:CacheDirA, taux);
					CacheDir = (CacheDir==CacheDirA)?CacheDirB:CacheDirA;
					CacheDirLen = lstrlen(CacheDir);

					GetDlgItemText(hwndDlg,IDC_SCRIPT,((gScript==gScriptA)?gScriptB:gScriptA),_MAX_PATH);
					if(CompareString(LOCALE_USER_DEFAULT,
									NORM_IGNORECASE | NORM_IGNOREKANATYPE | NORM_IGNOREWIDTH,
									(gScript==gScriptA)?gScriptB:gScriptA, -1,
									_T("none"), -1) == CSTR_EQUAL
									 || !*((gScript==gScriptA)?gScriptB:gScriptA))
						lstrcpy((gScript==gScriptA)?gScriptB:gScriptA, _T("none, select one"));
					gScript	= (gScript==gScriptA)?gScriptB:gScriptA;

					GetDlgItemText(hwndDlg,IDC_LANGUAGE,((gLang==gLangA)?gLangB:gLangA),_MAX_PATH);
					WaitForSingleObject(TranslateMutex, INFINITE);
					gLang = ((gLang==gLangA)?gLangB:gLangA);
					ReleaseMutex(TranslateMutex);
					lstrcpy(lLang, gLang);
					if(LOWORD(wParam) == IDAPPLY)
						SetDlgItemText(hwndDlg,	IDCANCEL, translate("Close"));


					GetDlgItemTextA(hwndDlg,	IDC_ALFONT,	 cssAlFont,	sizeof(cssAlFont));	//Agregado en la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_ALSIZE,	 cssAlSize,	sizeof(cssAlSize));	//Agregado en la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_ALCOLOR, cssAlColor, sizeof(cssAlColor)); //Agregado en	la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_ALSTYLE, cssAlStyle, sizeof(cssAlStyle)); //Agregado en	la Version 2.0

					GetDlgItemTextA(hwndDlg,	IDC_ARFONT,	 cssArFont,	sizeof(cssArFont));	//Agregado en la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_ARSIZE,	 cssArSize,	sizeof(cssArSize));	//Agregado en la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_ARCOLOR, cssArColor, sizeof(cssArColor)); //Agregado en	la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_ARSTYLE, cssArStyle, sizeof(cssArStyle)); //Agregado en	la Version 2.0

					GetDlgItemTextA(hwndDlg,	IDC_TIFONT,	 cssTiFont,	sizeof(cssTiFont));	//Agregado en la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_TISIZE,	 cssTiSize,	sizeof(cssTiSize));	//Agregado en la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_TICOLOR, cssTiColor, sizeof(cssTiColor)); //Agregado en	la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_TISTYLE, cssTiStyle, sizeof(cssTiStyle)); //Agregado en	la Version 2.0

					GetDlgItemTextA(hwndDlg,	IDC_LYFONT,	 cssLyFont,	sizeof(cssLyFont));	//Agregado en la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_LYSIZE,	 cssLySize,	sizeof(cssLySize));	//Agregado en la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_LYCOLOR, cssLyColor, sizeof(cssLyColor)); //Agregado en	la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_LYSTYLE, cssLyStyle, sizeof(cssLyStyle)); //Agregado en	la Version 2.0

					GetDlgItemTextA(hwndDlg,	IDC_LIFONT,	 cssLiFont,	sizeof(cssLiFont));	//Agregado en la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_LISIZE,	 cssLiSize,	sizeof(cssLiSize));	//Agregado en la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_LICOLOR, cssLiColor, sizeof(cssLiColor)); //Agregado en	la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_LISTYLE, cssLiStyle, sizeof(cssLiStyle)); //Agregado en	la Version 2.0

					GetDlgItemTextA(hwndDlg,	IDC_BGCOLOR, cssBackground,	sizeof(cssBackground));	//Agregado en la Version 2.0
					GetDlgItemTextA(hwndDlg,	IDC_SCCOLOR, cssScroll,	sizeof(cssScroll));	//Agregado en la Version 2.0

					GetDlgItemTextA(hwndDlg,	IDC_EDIT21, gPort,	sizeof(gPort));	//Agregado en la Version 2.6

					if(IsDlgButtonChecked(hwndDlg, IDC_CHECK2) == BST_CHECKED) strcpy(CacheActive,"Yes");
					else strcpy(CacheActive, "No");

					if(IsDlgButtonChecked(hwndDlg, IDC_CHECK21) == BST_CHECKED) strcpy(ServerActive,"Yes");
					else strcpy(ServerActive, "No");

					if(IsDlgButtonChecked(hwndDlg, IDC_CHECK3) == BST_CHECKED) {
						if(*EnablePlugin!='Y' && *EnablePlugin!='y') EnableBestLyrics();
						strcpy(EnablePlugin, "Yes");
					}
					else strcpy(EnablePlugin, "No");

					if(ServerChanged == TRUE) 
						MessageBox(hwndDlg, _T("Changes to the server will not take effect until you restart Winamp."), _T("BestLyrics Warning!"), MB_ICONWARNING);

					Cache.WriteCSS();
					FillLang(hwndDlg);
					FillScripts(hwndDlg);
					*oldLang='\0';
					Traduce(hwndDlg, (uMsg==IDOK)?FALSE:TRUE);
					if(CompareString(LOCALE_USER_DEFAULT,
									NORM_IGNORECASE | NORM_IGNOREKANATYPE | NORM_IGNOREWIDTH,
									CacheDirA, -1,
									CacheDirB, -1) != CSTR_EQUAL) {
						Cache.create(CacheDir);
						Cache.muestra(MSG_WELCOME);
					}

					if(LOWORD(wParam)==IDAPPLY)	{
						if(CompareString(LOCALE_USER_DEFAULT,
										NORM_IGNORECASE | NORM_IGNOREKANATYPE | NORM_IGNOREWIDTH,
										CacheDirA, -1,
										CacheDirB, -1) != CSTR_EQUAL) SendMessage(hwndDlg, WM_REINITDIALOG, 0, 0);
						quiet = FALSE;
						return FALSE;
					}

				case IDCANCEL:
					if(LOWORD(wParam) == IDCANCEL) {
						if( IsWindowEnabled(GetDlgItem(hwndDlg, IDC_BUTTON_LAN3)) ) {
							int ret = MessageBox(hwndDlg, _T("You have modified or created a language!\nAre you sure you want to continue and lose the changes?"), _T("BestLyrics Warning"), MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON1);
							if(ret==IDNO) return FALSE;
						}

						lstrcpy(((gLang==gLangA)?gLangB:gLangA), lLang);
						WaitForSingleObject(TranslateMutex, INFINITE);
						gLang = ((gLang==gLangA)?gLangB:gLangA);
						ReleaseMutex(TranslateMutex);
					}
					while(langIndex != -1) {
						LPSTR data = (LPSTR)SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_GETITEMDATA, 0, 0);
						if((int)data != CB_ERR) {
							delete []data;
							SendDlgItemMessage(hwndDlg, IDC_COMBO_LAN2, CB_DELETESTRING, 0, 0);
						} else langIndex=-1;
					}

					Traduce(hwndDlg, FALSE);
					EndDialog(hwndDlg,0);
					quiet = FALSE;
					return FALSE;
			}
	}
	return FALSE;
}

// This function gets the file version info structure
int GetFileVersion(LPTSTR filename)
{
	DWORD dwHandle;
	DWORD cchver = GetFileVersionInfoSize(filename, &dwHandle);
	if (cchver == 0) return 0;
	LPSTR pver = new CHAR[cchver];
	BOOL bret = GetFileVersionInfo(filename, dwHandle, cchver, pver);
	if (!bret) return 0;
	UINT uLen;
	LPVOID pbuf;

	bret = VerQueryValue(pver, _T("\\StringFileInfo\\000004b0\\InternalName"), &pbuf, &uLen);
	if(bret) TszAppName = _tcsdup_new((LPTSTR)pbuf);
	bret = VerQueryValue(pver, _T("\\StringFileInfo\\000004b0\\ProductVersion"), &pbuf, &uLen);
	if(bret) TszVersion = _tcsdup_new((LPTSTR)pbuf);
	bret = VerQueryValue(pver, _T("\\StringFileInfo\\000004b0\\FileVersion"), &pbuf, &uLen);
	if(bret) TszBuild = _tcsdup_new((LPTSTR)pbuf);
	bret = VerQueryValue(pver, _T("\\StringFileInfo\\000004b0\\CompanyName"), &pbuf, &uLen);
	if(bret) TszCompany = _tcsdup_new((LPTSTR)pbuf);

	szAppName = tsTtoUTF8(TszAppName);
	szCompany = tsTtoUTF8(TszCompany);
	szVersion = tsTtoUTF8(TszVersion);
	szBuild = tsTtoUTF8(TszBuild);

	AszAppName = tsTtoANSI(TszAppName);
	AszCompany = tsTtoANSI(TszCompany);
	AszVersion = tsTtoANSI(TszVersion);
	AszBuild = tsTtoANSI(TszBuild);

	szAppCaption = new TCHAR[lstrlen(TszAppName) + lstrlen(TszVersion) + lstrlen((LPTSTR)TszCompany) + 7];
	wsprintf(szAppCaption, _T("%s v%s by %s"), TszAppName, TszVersion, TszCompany);

	delete[] pver;
	return 1;
}
int CALLBACK EnumOldIndex(LPCTSTR lpFile, LPARAM lParam)
{
	TCHAR Idx;
	UpdateDB *UDB = (UpdateDB *)lParam;
	LPTSTR aux = _tcschr((LPTSTR)lpFile, _T('\0'));
	aux = CharSub((LPTSTR)lpFile, aux, 5);
	Idx = *aux;

	LPSTR file;
	LPTSTR newfilename = NULL;
	TCHAR filename[_MAX_PATH];
	ARCHIVO arch = FileOpen(lpFile, _T("r"));
	if(arch == ARCHIVO_INVALIDO) return 1;

	char *linea;
	char buffer[1024];
	while(true) {
		if(gSongID == 0) {
			FileClose(arch);
			return 0;
		}
		if(!(linea = fgets(buffer, 1024, arch))) break;
		if(*trim(buffer)) {
			file = strchr(buffer, ',');
			if(file) {
				*file++='\0';
				file = trim(file);
				LPSTR buff = urldecode(trim(buffer));
				LPTSTR tbuff = ANSItoT(buff);
				delete []buff;

				CSong s(tbuff, 0, nothing);
				if(s.FillData()) {
					if(!Cache.LocalSearch(&s, &newfilename)) {
						if(UDB->first) {
							UDB->first = false;
							int ret = MessageBox(plugin.hwndParent, _T("BestLyrics has found an old lyrics database!\nDo you want to update BestLyrics' new database with your old lyrics?\n(This may take a few minutes)"), _T("BestLyrics"), MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON1);
							if(ret==IDNO) {
								UDB->update = false;
								delete []newfilename;
								FileClose(arch);
								return 0;
							}
							Updating = true;
							UDB->action = UDB->head;
							Cache.Update(0, 0, 0, UDB);
							UDB->action = UDB->body;
						}
						wsprintf(filename, _T("%s%c\\%s"), UDB->CacheDir, Idx, ANSItoT(file));
						UDB->files += Cache.Update(&s, filename, newfilename, UDB);
						UDB->totfiles++;
					}
					delete []newfilename;
					newfilename = NULL;
				}
			}
		}
	}
	FileClose(arch);
	return 1;
}
DWORD WINAPI Update( LPVOID lpParameter )
{
	TCHAR lCacheDir[_MAX_PATH];
	LPTSTR tini_file = GetWithPath(_T("Plugins\\gen_bestlyrics.ini"));
	GetPrivateProfileString(_T("BestLyrics"), _T("cacheDir"), _T(""), lCacheDir, sizeof(lCacheDir), tini_file);
	if(lCacheDir) {
		UpdateDB UDB;
		UDB.CacheDir = lCacheDir;
		UDB.first=true;
		UDB.update=true;
		UDB.files=0;
		UDB.totfiles=0;
		LPTSTR allIndex = new TCHAR[lstrlen(lCacheDir) + 20];
		wsprintf(allIndex, _T("%sIndex-?.txt"), (LPTSTR)lCacheDir);
		ForEachFile(allIndex, EnumOldIndex, (LPARAM)&UDB, 0);
		if(UDB.update == true && UDB.totfiles) {
			UDB.action = UDB.foot;
			Cache.Update(0, 0, 0, &UDB);
		}
		strcpy(Updated, "Yes");
		delete []allIndex;
	}
	delete []tini_file;
	Updating = false;
	return 0;
}
void DisableBestLyrics()
{
	if(lpWndProcOld) {
		SetWindowLong(plugin.hwndParent,GWL_WNDPROC,(LONG)lpWndProcOld);
		lpWndProcOld = NULL;
	}
	if(lpWndProcOldPE) {
		HWND hwnd_winamppe = FindWindow(_T("Winamp PE"), NULL);
		SetWindowLong(hwnd_winamppe, GWL_WNDPROC, (LONG)lpWndProcOldPE);
		lpWndProcOldPE = NULL;
	}
	if(lpWndProcOldEQ) {
		HWND hwnd_winampeq = FindWindow(_T("Winamp EQ"), NULL);
		SetWindowLong(hwnd_winampeq, GWL_WNDPROC, (LONG)lpWndProcOldEQ);
		lpWndProcOldEQ = NULL;
	}
	if(lpWndProcOldMB) {
		// In Winamp 5.x is now called "Winamp Gen":
		HWND hwnd_winampmb = FindWindow(_T("Winamp Gen"), NULL);
		if(hwnd_winampmb == NULL) hwnd_winampmb = FindWindow(_T("Winamp MB"), NULL);
		SetWindowLong(hwnd_winampmb, GWL_WNDPROC, (LONG)WndProcMB);
		lpWndProcOldMB = NULL;
	}
}
void EnableBestLyrics()
{
	static BOOL first = TRUE;

	// Hook the messages:
	if(lpWndProcOld == NULL) {
		lpWndProcOld = (LPVOID)GetWindowLong(plugin.hwndParent, GWL_WNDPROC);
		SetWindowLong(plugin.hwndParent,GWL_WNDPROC,(LONG)WndProc);
	}
	if(lpWndProcOldPE == NULL) {
		HWND hwnd_winamppe = FindWindow(_T("Winamp PE"), NULL);
		lpWndProcOldPE = (LPVOID)GetWindowLong(hwnd_winamppe, GWL_WNDPROC);	
		SetWindowLong(hwnd_winamppe, GWL_WNDPROC, (LONG)WndProcPE);
	}
	if(lpWndProcOldEQ == NULL) {
		HWND hwnd_winampeq = FindWindow(_T("Winamp EQ"), NULL);
		lpWndProcOldEQ = (LPVOID)GetWindowLong(hwnd_winampeq, GWL_WNDPROC);	
		SetWindowLong(hwnd_winampeq, GWL_WNDPROC, (LONG)WndProcEQ);
	}
	if(lpWndProcOldMB == NULL) {
		// In Winamp 5.x is now called "Winamp Gen":
		HWND hwnd_winampmb = FindWindow(_T("Winamp Gen"), NULL);
		if(hwnd_winampmb == NULL) hwnd_winampmb = FindWindow(_T("Winamp MB"), NULL);
		lpWndProcOldMB = (LPVOID)GetWindowLong(hwnd_winampmb, GWL_WNDPROC);	
		SetWindowLong(hwnd_winampmb, GWL_WNDPROC, (LONG)WndProcMB);
		if(lpWndProcOldMB) {
			// Build cache and show welcome message:
			Cache.create(CacheDir);
			Cache.muestra(MSG_WELCOME);
		}
	}

	// Init the server:
	if(!first) return;
	first = FALSE;

	if(*ServerActive=='Y' || *ServerActive=='y') {
		if(!InitServer(atoi(gPort))) {
			strcpy(gSA, "false");
			MessageBox(plugin.hwndParent,_T("The server could not be started,\n\nPlease try a different port under BestLyrics' advanced configuration."), _T("BestLyrics Warning!"), MB_ICONWARNING);
			configure(1, IDC_EDIT21);
		}
	} else strcpy(gSA, "false");
}
void configure(int tab, DWORD control)
{
	gControl = control;
	gTab = tab;
	if(!gVentana) DialogBox(plugin.hDllInstance, MAKEINTRESOURCE(IDD_DIALOG1), NULL, ConfigProc);
	else BringWindowToTop(gVentana);
}

void config()
{
	configure(0,0);
}
int init()
{
	SendMessage(plugin.hwndParent, WM_USER, (LPARAM)1, IPC_MBBLOCK);

	TranslateMutex = CreateMutex( NULL, FALSE, NULL );
	XMutex = CreateMutex( NULL, FALSE, NULL );

	TCHAR filename[_MAX_PATH];
	GetModuleFileName(plugin.hDllInstance, filename, _MAX_PATH);
	GetFileVersion(filename);

	LPTSTR saux = _tcschr(filename, _T('\0'));
	while(saux != filename && *saux != _T('\\')) saux = CharPrev(filename, saux);
	if(*saux == _T('\\')) saux = CharNext(saux);

	TCHAR tDesc[_MAX_PATH];
	plugin.description = PluginDesc;
	wsprintf(tDesc, _T("%s build %s by Kronuz (%s)"), szAppName, szBuild, saux); // v2.0ß
	strcpy(PluginDesc, TtoANSI(tDesc));

	config_read();
	if(!*CacheDir) configure(0, IDC_EDIT1);

#ifdef _DEBUG
	gLexLogFile = _tfopen(GetWithPath(_T("BestLyrics\\BLLexer.log")), _T("w"));
	gParLogFile = _tfopen(GetWithPath(_T("BestLyrics\\BLParser.log")), _T("w"));
	gMsgLogFile = _tfopen(GetWithPath(_T("BestLyrics\\Messages.log")), _T("w"));

	_CrtMemCheckpoint(&s1);
#endif

	strcpy(gOP, gPort);

	if(*EnablePlugin!='Y' && *EnablePlugin!='y') return 0;

	EnableBestLyrics();
	if(*Updated=='N' || *Updated=='n')
		CreateThread(NULL, 0, Update, 0, 0, NULL);

	return 0;
}
void quit()
{
	while(true) {
		SocketEnd();
		if(WaitForMultipleObjects(MAX_THREADS, Threads, TRUE, 500) != WAIT_TIMEOUT) break;
	}
	int p=1;
	while(true) {
		WaitForSingleObject(XMutex, INFINITE);
		p = gParsing;
		ReleaseMutex(XMutex);
		if(!p) break;
		Sleep(100);
	}

	config_write();

	tstranslate(NULL,NULL,0);
	CloseHandle(TranslateMutex);
	CloseHandle(XMutex);

	delete []szAppCaption;

	delete []szAppName;
	delete []szVersion;
	delete []szBuild;
	delete []szCompany;

	delete []AszAppName;
	delete []AszVersion;
	delete []AszBuild;
	delete []AszCompany;

	delete []TszAppName;
	delete []TszVersion;
	delete []TszBuild;
	delete []TszCompany;

	SendMessage(plugin.hwndParent, WM_USER, (LPARAM)0, IPC_MBBLOCK);

#ifdef _DEBUG
	_CrtMemCheckpoint(&s2);
	if ( _CrtMemDifference( &s3, &s1, &s2 ) )
		_CrtMemDumpStatistics( &s3 );

	fclose(gLexLogFile);
	fclose(gParLogFile);
	fclose(gMsgLogFile);
#endif

}

#ifdef __cplusplus
extern "C" {
#endif
	__declspec( dllexport ) winampGeneralPurposePlugin * winampGetGeneralPurposePlugin()
	{
		return &plugin;
	}
#ifdef __cplusplus
}
#endif

