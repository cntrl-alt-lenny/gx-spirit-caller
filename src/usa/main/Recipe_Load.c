#include <nitro/mi.h>
#include <runtime/string.h>

typedef struct {
    char _pad_00[0x14];
    unsigned int lowbits : 3;
} Struct02104f3c;

extern Struct02104f3c gSaveState;
extern void func_02008bf4(void);
extern int Save_ReadRecipe(int a1, void *a2);
extern int Recipe_GetDeckName(int i);
extern unsigned short Recipe_GetDeckFile(int i);
extern int Deck_Load(void *p, int v);

int Recipe_Load(int mode, int a1, char *a2) {
    func_02008bf4();
    switch (mode) {
    case 0:
        return Save_ReadRecipe(a1, a2);
    case 1:
        MI_CpuFill8(a2, 0, 0x124);
        *a2 = gSaveState.lowbits;
        strcpy(a2 + 1, Recipe_GetDeckName(a1 + 1));
        return Deck_Load(a2 + 0x1c, Recipe_GetDeckFile(a1 + 1));
    default:
        return 0;
    }
}
