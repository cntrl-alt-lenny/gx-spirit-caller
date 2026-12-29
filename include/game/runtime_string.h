#ifndef GAME_RUNTIME_STRING_H_
#define GAME_RUNTIME_STRING_H_

/* Measure, copy, compare and convert strings and byte spans. */

extern int Runtime_CompareIgnoringCase(const char *a, const char *b);
extern void Runtime_FillBytes(unsigned char *dst, int value, unsigned int size);
extern int STD_CopyLString(char *dst, const char *src, int size);
extern char *STD_SearchString(char *text, const char *pattern);
extern unsigned int mbstowcs(unsigned short *dst, const char *src, unsigned int size);
extern int mbtowc(unsigned short *dst, const char *src, unsigned int length);
extern int stricmp(const unsigned char *s1, const unsigned char *s2);
extern unsigned short *wcschr(unsigned short *str, unsigned short needle);
extern unsigned short *wcscpy(unsigned short *dst, const unsigned short *src);
extern int wcslen(const unsigned short *s);
extern unsigned int wcstombs(char *dst, const unsigned short *src, unsigned int size);
extern unsigned short *wmemcpy(unsigned short *a, const unsigned short *b, int c);

#endif /* GAME_RUNTIME_STRING_H_ */
