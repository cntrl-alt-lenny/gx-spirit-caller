/* func_02052768: strncpy(a0+6, &tbl, 2); a0->f4(u16) = a1; a0->f0 = a2. */
#include <runtime/string.h>

extern char data_020ffa98[];
void func_02052768(char *a0, int a1, int a2){
    strncpy(a0 + 6, data_020ffa98, 2);
    *(unsigned short *)(a0 + 4) = a1;
    *(int *)a0 = a2;
}
