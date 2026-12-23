/* func_02067280: format into a local via sprintf(buf, &fmt, a1), then
 * func_02067220(a0, buf). */
#include <runtime/stdio.h>

extern char data_021016b4[];
extern void func_02067220(int, void *);
void func_02067280(int a0, int a1){
    char local[24];
    sprintf(local, data_021016b4, a1);
    func_02067220(a0, local);
}
