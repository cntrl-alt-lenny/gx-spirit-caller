typedef struct {
    unsigned int a, b;
    unsigned char pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    struct { unsigned int:23; unsigned int flag:1; unsigned int:8; };
    struct { unsigned int:8; unsigned int x:4; unsigned int y:4; unsigned int:1; unsigned int mid4:4; unsigned int:11; };
} state_t;
extern state_t data_02102c90;
extern char data_ov020_021ae0a8[];
extern struct { unsigned int a; unsigned int mode:3; unsigned int:29; } data_02104f4c;
extern void *Vram_GetBankBaseCD(void);
extern int func_ov020_021aa700(int idx, int sub, char *out);
extern int func_ov020_021aa4a0(void *arg0, signed char *arg1);
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(void *p);
extern void Fill32(int value, void *dest, int size);
extern void func_02001d0c(state_t *p, int a, int b);
extern void func_02001d68(int arg);
extern void func_02001c98(unsigned int a, unsigned int b);
extern int func_02004fb8(int a, int b, int c, int d, int e);
extern void func_02001e40(void *p, int *out1, int *out2);
extern void func_02004fe8(void *a, int b, int c, int d, int e, int f);

void func_ov020_021aaeac(int idx) {
    char *state = data_ov020_021ae0a8;
    int size;
    /* Kept int, as func_02004fb8/func_02004fe8 take it: a char * local shifts every register. */
    int expanded;
    char *text;
    char *vram;
    int lines, height;

    vram = Vram_GetBankBaseCD();
    size = (func_ov020_021aa700(idx, 0, 0) + 4) & ~3;
    Fill32(0, text = Task_PostLocked(size, 4, 0), size);
    func_ov020_021aa700(idx, 0, text);
    size = (func_ov020_021aa4a0(0, (signed char *)text) + 4) & ~3;
    expanded = (int)Task_PostLocked(size, 4, 0);
    Fill32(0, (void *)expanded, size);
    func_ov020_021aa4a0((void *)expanded, (signed char *)text);
    func_02001d0c(&data_02102c90, 0x1b, 0x100);
    func_02001d68(data_02104f4c.mode);
    data_02102c90.flag = 0;
    data_02102c90.x = 1;
    data_02102c90.y = 1;
    func_02004fb8((int)&data_02102c90, expanded, 1, 1, 0xe);
    func_02001e40(&data_02102c90, &lines, &height);
    if (lines > 1) height += 0xe;
    *(int *)(state + 0x890) = (height + 7) >> 3;
    func_02001d0c(&data_02102c90, 0x1b, *(int *)(state + 0x890));
    func_02001d68(data_02104f4c.mode);
    func_02001c98(0xf, 1);
    data_02102c90.x = 0;
    data_02102c90.y = 0;
    func_02004fe8(&data_02102c90, expanded, (int)(vram + 0xaa0), 1, 1, 0xe);
    Task_InvokeLocked((void *)expanded);
    Task_InvokeLocked(text);
}
