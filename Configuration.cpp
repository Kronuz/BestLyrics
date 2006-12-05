#include "configuration.h"

// Configuracion:
char Updated[20]="No";
char CacheActive[20]="Yes";
char ServerActive[20]="Yes";
char EnablePlugin[20]="Yes";

LPSTR AszAppName = NULL;
LPSTR AszVersion = NULL;
LPSTR AszBuild = NULL;
LPSTR AszCompany = NULL;

LPTSTR TszAppName = NULL;
LPTSTR TszVersion = NULL;
LPTSTR TszBuild = NULL;
LPTSTR TszCompany = NULL;

LPSTR szAppName = NULL;
LPSTR szVersion = NULL;
LPSTR szBuild = NULL;
LPSTR szCompany = NULL;

LPTSTR szAppCaption = NULL;
TCHAR szAppURL[] = _T("http://bestlyrics.sf.net/");

TCHAR CacheDirA[_MAX_PATH] = _T("");
TCHAR CacheDirB[_MAX_PATH] = _T("");
TCHAR *CacheDir = CacheDirA;
int CacheDirLen;

// Agregado en la Version 2.0:
char cssAlFont[80];
char cssAlSize[10];
char cssAlColor[8];
char cssAlStyle[30];

char cssArFont[80];
char cssArSize[10];
char cssArColor[8];
char cssArStyle[30];

char cssTiFont[80];
char cssTiSize[10];
char cssTiColor[8];
char cssTiStyle[30];

char cssLyFont[80];
char cssLySize[10];
char cssLyColor[8];
char cssLyStyle[30];

char cssLiFont[80];
char cssLiSize[10];
char cssLiColor[8];
char cssLiStyle[30];

char cssBackground[8];
char cssColor[8];
char cssScroll[8];

char cssScroll8[8];
char cssScroll2[8];
char cssTAColor[8];
char cssINColor[8];
char cssCoColor[8];
char cssCoBackground[8];

TCHAR gPLFormat[80];
char gPort[10];
char gOP[10];
char gSA[10] = "true";

TCHAR gScriptA[_MAX_PATH] = _T("");
TCHAR gScriptB[_MAX_PATH] = _T("");
TCHAR *gScript = gScriptA;

TCHAR gLangA[_MAX_PATH] = _T("");
TCHAR gLangB[_MAX_PATH] = _T("");
TCHAR *gLang = gLangA;
char *tLang = NULL;

bool lang_cert;
bool script_cert;

char gAgents[6][100] = {
"Mozilla/2.0 (compatible; MSIE 3.02; Windows 95)", 
"Mozilla/4.0 (compatible; MSIE 4.01; Windows 98)", 
"Mozilla/4.0 (compatible; MSIE 5.5; Windows 98)", 
"Mozilla/4.0 (compatible; MSIE 6.0; Windows NT 5.1)", 
"Mozilla/3.04 (Win95; I)", 
"Mozilla/4.5 [en] (Win98; I)"
};
char *gAgent = gAgents[2];

TCHAR oldLang[_MAX_PATH];

void neg(char *cold, char *cols)
{
	char *aux=cold;
	int num;
	strcpy(cold,cols);
	while(*aux) {
		*aux=toupper(*aux);
		aux++;
	}
	aux=cold;
	while(*aux) {
		if(*aux != '#') {
				 if(*aux>='0' && *aux<='9') num=(*aux)-'0';
			else if(*aux>='A' && *aux<='F') num=(*aux)-'A'+10;
			num=15-num;
			if(num<10) *aux=num+'0';
			else *aux=num+'A'-10;
		}
		aux++;
	}
	//MessageBox(NULL,cold,cols,MB_OK);
}

