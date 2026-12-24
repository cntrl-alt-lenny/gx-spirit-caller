/* Ov002_CountSlotsWhere: thunk — tail-call func_ov002_022577a0 with r2=~0x0.
 *
 *     ldr ip, =
 *     mvn r2, #0x0
 *     bx  ip
 */

typedef int (*Callback02257888)(void *self, int player, int idx);

extern int func_ov002_022577a0(void *self, Callback02257888 fn, int target);

int Ov002_CountSlotsWhere(void *self, Callback02257888 fn) {
    return func_ov002_022577a0(self, fn, -1);
}
