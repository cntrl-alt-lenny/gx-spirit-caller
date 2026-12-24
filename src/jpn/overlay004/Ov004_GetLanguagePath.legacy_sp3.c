#include "ov004_wifi.h"
#include <runtime/string.h>

extern u8 gOv004_LanguageLetters[];
extern char gOv004_LanguagePath[];

#define LANGUAGE_LETTER 5

/* The name of a file in this language: "char/jb..." becomes "char/eb...". An 'x' there means the
 * same file for all, a 'y' one for Japanese and the rest. */
char *Ov004_GetLanguagePath(const char *path) {
    int language;

    strncpy(gOv004_LanguagePath, path, 63);
    if (((const u8 *)path)[LANGUAGE_LETTER] == 'x') {
        return gOv004_LanguagePath;
    }
    language = Ov004_GetLanguage();
    if (((const u8 *)path)[LANGUAGE_LETTER] == 'y' && language != LANGUAGE_JAPANESE) {
        return gOv004_LanguagePath;
    }
    gOv004_LanguagePath[LANGUAGE_LETTER] = gOv004_LanguageLetters[language];
    return gOv004_LanguagePath;
}
