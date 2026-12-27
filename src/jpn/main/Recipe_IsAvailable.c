extern unsigned int data_02105ad0[][2];       /* gSave.recipes */
extern void func_02008bf4(void);

int Recipe_IsAvailable(int group, int index) {
    func_02008bf4();
    return (data_02105ad0[group][index / 32] >> (index % 32)) & 1;
}
