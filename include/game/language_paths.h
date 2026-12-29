#ifndef GAME_LANGUAGE_PATHS_H_
#define GAME_LANGUAGE_PATHS_H_

/* In a path the marker stands for the letter of a language. */
extern char *gLanguagePathLetters[6];    /* indexed by gSave.language */
/* The marker is followed by the six letters. The fallback indexes from the marker. */
extern char *gLanguagePathMarker[];
extern char gLanguagePathLetterE[4];
extern char gLanguagePathLetterF[4];
extern char gLanguagePathLetterG[4];
extern char gLanguagePathLetterItalian[4];
extern char gLanguagePathLetterJ[4];
extern char gLanguagePathLetterSpanish[4];
extern char gLanguagePathMarkerString[4];

#endif
