#include <winsock2.h>

#include "net.h"
#include "assert.h"
#include "song.h"
#include "LyricsCache.h"

#include <wininet.h>

#define BUFFER_LENGTH		4096
#define BIG_BUFFER_LENGTH	524288
bool volatile WSA_initialized = FALSE;

// Modified the code for urlencode/urldecode in BestLyrics 2.8:
char* urlencode(char *url/*, char *skip*/)
{
	if(!url) return NULL;
	if(!*url) return NULL;
	char *tmp = new char[strlen(url)*3+1]; // Tama\~no m\'aximo posible = strlen(url)*3
	char *dest=tmp;
	char hex[4];
	while(*url) {
		if(*url=='\r') { // skip carriage returns
		} else if( isalnum(*(unsigned char*)url) || *url=='-' || *url=='_' || *url=='.' || *url=='*' || *url=='@' || *url=='#' ) {
			*dest++=*url;
		} else if(*url=='%' && isxdigit(*(unsigned char*)(url+1)) && isxdigit(*(unsigned char*)(url+2)) ) {
			*dest++=*url;
		} else {
			sprintf(hex,"%%%02X",(*url)&0xff);
			memcpy(dest,hex,3); 
			dest+=3;
		}
		url++;
	}
	*dest='\0';
	if(strlen(tmp)>0) 
	dest = strdup_new(tmp);
	else dest=0;
	delete []tmp;
	return dest;
}

char* urldecode(char *url)
{
	if(!url) return NULL;
	if(!*url) return NULL;
	char *tmp = new char[strlen(url)+1];
	char *dest=tmp;
	while(*url) {
		if(*url=='%' && isxdigit(*(unsigned char*)(url+1)) && isxdigit(*(unsigned char*)(url+2)) ) {
			*dest = (hex2bin(*(unsigned char *)(url+1))<<4) | (hex2bin(*(unsigned char *)(url+2)));
			if(*dest != '\r') *dest++; // skip carriage returns
			url+=2;
		} else if(*url=='+') {
			*dest++=' ';
		} else *dest++=*url;
		url++;
	}
	*dest='\0';
	if(strlen(tmp)>0) 
	dest=strdup_new(tmp);
	else dest=0;
	delete []tmp;
	return dest;
}
/*
None
BestLyrics/2.6
Mozilla/2.0 (compatible; MSIE 3.02; Windows 95)
Mozilla/4.0 (compatible; MSIE 4.01; Windows 98)
Mozilla/4.0 (compatible; MSIE 5.5; Windows 98)
Mozilla/4.0 (compatible; MSIE 6.0; Windows NT 5.1)
Mozilla/3.04 (Win95; I)
Mozilla/4.5 [en] (Win98; I)
User Define
*/
char* get(LPSTR utf_url, LPSTR agent, DWORD MyID)
{
    HINTERNET hInternetSession = NULL;
    HINTERNET hHTTPConnection = NULL;
	char *bigBuffer, *baux, *ret = NULL;

	if(agent) if(*agent=='\0') agent=0;
	if(!agent) agent = "BestLyrics/2.8";

	if(( hInternetSession = InternetOpenA(agent, INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0)) == NULL) {
		return NULL;
	} 

	LPTSTR url = tsUTF8toT(utf_url);
	if(( hHTTPConnection = InternetOpenUrl(hInternetSession, url, 
		NULL, 0, /*INTERNET_FLAG_TRANSFER_ASCII |*/ INTERNET_FLAG_RELOAD | INTERNET_FLAG_DONT_CACHE | 
				 INTERNET_FLAG_IGNORE_CERT_CN_INVALID | INTERNET_FLAG_IGNORE_CERT_DATE_INVALID | 
				 INTERNET_FLAG_IGNORE_REDIRECT_TO_HTTP | INTERNET_FLAG_IGNORE_REDIRECT_TO_HTTPS | 
				 INTERNET_FLAG_KEEP_CONNECTION | INTERNET_FLAG_NO_UI | INTERNET_FLAG_NO_COOKIES |
				 INTERNET_FLAG_EXISTING_CONNECT
				 , 0)) == NULL) { 
			if(hInternetSession) InternetCloseHandle(hInternetSession);
			return NULL;
	} 
	delete []url;
	// Getting the size of HTTP Files 
	unsigned long toRead=BIG_BUFFER_LENGTH, didRead, bufferStringLength=0; 

	bigBuffer = new char[BIG_BUFFER_LENGTH + 1]; 
	baux = bigBuffer;
	while(MyID == gSongID) {
		if( InternetReadFile( hHTTPConnection, baux, toRead, &didRead) == FALSE) break;
		bufferStringLength += didRead;
		if(didRead == 0) break;
		if(bufferStringLength > MAX_FILESIZE) break;
		toRead-=didRead;
		if(toRead < BIG_BUFFER_LENGTH/32) {
			toRead = BIG_BUFFER_LENGTH;
			baux = bigBuffer;
			bigBuffer = new char[bufferStringLength + BIG_BUFFER_LENGTH]; 
			memcpy(bigBuffer, baux, bufferStringLength);
			delete []baux;
		}
		baux = bigBuffer + bufferStringLength;
	}
	
	if(bufferStringLength > 0 && MyID == gSongID) {
		ret = new char[bufferStringLength + 1];
		memcpy(ret, bigBuffer, bufferStringLength);
		ret[bufferStringLength] = '\0';
	}
	delete []bigBuffer;

	if(hInternetSession) InternetCloseHandle(hInternetSession);
	if(hHTTPConnection) InternetCloseHandle(hHTTPConnection);

	return ret;
}

