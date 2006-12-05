#pragma once
#include "bestlyrics.h"

char* get(char *url, char *agent, DWORD MyID);
char* urlencode(char *url);
char* urldecode(char *url);
int InitServer(int port);
int SocketEnd();
