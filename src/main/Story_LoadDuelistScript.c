extern int func_0201ad90(void);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern void *Ov000_LoadScript(int chapter, int part, int duelist, int kind);

void *Story_LoadDuelistScript(int duelist, int mode) {
    int chapter;
    int part;
    func_0201ad90();
    chapter = Story_GetChapter();
    part = Story_GetPart();
    return Ov000_LoadScript(chapter, part, duelist, mode);
}
