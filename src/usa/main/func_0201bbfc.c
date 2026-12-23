extern char *GetSystemWork(void);
extern void *func_ov000_021b2e78(const char *name);
extern char data_020c5c14[];
extern char data_020c5c28[];
extern char data_020c5c40[];
extern char data_020c5c58[];
extern char data_020c5c6c[];
extern char data_020c5c80[];
extern char data_020c5c98[];

int func_0201bbfc(int flags, int sub) {
    char *sys;

    sys = GetSystemWork();
    if (flags & 0x4000) {
        *(void **)(sys + 0x810) = func_ov000_021b2e78(data_020c5c14);
    } else if (flags & 0x8000) {
        if (sub) {
            *(void **)(sys + 0x810) = func_ov000_021b2e78(data_020c5c28);
        } else {
            *(void **)(sys + 0x810) = func_ov000_021b2e78(data_020c5c40);
        }
        *(int *)(sys + 0x918) = 4;
    } else if (flags & 0x10000) {
        if (sub) {
            *(void **)(sys + 0x810) = func_ov000_021b2e78(data_020c5c58);
        } else {
            *(void **)(sys + 0x810) = func_ov000_021b2e78(data_020c5c6c);
        }
        *(int *)(sys + 0x918) = 3;
    } else if (flags & 0x20000) {
        if (sub) {
            *(void **)(sys + 0x810) = func_ov000_021b2e78(data_020c5c80);
            *(int *)(sys + 0x918) = 3;
        } else {
            *(void **)(sys + 0x810) = func_ov000_021b2e78(data_020c5c98);
            *(int *)(sys + 0x918) = 4;
        }
    }

    return 1;
}
