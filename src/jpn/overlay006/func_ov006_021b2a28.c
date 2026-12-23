/* func_ov006_021b2a28: zero a state buffer, pick a sub-buffer pointer,
 * conditionally log, then push two settings updates and mark a status
 * field.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    func_02001b84
 *     ldr   r1, .L_LIT0            ; data_ov006_021cf038
 *     mov   r0, #0x0
 *     mov   r2, #0x1c
 *     bl    Fill32
 *     ...
 *     ldmia sp!, {r3, pc}
 */

typedef struct {
    int field_0;
    unsigned int bits : 3;
} S_02104f4c_t;

typedef struct {
    int field_0;
    char _pad_4[0x14 - 4];
    int field_14;
} S_021cf140_t;

extern void func_02001b84(void);
extern void Fill32(int v, void *dst, int size);
extern S_021cf140_t data_ov006_021cf020;
extern char data_ov006_021cf038[0x1c];
extern char data_ov006_0224f328[];
extern char *func_ov006_021b6ae0(char *base, int sel, int idx);
extern S_02104f4c_t data_02104e6c;
extern void func_020a9698(void *a, void *b);
extern int func_ov005_021acf10(int a, int b);
extern char data_ov006_021cf090[];
extern int func_ov005_021acf28(int a, int b);

int func_ov006_021b2a28(void) {
    char *ptr;

    func_02001b84();
    Fill32(0, data_ov006_021cf038, 0x1c);

    ptr = func_ov006_021b6ae0(data_ov006_0224f328, 0, data_ov006_021cf020.field_14);

    if (((*(unsigned char *)ptr == 0) ^ (data_02104e6c.bits == 0)) == 0) {
        func_020a9698(data_ov006_021cf038, ptr + 1);
    }

    func_ov005_021acf10((int)data_ov006_021cf038, 2);
    func_ov005_021acf28((int)data_ov006_021cf090, 0x80000);
    data_ov006_021cf020.field_0 = 0xd;

    return 1;
}
