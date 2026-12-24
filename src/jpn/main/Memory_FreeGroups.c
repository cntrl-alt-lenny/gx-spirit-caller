/* Memory_FreeGroups: 3-iteration loop calling func_0207d238(*p, callback, i). */

typedef struct {
    char _pad0[0x1c];
    int  f_1c;
} state_02006918_t;

extern state_02006918_t data_02104e3c;
extern void Memory_FreeIfGroup(void *block, void *heap, int group);
extern void func_0207d238(int p, void *cb, int i);

void Memory_FreeGroups(void) {
    int i;
    for (i = 0; i < 3; i++) {
        func_0207d238(data_02104e3c.f_1c, Memory_FreeIfGroup, i);
    }
}
