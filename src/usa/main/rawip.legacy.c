#include "../game/string_source.h"

int rawip(char *str, unsigned int *out) {
    unsigned int address = 0;
    int i;
    char *cursor = str;

    for (i = 0; i < 4; i++) {
        char *next;
        int octet;

        address = address << 8;
        octet = strtol10(cursor, &next);
        if (cursor == next) {
            return 0;
        }
        cursor = next;
        if ((unsigned int)octet > 0xff) {
            goto invalidAddress;
        }
        if (i != 3) {
            unsigned char separator = *(unsigned char *)cursor;

            cursor = cursor + 1;
            if (separator != '.') {
                goto invalidAddress;
            }
        }
        if (i != 3) {
            goto appendOctet;
        }
        if (*(unsigned char *)cursor == 0) {
            goto appendOctet;
        }
    invalidAddress:
        return 0;
    appendOctet:
        address |= octet;
    }
    *out = address;
    return 1;
}
