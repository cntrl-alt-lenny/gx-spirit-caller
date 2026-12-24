extern void func_020951f0(void);
extern void func_020951dc(void);

int SND_GetWaveDataAddress(char *arr, int idx) {
    int *row;
    int val;
    func_020951f0();
    row = (int *)(arr + idx * 4);
    val = *(int *)((char *)row + 0x3c);
    if (val == 0) {
        goto zero;
    }
    if ((unsigned int)val < 0x2000000) {
        val = (int)(arr + val);
    }
    goto done;
zero:
    val = 0;
done:
    func_020951dc();
    return val;
}
