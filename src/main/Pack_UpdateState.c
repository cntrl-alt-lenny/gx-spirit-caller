/* Step entry `player - 1` of a table of timers inside the saved state block. */
typedef unsigned char u8;
typedef unsigned int u32;
struct Timer { u8 state; u8 delay; u8 pad2[0x12]; u32 start; u8 pad18; u8 flag; u8 pad1a[2]; };
struct Save { char pad0[0x156c]; struct Timer timers[26]; };
extern struct Save gSave;
extern u32 SysWork_GetDay(void);
extern unsigned int SysWork_GetTime(void);
extern u32 PackShop_GetPacksOnSale(void);
extern void Pack_DrawRarities(int n);

void Pack_UpdateState(int player)
{
    int i;
    u32 mask;
    u32 now = SysWork_GetDay();
    SysWork_GetTime();
    mask = PackShop_GetPacksOnSale();
    if (player <= 0) return;
    i = player - 1;
    if (!(mask & (1 << i))) return;
    switch (gSave.timers[i].state) {
    case 0:
        gSave.timers[i].state = 4;
        gSave.timers[i].delay = 0x32;
        gSave.timers[i].start = now;
        Pack_DrawRarities(i + 1);
        if (i >= 4) gSave.timers[i].flag = 1;
        break;
    case 4:
        gSave.timers[i].state = 3;
        break;
    case 3:
        if (now - gSave.timers[i].start >= 0xe) gSave.timers[i].state = 2;
        if (now - gSave.timers[i].start >= 0x1c) gSave.timers[i].state = 1;
        break;
    case 2:
        if (now - gSave.timers[i].start >= 0x1c) gSave.timers[i].state = 1;
        break;
    }
}
