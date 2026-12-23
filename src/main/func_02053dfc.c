/* func_02053dfc: bounds-check then two ops. r0=self, r1=arg1, r2=idx.
 * _LIT0=data_020ffb10 (file), _LIT1=data_020ffb04 (msg). Assert if OOB.
 */

extern char data_020ffb04;
extern char data_020ffb10;
extern void func_020a6d54(const char *expr, const char *file, const char *func, int line);
extern void func_02054314(void *self, int idx);
extern void func_0205428c(void *self, int arg1, int idx);

struct Self { int count; };

void func_02053dfc(struct Self *self, int arg1, int idx) {
    if (idx < 0 || idx >= self->count)
        func_020a6d54(&data_020ffb10, &data_020ffb04, 0, 0xd3);

    func_02054314(self, idx);
    func_0205428c(self, arg1, idx);
}