#define HLSMAX 240
#define RGBMAX 255
char lum(char *a)
{
	if(*a == '#') a++;

	int BAR = hex2bin(*a); BAR <<= 4; a++; BAR += hex2bin(*a); a++;
	int BAG = hex2bin(*a); BAG <<= 4; a++; BAG += hex2bin(*a); a++;
	int BAB = hex2bin(*a); BAB <<= 4; a++; BAB += hex2bin(*a); a++;

	int cMax = max(max(BAR,BAG),BAB);
	int cMin = min(min(BAR,BAG),BAB);

	int L = (((cMax+cMin)*HLSMAX) + RGBMAX )/(2*RGBMAX);      

	return (char)(L&0xFF);
}
char* addrgb(char *a, char *b)
{
	if(*a == '#') a++;
	if(*b == '#') b++;

	int BAR = hex2bin(*a); BAR <<= 4; a++; BAR += hex2bin(*a); a++;
	int BAG = hex2bin(*a); BAG <<= 4; a++; BAG += hex2bin(*a); a++;
	int BAB = hex2bin(*a); BAB <<= 4; a++; BAB += hex2bin(*a); a++;

	int BBR = hex2bin(*b); BBR <<= 4; b++; BBR += hex2bin(*b); b++;
	int BBG = hex2bin(*b); BBG <<= 4; b++; BBG += hex2bin(*b); b++;
	int BBB = hex2bin(*b); BBB <<= 4; b++; BBB += hex2bin(*b); b++;

	int R = (BAR+BBR); R = (R>0xFF)?0xFF:R;
	int G = (BAG+BBG); G = (G>0xFF)?0xFF:G;
	int B = (BAB+BBB); B = (B>0xFF)?0xFF:B;

	char *d = new char[8];
	sprintf(d, "#%02X%02X%02X", R&0xff, G&0xff, B&0xff);

	return d;
}
char* subrgb(char *a, char *b)
{
	if(*a == '#') a++;
	if(*b == '#') b++;

	int BAR = hex2bin(*a); BAR <<= 4; a++; BAR += hex2bin(*a); a++;
	int BAG = hex2bin(*a); BAG <<= 4; a++; BAG += hex2bin(*a); a++;
	int BAB = hex2bin(*a); BAB <<= 4; a++; BAB += hex2bin(*a); a++;

	int BBR = hex2bin(*b); BBR <<= 4; b++; BBR += hex2bin(*b); b++;
	int BBG = hex2bin(*b); BBG <<= 4; b++; BBG += hex2bin(*b); b++;
	int BBB = hex2bin(*b); BBB <<= 4; b++; BBB += hex2bin(*b); b++;

	int R = (BAR-BBR); R = (R<0)?0:R;
	int G = (BAG-BBG); G = (G<0)?0:G;
	int B = (BAB-BBB); B = (B<0)?0:B;

	char *d = new char[8];
	sprintf(d, "#%02X%02X%02X", R&0xff, G&0xff, B&0xff);

	return d;
}

char* avrgrgb(char *a, char *b, int mul)
{
	if(*a == '#') a++;
	if(*b == '#') b++;

	int BAR = hex2bin(*a); BAR <<= 4; a++; BAR += hex2bin(*a); a++;
	int BAG = hex2bin(*a); BAG <<= 4; a++; BAG += hex2bin(*a); a++;
	int BAB = hex2bin(*a); BAB <<= 4; a++; BAB += hex2bin(*a); a++;

	int BBR = hex2bin(*b); BBR <<= 4; b++; BBR += hex2bin(*b); b++;
	int BBG = hex2bin(*b); BBG <<= 4; b++; BBG += hex2bin(*b); b++;
	int BBB = hex2bin(*b); BBB <<= 4; b++; BBB += hex2bin(*b); b++;

	int R = (BAR+BBR*mul)/(mul+1);
	int G = (BAG+BBG*mul)/(mul+1);
	int B = (BAB+BBB*mul)/(mul+1);

	char *d = new char[8];
	sprintf(d, "#%02X%02X%02X", R&0xff, G&0xff, B&0xff);

	return d;
}

void plus(char *cold, char *cols, int p)
{
	char *aux=cold;
	strcpy(cold,cols);
	while(*aux) {
		*aux=toupper(*aux);
		aux++;
	}
	for(int i=0;i<p;i++) {
		aux=cold;
		while(*aux) {
			if(*aux != '#' /*&& *aux!='F' && *aux!='0'*/) {
					if(*aux<'9') *aux=(*aux)+1;
				else if(*aux<'A') *aux='A';
				else if(*aux<'F') *aux=(*aux)+1;
				else *aux='F';
			}
			aux++;
		}
	}
}

void Atributes()
{
	plus(cssScroll8,cssScroll,8);
	plus(cssScroll2,cssScroll,2);

	char *inBack=NULL, *borderColor=NULL;
	char *inputColor=NULL;
	char *textColor=NULL;
	char *tmp=NULL;

	if(lum(cssBackground) > HLSMAX/2) {
		tmp = subrgb(cssBackground, "1E201E");
		borderColor = addrgb(cssBackground, "4E504E");
	} else {
		tmp = addrgb(cssBackground, "1E201E");
		borderColor = subrgb(cssBackground, "4E504E");
	}

	inBack = avrgrgb(cssLyColor, tmp, 4);
	delete []tmp;

	if(lum(inBack)>HLSMAX/2) {
		if(lum(cssLyColor)>HLSMAX/2) tmp = subrgb(cssLyColor, "6E706E");
		else  tmp = subrgb(cssLyColor, "2E302E");
	} else {
		if(lum(cssLyColor)>HLSMAX/2) tmp = addrgb(cssLyColor, "2E302E");
		else  tmp = addrgb(cssLyColor, "6E706E");
	}
	inputColor = avrgrgb(inBack, tmp, 3);
	textColor = avrgrgb(inBack, tmp, 2);

	neg(cssColor, cssBackground);

	strcpy(cssTAColor, textColor);
	strcpy(cssINColor, inputColor);
	strcpy(cssCoColor, borderColor);
	strcpy(cssCoBackground, inBack);

	delete []tmp;
	delete []inputColor;
	delete []textColor;
	delete []inBack;
	delete []borderColor;
}

