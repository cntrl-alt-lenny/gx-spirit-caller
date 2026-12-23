/* func_020186b0: the last of the 45 steps that func_020186c8 calls, and an empty one. The original
 * still makes the test that the other steps start with, without using the result. */
typedef struct {
    char pad0[0x8d8];
    unsigned int unk8d8 : 1;
    unsigned int rest : 31;
} SystemWork;

extern SystemWork *GetSystemWork(void);

void func_020186b0(int *unused) {
    if (GetSystemWork()->unk8d8 == 0) return;
}
