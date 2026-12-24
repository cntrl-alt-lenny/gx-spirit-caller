/* Ov002_ResolveOjamuscle: default tier (r3-spill: 4 callee-saved is
 * odd... wait 4 is even, but +lr=5 is odd, padded with r3).
 * Guard chain (Ov002_IsTargetStillThere/0225764c) then dispatches
 * func_ov002_021d5a08 with a computed msec value.
 */

extern int func_ov002_021e9ac4(void *self, int player, int idx);
extern int func_ov002_02257750(void *self, void *callback);
extern int Ov002_DestroySlots(void *self, int a);
extern int Ov002_IsTargetStillThere(void *self, int a, int b);
extern unsigned short Ov002_GetTargetSlot(void *self, int a);
extern int func_ov002_0225764c(void *self, int byte0, int byte1);
extern int func_ov002_021b4618(int a);
extern int func_ov002_021d5a08(void *self, int a, int b, unsigned short word0,
                               unsigned short c, unsigned short d);

typedef struct {
    unsigned short word0;
} func_ov002_02233d2c_t;

int Ov002_ResolveOjamuscle(func_ov002_02233d2c_t *self) {
    int r1v = func_ov002_02257750(self, (void *)func_ov002_021e9ac4);
    int r7 = Ov002_DestroySlots(self, r1v);

    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        int packed = Ov002_GetTargetSlot(self, 0);
        int byte0 = packed & 0xff;
        unsigned short lo16 = (unsigned short)packed;
        int byte1 = (lo16 >> 8) & 0xff;

        if (func_ov002_0225764c(self, byte0, byte1) != 0) {
            int val = func_ov002_021b4618(r7) * 1000;
            unsigned short trunc = (unsigned short)val;
            func_ov002_021d5a08(self, byte0, byte1, self->word0, 3, trunc);
        }
    }

    return 0;
}
