/* func_ov006_021c6858: zero-fill ov006 data + clear obj[0x4], return 1. */

extern void Fill32(unsigned int value, void *dest, int size_bytes);
extern char data_ov006_0225dd50[];

int func_ov006_021c6858(void *obj) {
    Fill32(0, data_ov006_0225dd50, 0x38);
    *(int *)((char *)obj + 0x4) = 0;
    return 1;
}
