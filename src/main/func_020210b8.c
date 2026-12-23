/* Close every script slot that is in use, run the two teardown calls and
 * clear the whole player (0x30f4 bytes). */
extern void Fill32(int value, void *dst, unsigned int size);
extern void func_020212cc(void *p);
extern void func_02021bac(void);
extern void func_02023188(void);

typedef struct {
    int  f0;
    int  f4;
    char pad[0x618 - 8];
} Entry020210b8;

extern struct {
    char pad0[0x34];
    Entry020210b8 slots[8];
} data_02194340;

int func_020210b8(void) {
    void *fillbase = &data_02194340;
    int i;
    Entry020210b8 *e = data_02194340.slots;
    for (i = 0; i < 8; i++) {
        if (e->f4 != 0) {
            func_020212cc(e);
        }
        e++;
    }
    func_02023188();
    func_02021bac();
    Fill32(0, fillbase, 0x30f4);
    return 1;
}
