extern void func_0207e0dc(int a, int b, int c, int d, int e);
extern void func_0207dfc0(void);
extern int func_0207de30(void);
extern void *func_0207de38(int size);
extern void *data_02102014, *data_02102018;
extern unsigned short data_021a0800;
void func_0207e03c(unsigned int slots, int callbacks)
{
    if (slots <= 2) func_0207e0dc(4,3,2,0,1);
    else func_0207e0dc(4,3,0,2,1);
    data_021a0800 = slots;
    func_0207dfc0();
    if (callbacks) { data_02102014 = (void *)func_0207de38; data_02102018 = (void *)func_0207de30; }
}
