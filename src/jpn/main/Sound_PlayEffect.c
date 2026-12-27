extern int func_02034a34(int a);
extern int func_02036d2c(int idArg, int slot, int value, int flagsArg);
extern unsigned short gSound[];

int Sound_PlayEffect(int sound, int slot, int value, int flags) {
    if ((gSound[0x12 / 2] & 0x4000) == 0) {
        return 0;
    }
    return func_02036d2c(func_02034a34(sound) | 0x1000000, slot, value, flags | 0x1400);
}