int SocketEnd()
{
	gSongID = 0;
	if(WSA_initialized) {
		if(WSACleanup()!=SOCKET_ERROR) {
			WSA_initialized = false;
		}
	}
	return 1;
}
int SocketInit()
{
	WORD wVersionRequested;
	WSADATA wsaData;
	int err;

	wVersionRequested = MAKEWORD( 2, 2 );

	err = WSAStartup( wVersionRequested, &wsaData );
	if ( err != 0 ) {
		/* Tell the user that we could not find a usable */
		/* WinSock DLL.                                  */
		return 0;
	}

	/* Confirm that the WinSock DLL supports 2.2.*/
	/* Note that if the DLL supports versions greater    */
	/* than 2.2 in addition to 2.2, it will still return */
	/* 2.2 in wVersion since that is the version we      */
	/* requested.                                        */

	if ( LOBYTE( wsaData.wVersion ) != 2 ||
		HIBYTE( wsaData.wVersion ) != 2 ) {
			/* Tell the user that we could not find a usable */
			/* WinSock DLL.                                  */
			WSACleanup();
			return 0; 
		}

	/* The WinSock DLL is acceptable. Proceed. */
	WSA_initialized = true;;
	return 1;
}

int Recibe(SOCKET socket, char *buff, int size)
{
	int len;
	while(gSongID != 0) {
		if((len = recv(socket, buff, size, 0)) == SOCKET_ERROR) {
			if(WSAGetLastError() != WSAEWOULDBLOCK) break;
		} else break;
		Sleep(200);
	}
	return len;
}

int Flush(SOCKET socket)
{
	char buff[BUFFER_LENGTH];
	int len = 1;
	while(len>0 && gSongID != 0) {
		if((len = recv(socket, buff, BUFFER_LENGTH, 0)) == SOCKET_ERROR) {
			if(WSAGetLastError() != WSAEWOULDBLOCK) break;
		};
	}
	return len;
}

int Envia(SOCKET socket, char *buff, int size)
{
	int len;
	while(gSongID != 0) {
		if((len = send(socket, buff, size, 0)) == SOCKET_ERROR) {
			if(WSAGetLastError() != WSAEWOULDBLOCK) break;
		} else break;
		Sleep(200);
	} 
	return len;
}

SOCKET Listen(SOCKET s)
{
	if(listen(s, 20) == SOCKET_ERROR) {
		Sleep(100);
		return SOCKET_ERROR;
	}
	return s;
}

SOCKET Accept(SOCKET s)
{
	SOCKET ns;
	sockaddr_in address;
	int addrlen = sizeof(sockaddr_in);

	while(gSongID != 0) { 
		if((ns = accept(s, (sockaddr*)&address, &addrlen)) == INVALID_SOCKET) {
			if(WSAGetLastError() != WSAEWOULDBLOCK) return INVALID_SOCKET;
		} else {
			// make the socket a nonblocking socket:
			int nonblocking = 1;
			ioctlsocket(ns, FIONBIO, (unsigned long*)&nonblocking);
			return ns;
		}
		Sleep(200);
	}
	return INVALID_SOCKET;
}

