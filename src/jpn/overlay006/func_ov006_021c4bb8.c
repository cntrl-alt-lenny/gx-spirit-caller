#include <nitro/g2.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef struct state_t state_t;
typedef struct state_02001d98_t state_02001d98_t;
extern void Text_InitArea(state_t *, int, int);
extern void Text_SetLanguage(int);
extern void Text_SetSpaceWidth(state_02001d98_t *, int);
extern void Text_Draw(int, char *, int, int, int, int);
extern int Text_GetWidthWithSpaces(char *, int, int);
extern unsigned int Recipe_GetNumberOfPerson(int);
extern int Duelist_GetPerson(int);
extern char *GameText_Get(int id);
extern int Ov006_HasRecipe(char *, int, int, int);
extern char *Ov006_GetRecipe(char *, int, int);
extern int Ov006_GetRecipeNumber(char *, int, int);
extern char gOv006_CardStore[];
extern char data_021058a9[];
extern char gOv006_FormatRecipeSource[];
extern struct Mode { int pad; unsigned int chan:3; } gSave;
typedef struct { int cursor, start, c, d; } Entry;
typedef struct {
    char pad0[0x10];
    char state[0x34];
    char pad44[0x20];
    int selection;
    char pad68[0x34];
    Entry entries[2];
} List;

int Ov006_DrawRecipeSource(List *self) {
    char *base = gOv006_CardStore;
    char *vram = (char *)G2S_GetBG3CharPtr() + 0x5440;
    char *p;
    enum { FIRST, SECOND } sel;
    int a, b, id, i, index, found;
    int x;
    char *s2;
    char *s1;
    char buf[64];

    MIi_CpuClearFast(0, vram, 0xc00);
    Text_InitArea((state_t *)self->state, 0x20, 0x12);
    sel = !self->selection ? FIRST : SECOND;
    if (sel != SECOND) return 1;

    a = self->entries[self->selection].start;
    b = self->entries[self->selection].cursor;
    if (!Ov006_HasRecipe(base, sel, a + b, 0)) return 1;
    p = Ov006_GetRecipe(base, sel, a + b);
    found = 0;
    id = Ov006_GetRecipeNumber(base, sel, a + b);
    for (i = 0; i < 0x60; i++) {
        int n = Recipe_GetNumberOfPerson(Duelist_GetPerson(i)) - 1;
        if (n >= 0 && n == id) { index = i; found = 1; break; }
    }
    if (found) {
        Text_SetLanguage((unsigned char)*p);
        Text_SetSpaceWidth((state_02001d98_t *)self->state, 5);
        s1 = GameText_Get(0x49c);
        if (index == 0) s2 = data_021058a9;
        else s2 = GameText_Get(index + 0x578);
        if (gSave.chan == 0) {
            OS_SPrintf(buf, gOv006_FormatRecipeSource, s1, s2);
            Text_Draw((int)self->state, buf, (int)vram, 6, 6, 12);
        } else {
            Text_Draw((int)self->state, s1, (int)vram, 6, 0, 12);
            x = 0xaa - Text_GetWidthWithSpaces(s2, 12, 5);
            if (x < 1) x = 1;
            Text_Draw((int)self->state, s2, (int)vram, x, 12, 12);
        }
        Text_SetSpaceWidth((state_02001d98_t *)self->state, -1);
    }
    return 1;
}
