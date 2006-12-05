; waplugin.nsi
;
; This script will generate an installer that installs a Winamp plug-in.
; It also puts a license page on, for shits and giggles.
;
; This installer will automatically alert the user that installation was
; successful, and ask them whether or not they would like to make the 
; plug-in the default and run Winamp.
;

; The name of the installer
Name "BestLyrics v2.8 Plug-in for Winamp"

; The file to write
OutFile "BestLyrics_plugin_v28.exe"

; License page
LicenseText "This installer will install BestLyrics v2.8 Plug-in for Winamp. Please read the license below."
;use the default makensis license :)
LicenseData license.txt

; The default installation directory
InstallDir $PROGRAMFILES\Winamp
; detect winamp path from uninstall string if available
InstallDirRegKey HKLM \
                 "Software\Microsoft\Windows\CurrentVersion\Uninstall\Winamp" \
                 "UninstallString"


; The text to prompt the user to enter a directory
DirText "Please select your Winamp path below (you will be able to proceed when Winamp is detected):"
;DirShow hide

; automatically close the installer when done.
AutoCloseWindow true
; hide the "show details" box
ShowInstDetails nevershow

Function .onVerifyInstDir
  IfFileExists $INSTDIR\Winamp.exe Good
    Abort
  Good:
FunctionEnd

Function QueryWinampVisPath ; sets $1 with vis path
  StrCpy $1 $INSTDIR\Plugins
  ; use DSPDir instead of VISDir to get DSP plugins directory
  ReadINIStr $9 $INSTDIR\winamp.ini Winamp VisDir 
  StrCmp $9 "" End
  IfFileExists $9 0 End
    StrCpy $1 $9 ; update dir
  End: 
FunctionEnd


; CloseWinamp: this will in a loop send the Winamp window the WM_CLOSE
; message until it does not find a valid Winamp window
; (should really protect against Winamp failing to exit!)
;
Function CloseWinamp
  Push $5
  loop:
    FindWindow $5 "Winamp v1.x"
    IntCmp $5 0 done
    SendMessage $5 16 0 0
    Sleep 100
    Goto loop
  done:
  Pop $5
FunctionEnd

; The stuff to install
Section "ThisNameIsIgnoredSoWhyBother?"
  ; attempt to close winamp if it's running
  Call CloseWinamp
  ; add a small delay to allow any file operations to happen once Winamp
  ; is closed
  Sleep 100

  Call QueryWinampVisPath
  SetOverwrite on
  
  ; File to extract
;*******************************************************************************************
  SetOutPath "$INSTDIR\BestLyrics\"
  File "..\Files\BestLyrics.txt"
  File "..\Files\English.txt"

  File "..\Files\Deutsch.mod"
  File "..\Files\Dutch.mod"
  File "..\Files\English.mod"
  File "..\Files\Español.mod"
  File "..\Files\Euskara.mod"
  File "..\Files\Français.mod"
  File "..\Files\Hebrew.mod"
  File "..\Files\Icelandic.mod"
  File "..\Files\Italian.mod"
  File "..\Files\Polski.mod"
  File "..\Files\Português.mod"
  File "..\Files\Russian.mod"
  File "..\Files\Swedish.mod"

  File "..\Files\logo.png"
  File "..\Files\mini.png"
  File "..\Files\update.gif"

  File "..\Files\css.sinc"
;  File "..\Files\LocalNet.sinc"
  File "..\Files\LocalNet.site"
  File "..\Files\BestLyrics.prg"
  File "..\Files\Lyrics-World.de.site"
  File "..\Files\www.PureLYRICS.com.site"
  File "..\Files\gen_mbapi_readme.txt"
  
;*******************************************************************************************

  SetOutPath $1
  File "Release\gen_bestlyrics.dll"
  File "..\Files\gen_mbapi.dll"

  WriteINIStr "$1\gen_bestlyrics.ini" "BestLyrics" "enablePlugin" "Yes"
  WriteINIStr "$1\gen_bestlyrics.ini" "BestLyrics" "userLyrics" "1"
  WriteINIStr "$1\gen_bestlyrics.ini" "BestLyrics" "cacheActive" "Yes"
  WriteINIStr "$1\gen_bestlyrics.ini" "BestLyrics" "cacheDir" "$INSTDIR\BestLyrics\"
  WriteINIStr "$1\gen_bestlyrics.ini" "BestLyrics" "pluginLanguage" "English"
  WriteINIStr "$1\gen_bestlyrics.ini" "BestLyrics" "pluginScript" "Lyrics-World.de"

  ExecShell "open" '"$INSTDIR\BestLyrics\bestlyrics.txt"'

  ; prompt user, and if they select no, skip the following 3 instructions.
  MessageBox MB_YESNO|MB_ICONQUESTION \
             "The plug-in was installed. Would you like to run Winamp now?" \
             IDNO NoWinamp
  Exec '"$INSTDIR\Winamp.exe"'

  NoWinamp:
  SetOverwrite off
SectionEnd

; eof