int SendFile(SOCKET s, LPCTSTR lyric, char res[8][50])
{
	int len;
	char stmp[20];
	ARCHIVO arch = FileOpen(lyric, _T("rb"));
	size_t fsz = FileGetSize(arch);
	Envia(s, res[6], strlen(res[6])); // Content-Length: 
	_itoa(fsz, stmp, 10);
	Envia(s, stmp, strlen(stmp)); // Length
	Envia(s, res[0], strlen(res[0])); // \r\n
	Envia(s, res[0], strlen(res[0])); // \r\n

	if(arch == ARCHIVO_INVALIDO) return 0;

	char *bigBuffer = new char[BIG_BUFFER_LENGTH];
	do {
		len = FileRead(bigBuffer, BIG_BUFFER_LENGTH, arch);
		Envia(s, bigBuffer, len);
	} while(len);

	FileClose(arch);
	delete []bigBuffer;
	return 0;
}

int RecibeLine(SOCKET socket, char *buff, int size) 
{
	char *stmp;
	int len, readed;
	do {
		len=0;
		stmp=buff;
		do { // Leemos del cliente (byte a byte si es necesario)
			readed = Recibe(socket, stmp, size-len-1);
			if(!readed || readed==SOCKET_ERROR)
				return 0;
			len+=readed;
			if(len>=4) if(strstr(stmp,"\r\n\r\n")) break; //es la ultima linea (\r\n\r\n)
			stmp = buff+len;
		} while(len<size-1);
		buff[len]='\0';
		stmp = buff;
		while(*stmp=='\r' || *stmp=='\n') stmp++;
	} while(*stmp=='\0');

	if(stmp>buff) memcpy(buff, stmp, size-1);
	buff[size-1]='\0'; 
	return len-(stmp-buff);
}

int RRequest(SOCKET s, char **file, char **args)
{
	char Buffer[BUFFER_LENGTH]; 

	char *POST = NULL, *GET = NULL, *CLen, *aux = NULL, *subend;
	int oiclen, iclen = 0, r;
	*file=*args=NULL;

	int len = RecibeLine(s, Buffer, BUFFER_LENGTH);
	if(len!=SOCKET_ERROR && len) {
		Buffer[len]='\0';
		GET = stristr(Buffer, "GET ");
		POST = stristr(Buffer, "POST ");
		CLen = stristr(Buffer, "Content-Length: ");
		subend = strstr(Buffer, "\r\n\r\n");
		if(!subend) return 0;
		subend+=4;
		if(CLen) {
			CLen+=16;
			aux =strchr(CLen,'\n');
			if(aux) {
				*aux='\0';
				iclen = atoi(CLen);
			} else return 0;
		}
		if(GET) aux = strstr(GET," HTTP/");
		else if(POST) aux = strstr(POST," HTTP/");
		else return 0;

		if(aux) {
			*aux='\0';
			if(GET) aux = GET+=4;
			else aux = POST+=5;
		} else return 0;

		if(POST) {
			oiclen = iclen;
			if(iclen >= BIG_BUFFER_LENGTH*2) iclen = BIG_BUFFER_LENGTH*2-1;
			if(iclen) {
				*args = new char[iclen+1];
				strncpy(*args, subend, iclen);
				(*args)[iclen] = '\0';
				len = strlen(subend);
				while(len < iclen) {
					r = Recibe(s, (*args)+len, iclen-len);
					if(r == SOCKET_ERROR) {
						delete []*args;
						*args=NULL;
						return 0;
					}
					len += r;
				}
				(*args)[iclen]='\0';
			} 
			if(oiclen >= BIG_BUFFER_LENGTH*2) Flush(s);
			*file = strdup_new(aux);
			return 1;
		} else {
			GET = aux;
			aux = strchr(GET, '?');
			if(aux) {
				*aux++='\0';
				*args = strdup_new(aux);
			}
			*file = urldecode(GET);
			return 1;
		}
	}
	return 0;
}