void config_read()
{
	LPTSTR tini_file = GetWithPath(_T("Winamp.ini"));
	LPSTR ini_file = tsTtoUTF8(tini_file);

	GetPrivateProfileString(_T("Nullsoft MPEG Decoder"), _T("id3_format_string"), _T(""), gPLFormat, sizeof(gPLFormat), tini_file);
	if(!*gPLFormat) lstrcpy(gPLFormat, _T("%1 - %2"));
	delete []ini_file;
	delete []tini_file;

	tini_file = GetWithPath(_T("Plugins\\gen_bestlyrics.ini"));
	ini_file = tsTtoUTF8(tini_file);

	GetPrivateProfileStringA(AszAppName, "Updated", "", Updated, sizeof(Updated), ini_file);

	GetPrivateProfileStringA(AszAppName, "enablePlugin", "", EnablePlugin, sizeof(EnablePlugin), ini_file);
	GetPrivateProfileStringA(AszAppName, "cacheActive", "", CacheActive, sizeof(CacheActive), ini_file);
	GetPrivateProfileString(TszAppName, _T("cacheDir"), _T(""), CacheDir, sizeof(CacheDirA), tini_file);
	GetPrivateProfileString(TszAppName, _T("pluginLanguage"), _T(""), gLang, sizeof(gLangA), tini_file);
	GetPrivateProfileString(TszAppName, _T("pluginScript"), _T(""), gScript, sizeof(gScriptA), tini_file);

	GetPrivateProfileStringA(AszAppName, "serverPort",	"",gPort, sizeof(gPort), ini_file); // Agregado en Version 2.6
	GetPrivateProfileStringA(AszAppName, "serverActive",	"",ServerActive, sizeof(ServerActive), ini_file); // Agregado en Version 2.6

	GetPrivateProfileStringA(AszAppName, "cssAlFont",	"",cssAlFont, sizeof(cssAlFont), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssAlSize",  "",cssAlSize, sizeof(cssAlSize), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssAlColor", "",cssAlColor, sizeof(cssAlColor), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssAlStyle", "",cssAlStyle, sizeof(cssAlStyle), ini_file); // Agregado en Version 2.0

	GetPrivateProfileStringA(AszAppName, "cssArFont",  "",cssArFont, sizeof(cssArFont), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssArSize",  "",cssArSize, sizeof(cssArSize), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssArColor", "",cssArColor, sizeof(cssArColor), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssArStyle", "",cssArStyle, sizeof(cssArStyle), ini_file); // Agregado en Version 2.0

	GetPrivateProfileStringA(AszAppName, "cssTiFont",  "",cssTiFont, sizeof(cssTiFont), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssTiSize",  "",cssTiSize, sizeof(cssTiSize), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssTiColor", "",cssTiColor, sizeof(cssTiColor), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssTiStyle", "",cssTiStyle, sizeof(cssTiStyle), ini_file); // Agregado en Version 2.0

	GetPrivateProfileStringA(AszAppName, "cssLyFont",  "",cssLyFont, sizeof(cssLyFont), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssLySize",  "",cssLySize, sizeof(cssLySize), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssLyColor", "",cssLyColor, sizeof(cssLyColor), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssLyStyle", "",cssLyStyle, sizeof(cssLyStyle), ini_file); // Agregado en Version 2.0

	GetPrivateProfileStringA(AszAppName, "cssLiFont",  "",cssLiFont, sizeof(cssLiFont), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssLiSize",  "",cssLiSize, sizeof(cssLiSize), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssLiColor", "",cssLiColor, sizeof(cssLiColor), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssLiStyle", "",cssLiStyle, sizeof(cssLiStyle), ini_file); // Agregado en Version 2.0

	GetPrivateProfileStringA(AszAppName, "cssBackground", "",cssBackground, sizeof(cssBackground), ini_file); // Agregado en Version 2.0
	GetPrivateProfileStringA(AszAppName, "cssScroll", "",cssScroll, sizeof(cssScroll), ini_file); // Agregado en Version 2.0

	if(*CacheDir) {
		if(!_tcsends(CacheDir, _T("\\"))) lstrcat(CacheDir, _T("\\"));
	} else {
		CacheDir = GetWithPath(_T("BestLyrics\\"));
	}
	CacheDirLen = lstrlen(CacheDir);

	if(!*gLang) lstrcpy(gLang, _T("English"));
	if(!*gScript) lstrcpy(gScript, _T("none, select one"));

	if(!*gPort) strcpy(gPort, "8000");
	if(!*Updated) strcpy(Updated, "No");
	if(!*ServerActive) strcpy(ServerActive, "Yes");
	if(!*CacheActive) strcpy(CacheActive, "Yes");
	if(!*EnablePlugin) strcpy(EnablePlugin, "Yes");

	if(!*cssAlFont) strcpy(cssAlFont,"Verdana");
	if(!*cssAlSize) strcpy(cssAlSize,"14px");
	if(!*cssAlColor) strcpy(cssAlColor,"#FF0000");
	if(!*cssAlStyle) strcpy(cssAlStyle,"Capitalize");

	if(!*cssArFont) strcpy(cssArFont,"Verdana");
	if(!*cssArSize) strcpy(cssArSize,"14px");
	if(!*cssArColor) strcpy(cssArColor,"#00FF00");
	if(!*cssArStyle) strcpy(cssArStyle,"Capitalize");

	if(!*cssTiFont) strcpy(cssTiFont,"Verdana");
	if(!*cssTiSize) strcpy(cssTiSize,"15px");
	if(!*cssTiColor) strcpy(cssTiColor,"#FFFFFF");
	if(!*cssTiStyle) strcpy(cssTiStyle,"Capitalize");

	if(!*cssLyFont) strcpy(cssLyFont,"Verdana");
	if(!*cssLySize) strcpy(cssLySize,"13px");
	if(!*cssLyColor) strcpy(cssLyColor,"#FFFFFF");
	if(!*cssLyStyle) strcpy(cssLyStyle,"none");

	if(!*cssLiFont) strcpy(cssLiFont,"Verdana");
	if(!*cssLiSize) strcpy(cssLiSize,"15px");
	if(!*cssLiColor) strcpy(cssLiColor,"#FF9900");
	if(!*cssLiStyle) strcpy(cssLiStyle,"none");

	if(!*cssBackground)  strcpy(cssBackground,"#000000");
	if(!*cssScroll)  strcpy(cssScroll,"#000000");

	delete []ini_file;
	delete []tini_file;
}

void config_write()
{
	LPTSTR tini_file = GetWithPath(_T("Plugins\\gen_bestlyrics.ini"));

	LPSTR ini_file = tsTtoUTF8(tini_file);

	WritePrivateProfileStringA(AszAppName, "Updated", Updated, ini_file);

	WritePrivateProfileStringA(AszAppName, "enablePlugin", EnablePlugin, ini_file);
	WritePrivateProfileStringA(AszAppName, "cacheActive", CacheActive, ini_file);
	WritePrivateProfileString(TszAppName, _T("cacheDir"), CacheDir, tini_file);
	WritePrivateProfileString(TszAppName, _T("pluginLanguage"), gLang, tini_file);
	WritePrivateProfileString(TszAppName, _T("pluginScript"), gScript, tini_file);

	WritePrivateProfileStringA(AszAppName, "serverPort",	gPort, ini_file);
	WritePrivateProfileStringA(AszAppName, "serverActive", ServerActive, ini_file);

	WritePrivateProfileStringA(AszAppName, "cssAlFont",  cssAlFont, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssAlSize",  cssAlSize, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssAlColor", cssAlColor, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssAlStyle", cssAlStyle, ini_file);

	WritePrivateProfileStringA(AszAppName, "cssArFont",  cssArFont, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssArSize",  cssArSize, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssArColor", cssArColor, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssArStyle", cssArStyle, ini_file);

	WritePrivateProfileStringA(AszAppName, "cssTiFont",  cssTiFont, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssTiSize",  cssTiSize, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssTiColor", cssTiColor, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssTiStyle", cssTiStyle, ini_file);

	WritePrivateProfileStringA(AszAppName, "cssLyFont",  cssLyFont, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssLySize",  cssLySize, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssLyColor", cssLyColor, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssLyStyle", cssLyStyle, ini_file);

	WritePrivateProfileStringA(AszAppName, "cssLiFont",  cssLiFont, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssLiSize",  cssLiSize, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssLiColor", cssLiColor, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssLiStyle", cssLiStyle, ini_file);

	WritePrivateProfileStringA(AszAppName, "cssBackground", cssBackground, ini_file);
	WritePrivateProfileStringA(AszAppName, "cssScroll", cssScroll, ini_file);

	delete []ini_file;
	delete []tini_file;
}
