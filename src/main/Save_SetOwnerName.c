#include "game/owner_info.h"
#include "game/save_words.h"
#include "game/story_tables.h"

#include "game/data_strings.h"

#include <runtime/string.h>
#include "game/save_io.h"

extern void *__memcpy(void *dst, const void *src, unsigned long n);

/* Convert the console name to the selected language. An empty name uses the default. */
void Save_SetOwnerName(void) {
    struct OwnerInfo info;
    char out[0x20];
    char *dst = out;
    int i;

    OS_GetOwnerInfo(&info);
    /* Japanese: each UTF-16 character becomes its full-width Shift-JIS code (0x824f is '0',
     * 0x8260 'A', 0x8281 'a', 0x829f hiragana, 0x8340 katakana, which skips 0x837f); unknown
     * ones become 0x8148, '?'. Other languages: one byte, unknown ones '?'. */
    if (SAVE_STATE.data.language == LANGUAGE_JAPANESE) {
        for (i = 0; i < info.nicknameLength; i++) {
            int code = info.nickname[i];

            if (code >= (unsigned int)'0' && code <= (unsigned int)'9') {
                int encoded = code - '0';

                encoded += 0x824f;
                dst[0] = (unsigned short)encoded >> 8;
                dst[1] = encoded;
                dst += 2;
            } else if (code >= (unsigned int)'A' && code <= (unsigned int)'Z') {
                int encoded = code - 'A';

                encoded += 0x8260;
                dst[0] = (unsigned short)encoded >> 8;
                dst[1] = encoded;
                dst += 2;
            } else if (code >= (unsigned int)'a' && code <= (unsigned int)'z') {
                int encoded = code - 'a';

                encoded += 0x8281;
                dst[0] = (unsigned short)encoded >> 8;
                dst[1] = encoded;
                dst += 2;
            } else if (code >= 0x3041u && code <= 0x3093u) {
                int encoded = code - 0x3041;

                encoded += 0x829f;
                dst[0] = (unsigned short)encoded >> 8;
                dst[1] = encoded;
                dst += 2;
            } else if (code >= 0x30a1u && code <= 0x30f6u) {
                int encoded = code - 0x30a1;

                encoded += 0x8340;
                encoded += (encoded > 0x837e);
                dst[0] = (unsigned short)encoded >> 8;
                dst[1] = encoded;
                dst += 2;
            } else {
                int encoded = 0x8148;

                switch (code) {
                case ' ':
                    encoded = 0x8140;
                    break;
                case '!':
                    encoded = 0x8149;
                    break;
                case '"':
                    encoded = 0x8168;
                    break;
                case '#':
                    encoded = 0x8194;
                    break;
                case '$':
                    encoded = 0x8190;
                    break;
                case '%':
                    encoded = 0x8193;
                    break;
                case '&':
                    encoded = 0x8195;
                    break;
                case '\'':
                    encoded = 0x8166;
                    break;
                case '(':
                    encoded = 0x8169;
                    break;
                case ')':
                    encoded = 0x816a;
                    break;
                case '*':
                    encoded = 0x8196;
                    break;
                case '+':
                    encoded = 0x817b;
                    break;
                case ',':
                    encoded = 0x8143;
                    break;
                case '-':
                    encoded = 0x817c;
                    break;
                case '.':
                    encoded = 0x8144;
                    break;
                case '/':
                    encoded = 0x815e;
                    break;
                case ':':
                    encoded = 0x8146;
                    break;
                case ';':
                    encoded = 0x8147;
                    break;
                case '<':
                    encoded = 0x8183;
                    break;
                case '=':
                    encoded = 0x8181;
                    break;
                case '>':
                    encoded = 0x8184;
                    break;
                case '?':
                    encoded = 0x8148;
                    break;
                case '@':
                    encoded = 0x8197;
                    break;
                case '[':
                    encoded = 0x816d;
                    break;
                case '\\':
                    encoded = 0x815f;
                    break;
                case ']':
                    encoded = 0x816e;
                    break;
                case '^':
                    encoded = 0x814f;
                    break;
                case '_':
                    encoded = 0x8151;
                    break;
                case '{':
                    encoded = 0x816f;
                    break;
                case '}':
                    encoded = 0x8170;
                    break;
                case 0x3000:
                    encoded = 0x8140;
                    break;
                case 0x3001:
                    encoded = 0x8141;
                    break;
                case 0x3002:
                    encoded = 0x8142;
                    break;
                case 0xff1f:
                    encoded = 0x8148;
                    break;
                case 0xff01:
                    encoded = 0x8149;
                    break;
                case 0xff3e:
                    encoded = 0x814f;
                    break;
                case 0x30fc:
                    encoded = 0x815b;
                    break;
                case 0xff0f:
                    encoded = 0x815e;
                    break;
                case 0xff3c:
                    encoded = 0x815f;
                    break;
                case 0xff5e:
                    encoded = 0x8160;
                    break;
                case 0xff5c:
                    encoded = 0x8162;
                    break;
                case 0xff5b:
                    encoded = 0x816f;
                    break;
                case 0xff5d:
                    encoded = 0x8170;
                    break;
                case 0x300c:
                    encoded = 0x8175;
                    break;
                case 0x300d:
                    encoded = 0x8176;
                    break;
                case 0xd7:
                    encoded = 0x817e;
                    break;
                case 0xf7:
                    encoded = 0x8180;
                    break;
                case 0x221e:
                    encoded = 0x8187;
                    break;
                case 0x2234:
                    encoded = 0x8188;
                    break;
                case 0x2606:
                    encoded = 0x8199;
                    break;
                case 0x2605:
                    encoded = 0x819a;
                    break;
                case 0x25cb:
                    encoded = 0x819b;
                    break;
                case 0x25cf:
                    encoded = 0x819c;
                    break;
                case 0x25ce:
                    encoded = 0x819d;
                    break;
                case 0x25c7:
                    encoded = 0x819e;
                    break;
                case 0x25c6:
                    encoded = 0x819f;
                    break;
                case 0x25a1:
                    encoded = 0x81a0;
                    break;
                case 0x25a0:
                    encoded = 0x81a1;
                    break;
                case 0x25b3:
                    encoded = 0x81a2;
                    break;
                case 0x25b2:
                    encoded = 0x81a3;
                    break;
                case 0x25bd:
                    encoded = 0x81a4;
                    break;
                case 0x25bc:
                    encoded = 0x81a5;
                    break;
                case 0x203b:
                    encoded = 0x81a6;
                    break;
                case 0x3012:
                    encoded = 0x81a7;
                    break;
                case 0x2192:
                    encoded = 0x81a8;
                    break;
                case 0x2190:
                    encoded = 0x81a9;
                    break;
                case 0x2191:
                    encoded = 0x81aa;
                    break;
                case 0x2193:
                    encoded = 0x81ab;
                    break;
                case 0x266d:
                    encoded = 0x81f3;
                    break;
                case 0x266a:
                    encoded = 0x81f4;
                    break;
                }
                dst[0] = (unsigned short)encoded >> 8;
                dst[1] = encoded;
                dst += 2;
            }
        }
    } else {
        for (i = 0; i < info.nicknameLength; i++) {
            int code = info.nickname[i];
            int encoded;

            if (code >= (unsigned int)' ' && code <= (unsigned int)'~') {
                switch (code) {
                case '@':
                case '`':
                    *dst++ = '?';
                    break;
                default:
                    *dst++ = code;
                    break;
                }
            } else if (code >= 0xa0u && code <= 0xfcu) {
                *dst++ = code;
            } else {
                encoded = '?';
                switch (code) {
                case 0x20ac:
                    encoded = 0x80;
                    break;
                case 0x152:
                    encoded = 0x8c;
                    break;
                case 0x201c:
                    encoded = 0x93;
                    break;
                case 0x201d:
                    encoded = 0x94;
                    break;
                case 0x2122:
                    encoded = 0x99;
                    break;
                case 0x153:
                    encoded = 0x9c;
                    break;
                }
                *dst++ = encoded;
            }
        }
    }
    *dst = 0;
    /* SAVE_STATE.data is gSave; the original reaches some members from the start of the save
     * state. */
    if (out[0] == 0) {
        if (SAVE_STATE.data.language == LANGUAGE_JAPANESE) {
            __memcpy(gSave.name, gDefaultOwnerNameJapanese, 3);
        } else {
            __memcpy(gSave.name, gDefaultOwnerName, 2);
        }
    } else {
        strncpy(gSave.name, out, 20);
        SAVE_STATE.data.name[20] = 0;
    }
    SAVE_STATE.data.nameLanguage = (unsigned char)SAVE_STATE.data.language;
}