int Dispatch(SOCKET s)
{
	char stmp[20];
	char res[8][50] = {
		"\r\n",
		"HTTP/1.0 200 OK\r\n",
		"Content-Type: text/plain\r\n",
		"Content-Type: text/html\r\n",
		"Content-Type: text/css\r\n",
		"Content-Type: image/png\r\n",
		"Content-Length: ",
		"No match found, Sorry!"
	};
	char *file, *args;

	if(RRequest(s, &file, &args) && (*EnablePlugin=='Y' || *EnablePlugin=='y')) {
		Envia(s, res[1], strlen(res[1]));
		if(!_stricmp(file, "/style.css") || !_stricmp(file, "/mini.png")) {
			TCHAR filename[_MAX_PATH];
			LPTSTR tfile = tsANSItoT(file+1);
			wsprintf(filename, _T("%s%s"), CacheDir, tfile);
			delete []tfile;
			SendFile(s, filename, res);
		} else {
			CSong song;
			song.FillDataURL(args);
			if(!_stricmp(file, "/add")) {
				char *r = Cache.BuildAdd(&song);
				Envia(s, res[3], strlen(res[3])); // Content-Type: text/html
				Envia(s, res[6], strlen(res[6])); // Content-Length: 
				_itoa(strlen(VALUE(r)), stmp, 10);
				Envia(s, stmp, strlen(stmp)); // Length
				Envia(s, res[0], strlen(res[0])); // \r\n
				Envia(s, res[0], strlen(res[0])); // \r\n
				Envia(s, VALUE(r), strlen(VALUE(r)));
				delete []r;
			} else if(!_stricmp(file, "/search")) {
				LPTSTR lyrics = NULL;
				Envia(s, res[2], strlen(res[2])); // Content-Type: text/plain
				if(Cache.LocalSearch(&song, &lyrics)) {
					SendFile(s, lyrics, res);
				} else {
					Envia(s, res[6], strlen(res[6])); // Content-Length: 
					_itoa(strlen(res[7]), stmp, 10);
					Envia(s, stmp, strlen(stmp)); // Length
					Envia(s, res[0], strlen(res[0])); // \r\n
					Envia(s, res[0], strlen(res[0])); // \r\n
					Envia(s, res[7], strlen(res[7]));
				}
				delete []lyrics;
			} else if(!_stricmp(file, "/apply")) {
				char *r = Cache.ApplyAdd(&song);
				Envia(s, res[3], strlen(res[3])); // Content-Type: text/html
				Envia(s, res[6], strlen(res[6])); // Content-Length: 
				_itoa(strlen(VALUE(r)), stmp, 10);
				Envia(s, stmp, strlen(stmp)); // Length
				Envia(s, res[0], strlen(res[0])); // \r\n
				Envia(s, res[0], strlen(res[0])); // \r\n
				Envia(s, VALUE(r), strlen(VALUE(r)));
				delete []r;
			}
		}
	}
	delete []file;
	delete []args;

	shutdown(s, SD_BOTH);
	closesocket(s);

	return 0;
}

DWORD WINAPI ThreadServ( LPVOID lpParameter )
{
	thread_context *tc = (thread_context *)lpParameter;
	SOCKET s = (SOCKET)tc->value;
	SOCKET ns;

	while(gSongID != 0)
		if(Listen(s) != SOCKET_ERROR)
			if((ns = Accept(s)) != INVALID_SOCKET)
				Dispatch(ns);

	shutdown(s, SD_BOTH);
	closesocket(s);
	Threads[tc->thread_num] = NULL;
	return 0;
}

int InitServer(int port)
{
	if(port==0) return 0;
	SOCKET s;
	sockaddr_in address;

	address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons((short)port);

	if(!SocketInit()) return 0;
	
	if((s = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) return 0;

	int bflag = 1;
	int nonblocking = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (LPCSTR)&bflag, sizeof(bflag));
	ioctlsocket(s, FIONBIO, (unsigned long*)&nonblocking);

	if(bind(s,(struct sockaddr *)&address, sizeof(sockaddr_in)) == SOCKET_ERROR) {
		shutdown(s, SD_BOTH);
		closesocket(s);
		return 0;
	}

	DWORD dwThreadID = 0;
	HANDLE hThread = NULL;
	thread_context *tc = NULL;

	int TPos = ThreadPos(Threads, MAX_THREADS);
	if(TPos!=-1) {
		tc = new thread_context(TPos, (void*)s);
		hThread = CreateThread(NULL, 0, ThreadServ, (void*)tc, 0, &dwThreadID);
	}
	if(hThread == NULL) {
		shutdown(s, SD_BOTH);
		closesocket(s);
		delete tc;
		return 0;
	} else {
		Threads[TPos] = hThread;
		SetThreadPriority(hThread, THREAD_PRIORITY_LOWEST);
	}

	return 1;
}


