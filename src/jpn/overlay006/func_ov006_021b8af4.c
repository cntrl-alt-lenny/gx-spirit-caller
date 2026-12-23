extern void Fill32(int val, void *dst, int size);
extern unsigned int func_0202b08c(int id);
/* This caller passes the whole 32-bit card id, as in func_02011c38. */
extern int func_0202b95c(int id);
extern int data_020b4674;
extern unsigned char data_ov006_0225bdc0[];
extern unsigned char data_ov006_0225bdc1[];

int func_ov006_021b8af4(void)
{
    int i;
    unsigned char *p;
    int count;

    Fill32(0, data_ov006_0225bdc0, 0x5f0);
    i = 1;
    count = data_020b4674;
    if (i < count) {
        p = data_ov006_0225bdc1;
        do {
            *p++ = func_0202b95c(func_0202b08c(i));
            i++;
        } while (i < count);
    }
    return 1;
}
