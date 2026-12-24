extern int func_0201ad90(void);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern void *Ov000_LoadScript(int, int, int, int);

void *Story_LoadDuelistScript(int a, int b) {
    int x;
    int y;
    func_0201ad90();
    x = Story_GetChapter();
    y = Story_GetPart();
    return Ov000_LoadScript(x, y, a, b);
}
