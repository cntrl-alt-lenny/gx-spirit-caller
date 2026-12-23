extern int data_021025fc;
extern void func_0209bbe8(void);
extern int func_0209ba6c(int *time);

unsigned short func_0209e030(void) {
    int time[3];
    unsigned int value;
    if (data_021025fc == 0x10000) {
        func_0209bbe8();
        if (func_0209ba6c(time) == 0) {
            data_021025fc = (unsigned short)(time[2] + (time[1] << 8));
        }
    }
    value = (unsigned short)(data_021025fc + 1);
    data_021025fc = value;
    return value;
}
