extern int func_02090af0(int a0, int a1, void *a2);
extern void OSi_AllocateCardBus(void);

int func_02090944(int a0) {
    return func_02090af0(a0, 0x27fffe0, OSi_AllocateCardBus);
}
