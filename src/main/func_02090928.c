extern int func_02090a50(int a0, int a1, void *a2);
extern void OSi_FreeCardBus(void);

int func_02090928(int a0) {
    return func_02090a50(a0, 0x27fffe0, OSi_FreeCardBus);
}
