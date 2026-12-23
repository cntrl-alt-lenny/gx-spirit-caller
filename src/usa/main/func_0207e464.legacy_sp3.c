typedef struct { char pad[0xc]; unsigned short off,count; } Cont0207e7d8;
extern void *func_0207e6f0(Cont0207e7d8 *p, int key);
extern void func_0207e2ec(void *bank);
int func_0207e464(Cont0207e7d8 *container, void **out)
{
    char *block = func_0207e6f0(container, 0x41424e4b);
    if (!block) { *out=0; return 0; }
    func_0207e2ec(block+8);
    *out=block+8;
    return 1;
}
