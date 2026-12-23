typedef struct { char pad[0x64]; unsigned int flag; } Ctx;
typedef struct {
    Ctx *ctx;
    char pad4[0x308];
    void (*callback30c)(void);
    void (*callback310)(void);
    void (*callback314)(void);
    unsigned int field318;
    unsigned int flags;
    char pad320[0x14];
    unsigned int count;
} State;
/* One object, but the original only matches when it is declared as an array. */
extern State data_02103cc4[];
extern unsigned char data_027e0000[];
extern void func_020918f0(Ctx *ctx);

void func_02006508(void) {
    data_02103cc4->flags |= 1;
    data_02103cc4->count++;
    *(unsigned int *)((unsigned int)data_027e0000 + 0x3ff8) |= 1;
    if (data_02103cc4->callback314 != 0) data_02103cc4->callback314();
    if (data_02103cc4->callback310 != 0) data_02103cc4->callback310();
    if (data_02103cc4->callback30c != 0) data_02103cc4->callback30c();
    func_020918f0(data_02103cc4->ctx);
}
