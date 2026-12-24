#include <runtime/string.h>

typedef unsigned short u16;
typedef struct {
    unsigned int n0, n1, n2;
    u16 a0[0x50];
    u16 a1[0xf];
    u16 a2[0x1f];
} Out;
typedef struct {
    unsigned int pad0;
    unsigned int mode:3;
    unsigned int rest:29;
    char pad8[0xaf8];
    unsigned char saved;
} State;
extern State gSave;
extern Out data_02105a68;
extern char data_020c59c4[];
extern char data_02105a4d[];
extern int CardData_SetWork(int a0);
extern void CardData_Load(int arg0);
extern void GameText_Load(int unused0);
extern int Deck_Load(Out *out, int id);
extern char *GameText_Get(int id);
extern void Card_Give(int arg0, int arg1);
extern void GameText_Free(void);
extern void CardData_Free(void);
void Save_SetStarterDeck(void) {
    int buffer[15];
    unsigned int i;
    Out *out;
    CardData_SetWork((int)buffer);
    CardData_Load(gSave.mode);
    GameText_Load(gSave.mode);
    Deck_Load(&data_02105a68, (int)data_020c59c4);
    strcpy(data_02105a4d, GameText_Get(0x29));
    out = &data_02105a68;
    gSave.saved = gSave.mode;
    for (i = 0; i < out->n0; i++) {
        Card_Give(out->a0[i], 1);
    }
    GameText_Free();
    CardData_Free();
}

