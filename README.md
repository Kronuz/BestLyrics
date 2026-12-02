# BestLyrics

![BestLyrics by Kronuz](logo.png)

A Winamp 2 and 5 plugin that found the lyrics of the song playing, showed them in Winamp's
built-in browser, and cached them. It began in 2001 as an improved take on the pureLYRICS
plugin; 2.8 was its last release, at the end of 2006.

![BestLyrics in Winamp, from my old website](winamp.png)

From version 2.6 it learned lyrics sites from scripts in its own language (`Parser.y`,
`Lexer.l`, built with flex++ and bison++), matched songs with a fuzzy Ratcliff-Obershelp
comparison (`rbl.cpp`), compressed certified scripts with Ross Williams' LZRW3-A, and ran a
small HTTP server so installs could answer each other's lookups. The UI shipped in thirteen
languages, translated by volunteers credited in the about box.

- Top level: the plugin's C++ source (Visual Studio 2003).
- `Files/`: the scripts (`Source/*.site`), the display program (`sBestLyrics.prg`) and the
  language modules. Translators' email addresses are removed from them.

## Read more

[BestLyrics](https://kronuz.com/projects/early-work/bestlyrics/) on my blog.

Part of my [early work](https://kronuz.com/projects/early-work/), the projects from my first website, recovered from an old backup.

Released under the MIT license, see `LICENSE`.
