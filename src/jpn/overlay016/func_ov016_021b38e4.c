/* func_ov016_021b38e4: when the page index (unk12) changes, clear the text VRAM
 * and redraw the page-number label. */
#include "ov016_core.h"
extern char data_02102bb0[];
extern int func_0208de24(void);
extern void func_02094410(int val, int dst, int n);
extern void func_02001cec(void *a, int b, int c);
extern char *func_0202c06c(int id);
extern void func_02004f3c(void *a, char *b, int c, int d, int e, int f);
void func_ov016_021b38e4(void *arg0) {
    char *p = arg0;
    char *r;
    if (*(int *)(p + 16) == *(int *)(p + 12)) return;
    *(int *)(p + 16) = *(int *)(p + 12);
    func_02094410(0, func_0208de24() + 8384, 13440);
    func_02001cec(data_02102bb0, 30, 14);
    r = func_0202c06c(*(int *)(p + 12) + 1723);
    func_02004f3c(data_02102bb0, r, func_0208de24() + 8384, 2, 2, 12);
}
