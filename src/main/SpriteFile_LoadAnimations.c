/* SpriteFile_LoadAnimations: family 2 sibling (helper2 = func_0207e540). */
extern int SpriteFile_Load(int arg1);
extern int func_0207e540(int h, int arg0);
extern void Task_InvokeLocked(int h);

int SpriteFile_LoadAnimations(int arg0, int arg1) {
    int h = SpriteFile_Load(arg1);
    if (h != 0) {
        if (func_0207e540(h, arg0) != 0) return h;
        Task_InvokeLocked(h);
    }
    return 0;
}
