#include "../game/file_names.h"

/* gLanguageSuffixes: the three letters of each language, by the number of the language. */
extern char gLanguageSuffixGerman[];    /* "GER" */
extern char gLanguageSuffix_Jpn[];    /* "JPN" */
extern char gLanguageSuffixEnglish[];    /* "ENG" */
extern char gLanguageSuffixSpa[];    /* "SPA" */
extern char gLanguageSuffixItalian[];    /* "ITA" */
extern char gLanguageSuffixFra[];    /* "FRA" */

const char *const gLanguageSuffixes[6] = {
    gLanguageSuffix_Jpn,
    gLanguageSuffixEnglish,
    gLanguageSuffixGerman,
    gLanguageSuffixFra,
    gLanguageSuffixItalian,
    gLanguageSuffixSpa,
};
