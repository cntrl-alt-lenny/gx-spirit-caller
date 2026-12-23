/* func_ov010_021b4044: bind arg0 to the 8bb4[arg1] template (020a6afc) and the
 * 8c14 layout (020a6a28), then stamp its glyph byte from 8900[profile-nibble]. */
#include "ov010_core.h"
extern char data_ov010_021b8ab4[];
extern char data_ov010_021b8b14[];
extern char data_ov010_021b8800[];
extern char data_02104e6c[];
extern void STD_CopyString(void *a, int b);
extern char *STD_SearchString(void *a, void *b);
void func_ov010_021b4044(void *arg0, int arg1) {
    char *p;
    STD_CopyString(arg0, *(int *)(data_ov010_021b8ab4 + arg1 * 4));
    p = STD_SearchString(arg0, data_ov010_021b8b14);
    *p = *(signed char *)(data_ov010_021b8800 + ((unsigned int)(*(int *)(data_02104e6c + 4) << 29) >> 29));
}
