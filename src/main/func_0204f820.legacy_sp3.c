#include <nitro/os_format.h>

typedef struct {
    unsigned char _pad00[0xd];
    unsigned char field_d;
    unsigned char _pad0e[0x15 - 0xe];
    unsigned char field_15;
    unsigned char field_16;
} State;

extern void *DwcMatch_GetWork(void);
extern void func_02045c7c(const char *key, const char *value, char *out, int sep);
extern int func_02045c34(const char *key, const char *value, char *out, int sep);
extern int DwcFriends_SetPresence(int id, char *a, char *b);

extern char data_020ff968[]; /* "%u" */
extern char data_020ffa58[]; /* "SCM" */
extern char data_020ffa5c[]; /* "SCN" */
extern char data_020ff9c8[]; /* "VER" */

int func_0204f820(void) {
    char num[12];
    char text[32];

    if (((State *)DwcMatch_GetWork())->field_15 != 2) {
        return 0;
    }
    OS_SNPrintf(num, 12, data_020ff968, ((State *)DwcMatch_GetWork())->field_16 + 1);
    func_02045c7c(data_020ffa58, num, text, '/');
    OS_SNPrintf(num, 12, data_020ff968, ((State *)DwcMatch_GetWork())->field_d + 1);
    func_02045c34(data_020ffa5c, num, text, '/');
    OS_SNPrintf(num, 12, data_020ff968, 3);
    func_02045c34(data_020ff9c8, num, text, '/');
    return DwcFriends_SetPresence(6, text, 0);
}
