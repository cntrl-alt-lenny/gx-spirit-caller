#include <runtime/string.h>

extern int DwcFriends_GetBuddyStatus(int entry, void *out);
extern int Dwc_ReadDelimitedValue(void *key, void *out, void *text, int sep);
extern unsigned int strtoul(const char *str, char **endptr, int base);
extern unsigned char data_020ff960;
extern unsigned char data_020ff964;

unsigned char func_020497a8(int arg0, char *out1, char *out2, int arg3)
{
    unsigned char buf[0x218];

    if (DwcFriends_GetBuddyStatus(arg0, buf + 4) != 0) {
        if (*(int *)(buf + 8) == 6) {
            if (out1 != 0) {
                if (Dwc_ReadDelimitedValue(&data_020ff960, buf, buf + 0xc, 0x2f) <= 0) {
                    *out1 = 0;
                } else {
                    *out1 = strtoul(buf, 0, 0xa);
                }
            }
            if (out2 != 0) {
                if (Dwc_ReadDelimitedValue(&data_020ff964, buf, buf + 0xc, 0x2f) <= 0) {
                    *out2 = 0;
                } else {
                    *out2 = strtoul(buf, 0, 0xa);
                }
            }
        } else {
            if (out1 != 0) {
                *out1 = 0;
            }
            if (out2 != 0) {
                *out2 = 0;
            }
        }
        if (arg3 != 0) {
            strcpy(arg3, buf + 0x10c);
        }
        return (unsigned char)*(int *)(buf + 8);
    }
    if (out1 != 0) {
        *out1 = 0;
    }
    if (out2 != 0) {
        *out2 = 0;
    }
    return 0;
}
