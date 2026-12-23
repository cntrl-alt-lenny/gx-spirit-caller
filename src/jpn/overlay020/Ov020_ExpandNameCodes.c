#include "../game/ov020_core.h"

typedef struct {
    int unk00;
    u32 language : 3;               /* 0 is Japanese */
} Save;

extern Save data_02104e6c;

extern int Strlen(const char *string);
extern char *STD_CopyString(char *dest, const char *src);
extern char *func_0202b0ac(int card);           /* the name of a card */
extern char *func_0202c1b4(int type);           /* the name of a monster type, from 1 */
extern char *func_0202c1d4(int attribute);      /* the name of an attribute, from 1 */

/* Copies a text and puts names in place of its codes: @cNNNN a card, @aNN an attribute, @tNN a
 * monster type (@a00 and @t00 are the first). Returns the length without the closing zero; with
 * no dest it only counts. */
int Ov020_ExpandNameCodes(char *dest, signed char *src) {
    signed char *in;
    char *out;
    int total;
    signed char c;
    signed char code;
    int tens, ones, length;

    in = src;
    out = dest;
    total = 0;
    c = *in;
    if (c != 0) {
        do {
            if (data_02104e6c.language == 0 && (c & 0x80)) {
                /* Two bytes for one Japanese character. */
                if (out != 0) {
                    out[0] = c;
                    out[1] = in[1];
                    out += 2;
                }
                in += 2;
                total += 2;
            } else if (c == '@') {
                code = in[1];
                switch (code) {
                case 'c':
                    tens = (in[4] - '0') * 10 + ((in[2] - '0') * 1000 + (in[3] - '0') * 100);
                    ones = in[5] - '0';
                    length = Strlen(func_0202b0ac(ones + tens));
                    if (out != 0) {
                        STD_CopyString(out, func_0202b0ac(ones + tens));
                        out += length;
                    }
                    total += length;
                    in += 6;
                    break;
                case 'a':
                    tens = (in[2] - '0') * 10;
                    ones = in[3] - '0' + 1;
                    length = Strlen(func_0202c1d4(ones + tens));
                    if (out != 0) {
                        STD_CopyString(out, func_0202c1d4(ones + tens));
                        out += length;
                    }
                    total += length;
                    in += 4;
                    break;
                case 't':
                    tens = (in[2] - '0') * 10;
                    ones = in[3] - '0' + 1;
                    length = Strlen(func_0202c1b4(ones + tens));
                    if (out != 0) {
                        STD_CopyString(out, func_0202c1b4(ones + tens));
                        out += length;
                    }
                    total += length;
                    in += 4;
                    break;
                default:
                    if (out != 0) {
                        out[0] = c;
                        out += 1;
                    }
                    in += 1;
                    total += 1;
                    break;
                }
            } else {
                if (out != 0) {
                    out[0] = c;
                    out += 1;
                }
                in += 1;
                total += 1;
            }
            c = *in;
        } while (c != 0);
    }
    return total;
}
