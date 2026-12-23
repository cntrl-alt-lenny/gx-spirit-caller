/* func_02053d88: bounds-check then two ops. r0=self, r1=arg1, r2=idx.
 * _LIT0=data_020ffa30 (file), _LIT1=data_020ffa24 (msg). Assert if OOB.
 */

extern char data_020ffa24;
extern char data_020ffa30;
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern void func_020542a0(void *self, int idx);
extern void func_02054218(void *self, int arg1, int idx);

struct Self { int count; };

void func_02053d88(struct Self *self, int arg1, int idx) {
    if (idx < 0 || idx >= self->count)
        func_020a6c60(&data_020ffa30, &data_020ffa24, 0, 0xd3);

    func_020542a0(self, idx);
    func_02054218(self, arg1, idx);
}
