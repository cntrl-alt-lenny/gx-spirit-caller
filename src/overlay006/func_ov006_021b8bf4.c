extern void Fill32(int val, void *dst, int size);
extern unsigned int func_0202b0e0(int id);
/* This caller passes the whole 32-bit card id, as in func_02011c6c. */
extern unsigned short func_0202b9b0(int key);
extern int data_020b4768;
extern unsigned char data_ov006_0225bee0[];
extern unsigned char data_ov006_0225bee1[];

int func_ov006_021b8bf4(void)
{
    int i;
    unsigned char *p;
    int count;

    Fill32(0, data_ov006_0225bee0, 0x5f0);
    i = 1;
    count = data_020b4768;
    if (i < count) {
        p = data_ov006_0225bee1;
        do {
            *p++ = func_0202b9b0(func_0202b0e0(i));
            i++;
        } while (i < count);
    }
    return 1;
}
