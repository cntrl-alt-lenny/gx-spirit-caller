extern void *func_02037b04(void);
struct s37b34 {
    char _pad[0x34];
    unsigned int f_34;
};

int Sound_GetCurrentMusic(void) {
    struct s37b34 *entry = func_02037b04();

    if (!entry) {
        return -1;
    }
    return entry->f_34 & 0xffff;
}
