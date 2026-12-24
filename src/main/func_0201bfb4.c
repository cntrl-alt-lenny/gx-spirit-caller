typedef unsigned long long u64;
typedef struct { u64 state; u64 multiplier; u64 increment; } RandomState;
typedef struct {
    void *result;
    char pad[0x14];
    unsigned int value : 16;
    unsigned int flags : 16;
} Object;
typedef struct { unsigned int id : 8; unsigned int rest : 24; } Id;
extern RandomState data_02102c64;
extern char gSave[];
extern char *GetSystemWork(void);
/* This caller uses the ID returned through the thunk from SysWork_GetDuelist. */
extern int func_02018a2c(void *p);
extern void *Duelist_GetState(int x);
extern int Duelist_IsFirstMeeting(int p0);
extern void Duelist_SetMet(int a0, int v);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern int Duelist_IsSpirit(int id);
extern void SysWork_SetDuelist(int value);
extern int Spirit_GetEffect(int a);
extern void func_0201a3a0(void);
extern void *Story_LoadDuelistScript(int a, int b);
extern void Duelist_GiveCard(Object *obj, int kind);
extern int Ov000_HasScript(int a, int b, int id, int kind);

#define W(o) (*(unsigned int *)(s + (o)))
#define ID (((Id *)(s + 0x824))->id)

static inline unsigned int roll(void) {
    data_02102c64.state = data_02102c64.multiplier * data_02102c64.state + data_02102c64.increment;
    return (unsigned int)(((u64)(unsigned int)(data_02102c64.state >> 32) * 101) >> 32);
}

void func_0201bfb4(void) {
    char *s = GetSystemWork();
    int id = func_02018a2c(s);
    int active = 0;
    int kind;

    if (W(0x820) & 0x10) {
        Duelist_GiveCard((Object *)(s + 0x810), id);
        Duelist_SetMet(id, 1);
        func_0201a3a0();
    } else {
        if (W(0x820) & 0x80) {
            kind = 0;
        } else {
            kind = 1;
            active = 1;
        }
        if (Duelist_IsFirstMeeting(id) && !(W(0x820) & 0x200) && !Duelist_IsSpirit(id)) {
            int a = Story_GetChapter();
            int b = Story_GetPart();
            if (Ov000_HasScript(a, b, id, 5))
                kind = 5;
        }
        Duelist_SetMet(id, 1);
        ((Object *)(s + 0x810))->result = Story_LoadDuelistScript(id, kind);
    }
    if (active) {
        int chance = Spirit_GetEffect(4);
        W(0x918) = 2;
        if (W(0x820) & 0x200) {
            *(int *)(gSave + 0x938) = 0;
            W(0x814) = 1;
        } else if (chance && roll() < chance) {
            *(int *)(gSave + 0x938) = 1;
            W(0x918) = 1;
            *(unsigned int *)((char *)Duelist_GetState(id) + 8) &= ~0x100;
        } else {
            *(int *)(gSave + 0x938) = 0;
            W(0x814) = 1;
        }
        ID = id;
        W(0x82c) &= ~0x1f0000;
    } else {
        W(0x820) = 0;
        W(0x814) = 0;
        W(0x918) = 0;
        ID = 0;
        SysWork_SetDuelist(0);
    }
}
