/* func_ov002_022b3898: gate on self->f0!=0. Then require the MAIN-region
 * gSharedState.f_b88 be 1/2 (with f_b9c!=0) or exactly 3; else return.
 * On success: self->f68=1, forward to func_ov002_022b35d8, then fire a
 * fixed Sound_PlayEffect event. */
typedef struct {
    char _pad0[0xb88];
    int f_b88;
    char _pad1[0xb9c - 0xb88 - 4];
    int f_b9c;
} MainGameState;

extern MainGameState gSharedState;
extern void func_ov002_022b35d8(void *self, int a, int b);
extern int Sound_PlayEffect(int a, int b, int c, int d);

void func_ov002_022b3898(void *self) {
    int isOneOrTwo;
    int state;

    if (*(int *)self == 0)
        return;

    state = gSharedState.f_b88;
    isOneOrTwo = 1;
    if (state != 1 && state != 2)
        isOneOrTwo = 0;

    if (!((isOneOrTwo && gSharedState.f_b9c != 0) || state == 3))
        return;

    *(int *)((char *)self + 0x68) = 1;
    func_ov002_022b35d8(self, gSharedState.f_b9c, 0);
    Sound_PlayEffect(0x5e, -1, 0, 1);
}
