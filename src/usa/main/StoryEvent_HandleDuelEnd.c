typedef struct State {
    void *result;
    int pad[2];
    unsigned int mode : 4;
    unsigned int rest : 28;
    unsigned int events;
    unsigned int flags : 8;
    unsigned int high : 24;
} Object;

extern char *GetSystemWork(void);
/* This caller passes kind in r0, forwarded to Duelist_GetPerson by Recipe_UnlockOfDuelist. */
extern int Recipe_UnlockOfDuelist(int kind);
extern void Mail_SendFromDuelist(int a0);
extern void func_02018dcc(int a0, int b);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern int Duelist_GetPerson(int x);
extern int Duelist_IsSpirit(int id);
extern void func_02019888(int a, unsigned int b);
extern void Duelist_GiveClosetItem(int id, int value);
extern int Duelist_ListClosetItems(int id, unsigned char *out);
extern unsigned int Duelist_GetMissingItems(int id);
extern void Spirit_Obtain(int x);
extern void StoryEvent_Prepare(char *self);
extern void Story_LoadResultScript(struct State *state);
extern void Duelist_GiveCard(Object *obj, int kind);
extern void *Ov000_LoadScript(int a, int b, int kind, int mode);

void StoryEvent_HandleDuelEnd(Object *obj) {
    unsigned int events, kind;
    int a, b;

    GetSystemWork();
    obj->mode = 7;
    StoryEvent_Prepare((char *)obj);
    events = obj->events;
    kind = obj->flags;
    if (events == 0) {
        if (Duelist_IsSpirit(kind)) {
            a = Story_GetChapter();
            b = Story_GetPart();
            obj->result = Ov000_LoadScript(a, b, kind, 2);
        } else {
            Story_LoadResultScript(obj);
        }
    } else if (events & 2) {
        unsigned char values[2];
        unsigned int mask = Duelist_GetMissingItems(kind);
        int choice, mode;

        Duelist_ListClosetItems(kind, values);
        choice = (mask & 1) ? 1 : 2;
        if (Duelist_GetPerson(kind) == 5) {
            mode = (choice & 1) ? 12 : 13;
        } else {
            mode = values[choice - 1] >= 16 ? 7 : 6;
        }
        Duelist_GiveClosetItem(kind, choice);
        a = Story_GetChapter();
        b = Story_GetPart();
        obj->result = Ov000_LoadScript(a, b, kind, mode);
    } else if (events & 4) {
        a = Story_GetChapter();
        b = Story_GetPart();
        obj->result = Ov000_LoadScript(a, b, kind, 8);
        func_02018dcc(kind, 1);
        Mail_SendFromDuelist(kind);
    } else if (events & 8) {
        Recipe_UnlockOfDuelist(kind);
        func_02019888(kind, 1);
        a = Story_GetChapter();
        b = Story_GetPart();
        obj->result = Ov000_LoadScript(a, b, kind, 9);
    } else if (events & 0x10) {
        Duelist_GiveCard(obj, kind);
    } else if (events & 0x20) {
        Spirit_Obtain(kind);
        a = Story_GetChapter();
        b = Story_GetPart();
        obj->result = Ov000_LoadScript(a, b, kind, 14);
    }
}
