/* func_020526f4: strncpy(a0+6, &tbl, 2); a0->f4(u16) = a1; a0->f0 = a2. */
#include <runtime/string.h>

extern char data_020ff9b8[];
void func_020526f4(char *a0, int a1, int a2){
    strncpy(a0 + 6, data_020ff9b8, 2);
    *(unsigned short *)(a0 + 4) = a1;
    *(int *)a0 = a2;
}
