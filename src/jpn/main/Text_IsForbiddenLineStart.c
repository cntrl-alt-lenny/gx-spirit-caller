/* Check the next two-byte character before deciding where to wrap the line. */
#include "../game/text.h"

int Text_IsForbiddenLineStart(const unsigned char *text) {
    int code = (text[0] << 8) | text[1];
    switch (code) {
    case 0x8141: case 0x8142: case 0x8145: case 0x8148: case 0x8149:
    case 0x815b: case 0x815d: case 0x815e: case 0x8160: case 0x8163:
    case 0x816a: case 0x8176: case 0x8178: case 0x817a:
    case 0x829f: case 0x82a1: case 0x82a3: case 0x82a5: case 0x82a7:
    case 0x82c1: case 0x82e1: case 0x82e3: case 0x82e5:
    case 0x8340: case 0x8342: case 0x8344: case 0x8346: case 0x8348:
    case 0x8362: case 0x8383: case 0x8385: case 0x8387: case 0x8395: case 0x8396:
        return 1;
    default:
        return 0;
    }
}
