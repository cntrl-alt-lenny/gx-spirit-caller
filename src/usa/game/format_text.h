#ifndef GAME_FORMAT_TEXT_H_
#define GAME_FORMAT_TEXT_H_

#include "../game/base_ten.h"
#include "../game/string_source.h"
#include "game/types.h"
#include "game/wide_print_buffer.h"

extern unsigned short gWideUpperNegativeInfText[6];
extern unsigned short gWideNegativeNanUpperText[6];
extern unsigned short gWideNegativeNanLowerText[6];
extern unsigned short gWideNegativeInfinityLower[6];
extern unsigned short gWideHexFloatZeroText[6];
extern unsigned short gWideNanText[4];
extern unsigned short gWideNanLowerText[4];
extern unsigned short gWideInfinityText[4];
extern unsigned short gWideInfString[4];
extern unsigned short gWideEmptyString[2];
extern char gWideFormatNullString[4];
extern unsigned short gEmptyWideText[2];
extern char gPrintfNullText[4];

extern int Os_FormatText(char *out, const char *format, char *args);
extern int Os_FormatTextToBuffer(char *out, u32 size, const char *format, char *args);
extern int __StringWrite(void *context, const char *src, int size);
extern int __pformatter(int (*write)(void *, const char *, int), void *context, char *formatText,
    char *ap);
extern int __sformatter(CharSource read, void *context, const char *format, char *args, int secure);
extern unsigned short *__wStringWrite(WidePrintBuffer *buf, const unsigned short *src,
    unsigned int count);
extern int __wpformatter(unsigned short *(*write)(WidePrintBuffer *, const u16 *, unsigned int),
    WidePrintBuffer *ctx, const u16 *formatText, int *args);
extern char *double2hex(double value, char *end, PrintfFormat format);
extern unsigned short *double2hex__wide(double value, unsigned short *end, WidePrintfFormat format);
extern char *float2str(double value, char *end, PrintfFormat format);
extern unsigned short *float2str__wide(double value, unsigned short *end, WidePrintfFormat format);
extern u16 *long2str__wide(unsigned int value, u16 *end, WidePrintfFormat fmt);
extern char *parse_format(char *format, char **args, PrintfFormat *out);
extern const u16 *parse_format__wide(const u16 *p, int **args, WidePrintfFormat *out);
extern int snprintf(unsigned char *dst, unsigned int limit, const char *fmt, ...);
extern int sscanf(const char *src, const char *format, ...);
extern int vsnprintf(unsigned char *dst, unsigned int limit, const char *fmt, char *ap);
extern int vsscanf(const char *src, const char *format, char *args);
extern int vswprintf(unsigned short *data, unsigned int size, const unsigned short *format,
    void *args);

/* Where the text goes. `cursor` also moves on when there is no `room` left. */
typedef struct TextSink {
    unsigned int room;
    char *cursor;
    char *start;
} TextSink;

typedef struct {
    unsigned char *data;
    unsigned int limit;
    int cursor;
} PrintBuffer;

#endif
