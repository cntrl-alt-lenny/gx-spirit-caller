typedef unsigned long long u64;
extern char *GetSystemWork(void);
extern int SysWork_GetPartOfDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
extern unsigned int Save_GetSchoolLevel(void);
extern int SysWork_GetPlace(void);
extern void MapPlace_Open(int arg);
extern void SysWork_SetMusic(unsigned int value);
extern void CardData_Load(int arg0);
extern void Spirit_Obtain(int value);
extern void CardData_Free(void);
extern void SysWork_MarkStoryDay(void);
extern void SysWork_ClearMusic(void);
extern void Mail_SendSpecial(int a0);
struct Rng { u64 state, mult, add; };
extern struct Rng data_02102c64;
struct Table { unsigned char a[3]; };
extern struct Table data_020b599c;
extern char gSave[];
struct Mode { unsigned int b:3; };
struct Bit0 { unsigned int b:1; };
struct Bit1 { unsigned int pad:1; unsigned int b:1; };
void func_02014478(int *o) {
    char *sw = GetSystemWork();
    if (((struct Bit0 *)(sw + 0x8d8))->b == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 1:
        if (SysWork_GetPartOfDay() != 2) return;
        if (StoryEvent_GetTrigger(o) != 8) return;
        if ((int)Save_GetSchoolLevel() < 6) return;
        o[2] = 0x70100;
        *(unsigned int *)(sw + 0x900) |= 0x1000000;
        MapPlace_Open(13);
        SysWork_SetMusic(19);
        return;
    case 2:
        if (SysWork_GetPlace() != 0x72) return;
        if (((struct Bit1 *)(sw + 0x8e0))->b == 0) {
            struct Table table = data_020b599c;
            unsigned int value;
            unsigned int mode;
            data_02102c64.state = data_02102c64.mult * data_02102c64.state + data_02102c64.add;
            mode = ((struct Mode *)(gSave + 4))->b;
            value = table.a[(u64)(unsigned int)(data_02102c64.state >> 32) * 3 >> 32];
            CardData_Load(mode);
            Spirit_Obtain(value);
            CardData_Free();
            *(unsigned int *)(sw + 0x8e8) = (*(unsigned int *)(sw + 0x8e8) & ~0xff) | value;
        }
        o[2] = 0x70200;
        SysWork_MarkStoryDay();
        *(unsigned int *)(sw + 0x900) &= ~0x1000000;
        SysWork_ClearMusic();
        return;
    case 3:
        if (StoryEvent_GetTrigger(o) != 4) return;
        o[2] = 0x70300;
        SysWork_MarkStoryDay();
        if (((struct Bit1 *)(sw + 0x8e0))->b != 0) return;
        Mail_SendSpecial(3);
        return;
    }
}






