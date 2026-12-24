extern char *GetSystemWork(void);
extern void func_02013a64(void);
/* This caller consumes the thunk return and passes fewer arguments than its C definition. */
extern int func_02018a2c();
extern void SysWork_SetNextScene(int value);
extern int Duelist_IsSpirit(int id);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void SysWork_SetDuelist(int value);
extern int Duelist_IsValid(int n);
extern int func_020196d8(void);
extern int Story_LoadGoHomeScript(void);
extern int Story_LoadGoToScript(int flags, int sub);
extern void StoryEvent_Prepare(char *self);
extern void func_0201bfb4(void);
extern void Story_StartChapterScript(void);
extern void StoryEvent_HandleDuelEnd(char *self);
/* The original caller passes an ID although the current C callee ignores it. */
extern void PlayerTitle_CheckSpirits(int id);
extern void PlayerTitle_CheckRecipes(void);
extern void PlayerTitle_CheckDuelists(int id);
extern void Mail_CheckThirtyDuels(int a);
extern void Ov000_RunScriptFile(char *data);
extern char data_020c5d90[];
extern char gSave[];
#define W(o) (*(unsigned int *)(s + o))
typedef struct { unsigned int id:8; unsigned int rest:24; } Id;
#define ID (((Id *)(s + 0x824))->id)
char *Story_PrepareScript(void) {
    char *s = GetSystemWork();
    int saved;
    W(0x8e8) &= ~0x80000;
    W(0x8e8) &= ~0x100000;
    switch (W(0x918)) {
    case 3:
        if (W(0x820) & 0x10000) Story_LoadGoToScript(0x10000, 1);
        W(0x814) = 0;
        W(0x918) = 0;
        W(0x820) = 0;
        break;
    case 4:
        if (W(0x820) & 0x8000) {
            Story_LoadGoToScript(0x8000, 1);
            W(0x918) = 0;
            W(0x820) = 0;
        } else if (W(0x820) & 0x20000) {
            Story_LoadGoToScript(0x20000, 1);
            W(0x918) = 3;
            W(0x820) = 0x10000;
        }
        W(0x814) = 0;
        break;
    case 1:
        if (*(int *)(gSave + 0x938) == 1) {
            W(0x918) = 2;
            W(0x814) = 1;
        } else {
            W(0x814) = 0;
            W(0x918) = 0;
            SysWork_SetDuelist(0);
        }
        W(0x810) = 0;
        break;
    case 2:
        saved = SysWork_GetDuelResult();
        PlayerTitle_CheckSpirits(ID);
        PlayerTitle_CheckDuelists(ID);
        PlayerTitle_CheckRecipes();
        Mail_CheckThirtyDuels(ID);
        StoryEvent_HandleDuelEnd(s + 0x810);
        W(0x814) = 0;
        W(0x918) = 0;
        W(0x820) = 0;
        if (Duelist_IsSpirit(ID)) W(0x8e8) |= 0x100000;
        else W(0x8e8) |= 0x80000;
        SysWork_SetDuelist(0);
        if (saved == 1 && func_020196d8()) SysWork_SetNextScene(7);
        break;
    default:
        func_02013a64();
        if (W(0x820) == 0 && W(0x818) == 0) StoryEvent_Prepare(s + 0x810);
        W(0x828) &= ~0x2000000;
        if (W(0x818) != 0) {
            Story_StartChapterScript();
            W(0x820) = 0;
            W(0x818) = 0;
            W(0x828) |= 0x2000000;
            SysWork_SetDuelist(0);
        } else {
            saved = func_02018a2c();
            if (Duelist_IsValid(saved) && SysWork_GetPlace() != 0x65) {
                func_0201bfb4();
            } else if (W(0x820) & 0x2000) {
                Story_LoadGoHomeScript();
                W(0x820) = 0;
            } else if (W(0x820) & 0x4000) {
                Story_LoadGoToScript(0x4000, 0);
                W(0x820) = 0;
            } else if (W(0x820) & 0x8000) {
                Story_LoadGoToScript(0x8000, 0);
            } else if (W(0x820) & 0x10000) {
                Story_LoadGoToScript(0x10000, 0);
            } else if (W(0x820) & 0x20000) {
                Story_LoadGoToScript(0x20000, 0);
            } else {
                W(0x820) = 0;
                W(0x818) = 0;
                Ov000_RunScriptFile(data_020c5d90);
            }
            if (Duelist_IsSpirit(saved)) W(0x8e8) |= 0x100000;
            else W(0x8e8) |= 0x80000;
            SysWork_SetDuelist(0);
        }
        W(0x81c) &= ~0xf;
        W(0x828) &= ~0x1000000;
        break;
    }
    return s + 0x810;
}

