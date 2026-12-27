extern unsigned int data_02105bb0[][2];       /* gSave.recipes */
extern void func_02008c10(void);

int Recipe_IsAvailable(int group, int index) {
    func_02008c10();
    return (data_02105bb0[group][index / 32] >> (index % 32)) & 1;
}
