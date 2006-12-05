Minibrowser API Support for Winamp 5.22+
developed by whoami (<email removed>)

Current version: 0.7.2 (see CHANGE LOG for details)

Usage:
Just install this plugin and any other plugin for minibrowser. The plugin for minibrowser should work fine.

Source:
The source for this plugin will be extracted on winamp/plugin/gen_mbapi_source. If you do not need source, just delete the folder.

License:
This program is in public domain; you may distribute, modify, or (put your own action).
However, opening modified source is encouraged in the name of humanity.

This program is distributed as-is; the developer has no responsibility against
any side-effects using this program. Use it in your own risk.


*** CHANGE LOG ***
0.1
Initial release

0.2
Fixed : multi-user compatible (Thanks for DrO)
Fixed : Winamp does not quit correctly with this plugin (though let me know if there is any better solution)

0.3
Fixed : Permanantly fixed "Winamp does not quit correctly with this plugin". (whew;)
Fixed : this plugin will be automatically disabled under Winamp 5.21.
Fixed : Un-subclassing routine fixed to a proper way (DrO's way), but GetWindowLong() STILL fails on my computer.., well.
Added : "IPC_IS_MBAPI_ABSENT" feature. (See readme.txt for details)

0.4
Fixed : This plugin is now add "http://" to URL if no protocol is specified.
Fixed : SendMessage(..., NULL, IPC_MBURL) IPC call now opens "Now Playing" window.
Added : "Visit last URL when Winamp starts" feature
Added : This plugin proceeds following IPC calls :
	IPC_MBURL	(works the same as IPC_MBOPEN)
	IPC_MBGETCURURL	(works the same as IPC_GETMBURL)
	IPC_MBCMD	(without MBCMD_MISC)
	IPC_MBREFRESH
	IPC_GETWND (with IPC_GETWND_MB, returns the hwnd of Internet Explorer_Server)
	IPC_ISWNDVISIBLE (with IPC_GETWND_MB)

0.4.1 (thanks to dllmain)
Fixed : Font trouble in config dialog by turning on "Use System font"
Added : Visual Studio 2003 project files
Added : NSIS Installer script
Changed : Some refactoring

0.5
Fixed : A dumb missing () on the code (okay, call me a lazy AND careless developer; )
Fixed : Modern skin - Classic skin compatibility issue
Changed : Some more refactoring for readability

0.5.1 (thanks to dllmain)
Changed : NSIS Installer now asks if one needs the source

0.5.2 (thanks to dllmain)
Added : This plugin understands "about:blank"

0.5.3
Fixed : A dumber (than missing ()..) bug, which is leaving a test code on OnIpcMbCmd(), removed.
Changed : Some info for minibrowser-related plugin is separated to readme_for_minibrowser_developers.txt.

0.5.4
Fixed : Installer file version info (non-critical)
Changed : Installer title with plugin version again
Changed : gen_mbapi_readme.txt only installed once not twice

0.6
Fixed : IPC_MBOPEN(REAL) for NULL parameter now works if the minibrowser is up or not.

0.7
Changed : This plugin now uses IWebBrowser2 (a higher layer of Internet Explorer controller) 
          instead of IHTMLDocument2
Fixed : This plugin now accepts "standard" URL protocols including "file://"
Fixed : Major bug that gen_mbapi lose control when a user changes Media Library view from "Now Playing"
        and changes back to "Now Playing" after gen_mbapi having control over the Minibrowser
Added : Minibrowser now shows a context menu. It only has "Open URL..." selection though (no .lks support yet)
Added : This plugin proceeds following IPC callback calls :
	IPC_CB_ONSHOWWND (with IPC_CB_WND_MB)
	IPC_CB_ONHIDEWND (with IPC_CB_WND_MB)
Added : This plugin proceeds following WM_COMMAND calls :
	WINAMP_OPTIONS_MINIBROWSER (shows config dialog of this plugin)
	MB_FWD
	MB_BACK
	MB_RELOAD
	MB_OPENMENU
	MB_OPENLOC

0.7.1
Fixed : DoesNowPlayingExist() should find a correct plugin directory

0.7.2
Changed : Requested opening message (e.g. VisitLastURL) is now unaffected by IPC_MBBLOCK


*** Known Bugs (and todos) ***
- No .lks support
- No URL button on the minibrowser
- Following IPC calls are not proceeded :
	IPC_MBGETDESC	(no .lks support)
	IPC_MBCHECKLOCFILE	(no idea what this does)
	IPC_MBGETDEFURL	(no .lks support)
	IPC_MBCMD with MBCMD_MISC	(no idea what this does)
- Following WM_COMMAND call is not proceeded :
	MB_UPDATE	(no .lks support (and it won't be supported because the .lks download feature
                         of Winamp site is gone)
