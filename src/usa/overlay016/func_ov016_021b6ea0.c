#include <nitro/mi.h>
#include <nitro/g2.h>

typedef struct { int a, b, count, value; } Input;
typedef struct { int state, b, count, value, selection; int pad[4]; int previous; } Menu;
typedef struct { char data[0x54]; } Entry;
typedef struct { int idx, f4; char pad[0x3c]; Entry entries[60]; } Table;
extern Table gOv016_SceneState;
extern Entry gOv016_Friends[];
extern char data_ov016_021ba5e0[];
extern char gOv016_NameBuffer[];
extern char gOv016_TextBuffer[];
typedef union { int words[128]; short halves[256]; } Display;
extern Display gOv016_FriendInfo;
extern Display data_ov016_021bb264;
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int a0, int r1, int r2, int r3);
extern void func_02094688(void *src, void *dst, int size);
extern void Ov016_DrawRosterRow(void *a0, void *a1, int a2, char *a3, char *a4);
extern int Ov016_SetScrollBar(Input *arg);

void Ov016_EraseFriend(Menu *arg) {
    Table *table = &gOv016_SceneState;
    Entry *p;
    int i;
    i = arg->value + arg->selection;
    p = &gOv016_Friends[i];
    *(int *)(data_ov016_021ba5e0 + 0x3f4) = 1;
    for (; i < arg->count; i++, p++) {
        if (i == arg->count - 1) MI_CpuFill8(p, 0, 0x54);
        else func_02094688(p + 1, p, 0x54);
    }
    if (--arg->count == 0) {
        unsigned v = (*(volatile unsigned *)0x04001000 & 0x1f00) >> 8;
        *(volatile unsigned *)0x04001000 = (*(volatile unsigned *)0x04001000 & ~0x1f00) | ((v & ~0x10) << 8);
        Sound_PlayEffect(0x42, -1, 0, 1);
        arg->state = 2;
    } else {
        int n;
        arg->selection = 0;
        arg->value = 0;
        Ov016_SetScrollBar((Input *)arg);
        n = arg->count;
        if (n > 6) {
            p = table->entries;
            for (i = 0; i < (arg->count > 6 ? 6 : arg->count) + 1; p++, i++)
                Ov016_DrawRosterRow(arg, p, i, gOv016_TextBuffer, gOv016_NameBuffer);
        } else {
            if (n < 6)
                MIi_CpuClearFast(0, (char *)G2S_GetBG2ScrPtr() + ((n * 3 + 1) << 6), 0xc0);
            p = table->entries;
            for (i = 0; i < (arg->count > 6 ? 6 : arg->count); p++, i++)
                Ov016_DrawRosterRow(arg, p, i, gOv016_TextBuffer, gOv016_NameBuffer);
        }
        gOv016_FriendInfo.words[119] = arg->value + arg->selection;
        data_ov016_021bb264.halves[108] = 1;
        gOv016_FriendInfo.words[120] = -128;
        gOv016_FriendInfo.words[122] = -184;
    }
    arg->previous = arg->selection;
}
