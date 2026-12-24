extern char *GetSystemWork(void);
extern int func_02018a2c(void *p);
extern int StoryEvent_GetTrigger(char *obj);
extern void func_020186c8(char *obj);
extern int func_0201b82c(char *obj);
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

    func_02018a2c(GetSystemWork());
    (void)StoryEvent_GetTrigger(self);

    *(int *)(self + 0x10) = 0;
    *(int *)(self + 0x8) = 0;
    *(int *)self = 0;

    f = (Flags1c *)(self + 0x1c);
    f->byteA = 0xff;
    f->fieldB = 0x1f;

    func_020186c8(self);

    if (*(int *)(self + 0x8) != 0) return;

    a = func_0201b82c(self);
    b = StoryEvent_CheckGoHome(self);
    a |= b;
    c = StoryEvent_CheckGoToSchool(self);
    if ((a | c) == 0) {
        *(unsigned int *)(self + 0x18) |= 0x1000000;
    }
}
