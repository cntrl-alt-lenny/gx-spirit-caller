/* game/base_ten.h: the C library's decimal form of a double, and what printf hands its number
 * converters.
 *
 * From our own matched code. The digits of a BaseTen are the values 0 to 9 or the characters '0'
 * to '9', and `power10` is that of the first or of the last one:
 * - inside the library: values, first digit;
 * - out of __num2dec, and into __dec2num: characters, last digit;
 * - in float2str and float2str__wide, and in their rounding: characters, first digit.
 * The most significant digit comes first. 'I' or 'N' as the first digit is infinity or NaN.
 */
#ifndef GAME_BASE_TEN_H_
#define GAME_BASE_TEN_H_

#define BASE_TEN_DIGITS 32

typedef struct BaseTen {
    signed char negative;                      /* 0x00 */
    unsigned char unk01;                       /* 0x01 */
    short power10;                             /* 0x02 */
    unsigned char used;                        /* 0x04: digits in use */
    unsigned char digitBytes[BASE_TEN_DIGITS]; /* 0x05 */
} BaseTen;                                     /* 0x26 */

/* What __num2dec is asked for. */
typedef struct DigitRequest {
    unsigned char unk00;   /* callers set 0 */
    short requestedDigits; /* 0x02 */
} DigitRequest;

/* __fpclassifyd's results for the two special values; its other results are above these. */
#define FPCLASS_NAN 1
#define FPCLASS_INFINITE 2

/* One printf conversion, as parse_format reads it. */
typedef struct PrintfFormat {
    unsigned char justify;      /* 0x00: 0 left, 1 pad with spaces, 2 pad with zeros */
    unsigned char sign;         /* 0x01: PRINTF_SIGN_... */
    unsigned char hasPrecision; /* 0x02 */
    unsigned char alternate;    /* 0x03: the '#' flag */
    unsigned char length;       /* 0x04: the size modifier */
    unsigned char conversion;   /* 0x05: the letter */
    int width;                  /* 0x08 */
    int precision;              /* 0x0c */
} PrintfFormat;                 /* 0x10 */

/* The same from parse_format__wide: the letter is a wide character. */
typedef struct WidePrintfFormat {
    unsigned char justify;      /* 0x00 */
    unsigned char sign;         /* 0x01 */
    unsigned char hasPrecision; /* 0x02 */
    unsigned char alternate;    /* 0x03 */
    unsigned char length;       /* 0x04 */
    unsigned short conversion;  /* 0x06 */
    int width;                  /* 0x08 */
    int precision;              /* 0x0c */
} WidePrintfFormat;             /* 0x10 */

#define PRINTF_SIGN_NONE 0
#define PRINTF_SIGN_PLUS 1
#define PRINTF_SIGN_SPACE 2

/* The conversions test the precision, and some lengths, against this. A result can be longer. */
#define PRINTF_CONVERSION_MAX 509

extern void __dorounddecup(BaseTen *number, int count);
extern int __equals_dec(const BaseTen *left, const BaseTen *right);
extern int __less_dec(const BaseTen *left, const BaseTen *right);
extern void __minus_dec(BaseTen *difference, const BaseTen *larger, const BaseTen *smaller);
extern void __num2dec(const DigitRequest *request, double value, BaseTen *out);
extern void __num2dec_internal(BaseTen *out, double value);
extern void __rounddec(BaseTen *number, int count);
extern void __str2dec(BaseTen *out, const char *text, int power10);
extern void __timesdec(BaseTen *product, const BaseTen *left, const BaseTen *right);
extern void __two_exp(BaseTen *out, int exponent);
extern void __ull2dec(BaseTen *out, unsigned long long value);
extern int count_digits(unsigned short *digits, int n);
extern void round_decimal(BaseTen *d, int n);
extern void round_decimal__wide(BaseTen *value, int n);

#endif
