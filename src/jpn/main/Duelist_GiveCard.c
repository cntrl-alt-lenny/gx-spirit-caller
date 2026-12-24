extern char *GetSystemWork(void);
extern int Duelist_PickCard(int);
extern void Card_GiveWithData(void *, void *);
extern int Duelist_IsFirstMeeting(int);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern void *Ov000_LoadScript(int, int, int, int);
typedef struct {
    void *result;
    char pad[0x14];
    unsigned int value : 16;
    unsigned int flags : 16;
} Object;
void Duelist_GiveCard(Object *obj, int kind) {
    int extra;
    int a;
    int b;
    GetSystemWork();
    obj->value = Duelist_PickCard(kind);
    Card_GiveWithData(obj->value, 1);
    if (kind != 0x2f) extra = 0;
    else extra = Duelist_IsFirstMeeting(kind);
    a = Story_GetChapter();
    b = Story_GetPart();
    obj->result = Ov000_LoadScript(a, b, kind, extra + 10);
}
