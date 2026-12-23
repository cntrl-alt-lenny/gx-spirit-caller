/* func_020672f4: format into a local via sprintf(buf, &fmt, a1), then
 * func_02067294(a0, buf). */
#include <runtime/stdio.h>

extern char data_02101794[];
extern void func_02067294(int, void *);
void func_020672f4(int a0, int a1){
    char local[24];
    sprintf(local, data_02101794, a1);
    func_02067294(a0, local);
}
