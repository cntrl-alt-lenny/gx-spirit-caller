extern char *GetSystemWork(void);
extern int func_020189f8(void *p);
extern int StoryEvent_GetTrigger(char *obj);
extern void func_02018694(char *obj);
extern int func_0201b7ec(char *obj);
extern int StoryEvent_CheckGoHome(char *obj);
extern int StoryEvent_CheckGoToSchool(char *obj);

typedef struct {
    unsigned int lo8 : 8;
    unsigned int byteA : 8;
    unsigned int fieldB : 5;
    unsigned int rest : 11;
} Flags1c;

void StoryEvent_Prepare(char *self) {
    Flags1c *f;
    int a, b, c;

    func_020189f8(GetSystemWork());
    (void)StoryEvent_GetTrigger(self);

    *(int *)(self + 0x10) = 0;
    *(int *)(self + 0x8) = 0;
    *(int *)self = 0;

    f = (Flags1c *)(self + 0x1c);
    f->byteA = 0xff;
    f->fieldB = 0x1f;

    func_02018694(self);

    if (*(int *)(self + 0x8) != 0) return;

    a = func_0201b7ec(self);
    b = StoryEvent_CheckGoHome(self);
    a |= b;
    c = StoryEvent_CheckGoToSchool(self);
    if ((a | c) == 0) {
        *(unsigned int *)(self + 0x18) |= 0x1000000;
    }
}
