/* func_ov006_021b28b0: init routine. Zero data_ov006_021cf038 (0x1c
 * bytes), fetch a slot pointer, and if the slot's first byte's
 * zero-ness matches data_02104e6c[1]'s low-3-bits zero-ness, notify
 * via func_020a9698. Then always kick off two sub-inits and set a
 * flag. */
extern void Fill32(unsigned int v, void *dst, unsigned int n);
extern void func_02001b84(void);
extern int data_02104e6c[];
extern char data_ov006_021cf038[];
extern void func_020a9698(void *a, void *b);
extern char *func_ov006_021b6ae0(void *a, int b, int c);
extern void func_ov005_021acf10(void *a, int b);
extern int data_ov006_021cf090[];
extern void func_ov005_021acf28(void *a, int b);
extern int data_ov006_021cf020[];
extern int data_ov006_0224f328[];

int func_ov006_021b28b0(void) {
    char *ptr;
    int cond1, cond2;

    func_02001b84();
    Fill32(0, data_ov006_021cf038, 0x1c);
    ptr = func_ov006_021b6ae0(data_ov006_0224f328, 2, 0);
    cond1 = (*(unsigned char *)ptr == 0) ? 1 : 0;
    cond2 = ((int)((unsigned)(data_02104e6c[1] << 29) >> 29) == 0) ? 1 : 0;
    if ((cond1 ^ cond2) == 0) {
        func_020a9698(data_ov006_021cf038, ptr + 1);
    }
    func_ov005_021acf10(data_ov006_021cf038, 1);
    func_ov005_021acf28(data_ov006_021cf090, 0x80000);
    data_ov006_021cf020[0] = 0xa;
    return 1;
}
