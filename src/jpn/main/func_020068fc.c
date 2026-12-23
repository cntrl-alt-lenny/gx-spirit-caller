/* func_020068fc: 3-iteration loop calling func_0207d238(*p, callback, i). */

typedef struct {
    char _pad0[0x1c];
    int  f_1c;
} state_02006918_t;

extern state_02006918_t data_02104e3c;
extern void func_02006898(void);
extern void func_0207d238(int p, void *cb, int i);

void func_020068fc(void) {
    int i;
    for (i = 0; i < 3; i++) {
        func_0207d238(data_02104e3c.f_1c, func_02006898, i);
    }
}
