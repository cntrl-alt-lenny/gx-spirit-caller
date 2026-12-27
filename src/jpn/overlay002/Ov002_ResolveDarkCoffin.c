typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u16 value;
    u16 player : 1;
    u16 rest : 15;
} Arg;
extern u32 data_ov002_022ce1a8[];
extern char data_ov002_022cf098[];
extern u16 data_ov002_022d0d8c[];
extern int Ov002_CountMonsters(int arg0);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern const char *Ov002_GetEffectOptionMessage(int id, int index);
extern void Ov002_ShowOpponentSelection(int player, const char *selection);
extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);
extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
extern int Ov002_DestroySlot(int arg0, int arg1, int arg2);

int Ov002_ResolveDarkCoffin(Arg *p) {
    switch (*(u32 *)((char *)data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (*(int *)(data_ov002_022cf098 + ((1 - p->player) & 1) * 0x868) != 0 || Ov002_CountMonsters(1 - p->player) != 0) {
            Ov002_RequestCardPrompt(1 - p->player, p->value);
            return 0x7f;
        }
        return 0;
    case 0x7f:
        Ov002_ShowOpponentSelection(p->player, Ov002_GetEffectOptionMessage(p->value, *(u16 *)((char *)data_ov002_022d0d8c + 0xb0)));
        return 0x7e;
    case 0x7e:
        switch (*(u16 *)((char *)data_ov002_022d0d8c + 0xb0)) {
        case 0:
            Ov002_RequestRandomDiscard(1 - p->player, 1, 1);
            return 0;
        case 1:
            Ov002_RequestChooseEffectTarget(1 - p->player, p->value, 0);
            break;
        }
        return 0x7d;
    case 0x7d: {
        int n = *(u16 *)((char *)data_ov002_022d0d8c + 0xb0);
        Ov002_DestroySlot((int)p, n & 0xff, (n >> 8) & 0xff);
        return 0;
    }
    }
    return 0;
}
