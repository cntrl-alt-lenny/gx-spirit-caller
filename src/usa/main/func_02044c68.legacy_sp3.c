typedef struct {
    unsigned long long a;
    unsigned long long b;
    unsigned short info;
    unsigned short counter;
} Record;
extern void func_020445c0(Record *rec);
extern void func_0209bbe8(void);
extern int func_0209bb2c(void *a0);
extern int func_0209ba6c(void *a0);
extern long long func_0209bdac(void *date, void *time);
extern unsigned int func_02093100(void);
extern unsigned long long func_02092fc8(void);
extern void func_02093a20(unsigned char *out);
extern unsigned long long func_02045080(unsigned int, unsigned int, unsigned int, unsigned int);
int func_02044c68(Record *rec) {
    unsigned char mac[6] = {0, 0, 0, 0, 0, 0};
    int date[4];
    int time[4];
    long long seconds;
    int seed;
    unsigned int multiplier;
    unsigned int addend;
    int address;
    unsigned char flag;
    func_020445c0(rec);
    func_0209bbe8();
    if (func_0209bb2c(date) != 0) return 0;
    if (func_0209ba6c(time) != 0) return 0;
    seconds = func_0209bdac(date, time);
    if (seconds < 0) return 0;
    /* The original adds the address of func_02092fc8 to the time without calling it. */
    if (func_02093100() != 0) seconds += (unsigned int)func_02092fc8;
    multiplier = 0x5d588b65;
    addend = 0x269ec3;
    func_02093a20(mac);
    seed = (unsigned int)seconds;
    flag = ((mac[0] << 16) | (mac[1] << 8) | mac[2]) != 0x9bf;
    address = (mac[3] << 16) | (mac[4] << 8) | mac[5];
    seed = seed * multiplier + addend;
    rec->info = (((unsigned int)seed >> 16) * 1000) >> 16;
    rec->b = 0;
    while (rec->b == 0) {
        seed = seed * multiplier + addend;
        while (seed == 0 || rec->counter == (unsigned short)seed)
            seed = seed * multiplier + addend;
        rec->counter = seed;
        rec->b = func_02045080(rec->counter, address, flag, 0);
    }
    return 1;
}
