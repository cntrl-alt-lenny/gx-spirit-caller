extern unsigned int data_02105bb0[][2];       /* gSave.recipes */
extern void func_02008c10(void);

void Recipe_SetAvailable(int group, int index, int available) {
    unsigned int *bits;

    bits = data_02105bb0[group];
    func_02008c10();
    bits[index / 32] = (bits[index / 32] & ~(1 << (index % 32))) | (available << (index % 32));
}
