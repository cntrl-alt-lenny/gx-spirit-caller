#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

typedef struct { u16 id; u16 bit0:1; u16 padbits:13; u16 bit14:1; u16 bit15:1; u16 pad[2]; u16 value; } Obj;
struct Global { char pad[0x5a8]; int state; };
struct Card { u32 id:13; u32 bit13:1; u32 pad:8; u32 slot:8; u32 rest:2; };
extern struct Global gOv002_Chain;


extern int gOv002_PlayerTypes[];

extern void Ov002_ShowPrompt(int player,int text);
extern void Ov002_QueueSetHandOpen(int player,int open);
extern void Ov002_StartLocalSelection(int kind);
extern void Ov002_RequestCardPrompt(int player,int effectId);
extern int Ov002_GetNormalSummonOrSetMaskByMode(int player,int copy,int mode,int option);
extern int Ov002_StartSelectedSummon(int normalOrSet,int special,int options);
extern void Ov002_AiChooseHandSummonOrSet(int player);
int Ov002_ResolveMausoleumOfTheEmperor(Obj *p) {

    struct Card *card;
    int offset;
    int side = p->bit0 ^ p->bit14;
    switch(gOv002_Chain.state) {
    case 0x80: {
        u32 i;



        if (p->value == 0) return 0;
        offset = side & 1;
        i = 0;
        if (i < gOv002_Duel.players[offset].handCount) {


            do {
                if (Ov002_GetNormalSummonOrSetMaskByMode(side, gOv002_Duel.players[side & 1].hand[i].player + (gOv002_Duel.players[side & 1].hand[i].index << 1), 1, p->value)) {
                    Ov002_ShowPrompt(side,0x27);
                    return 0x7f;
                }
                i++;

            } while (i < gOv002_Duel.players[side & 1].handCount);
        }
        Ov002_QueueSetHandOpen(side,1);
        return 0x78;
    }
    case 0x7f:
        gOv002_Selection.option = p->value;
        if (gOv002_PlayerTypes[side] == 1) Ov002_AiChooseHandSummonOrSet(side);
        else Ov002_StartLocalSelection(6);
        return 0x7e;
    case 0x7e:
        if (gOv002_Duel.selectionDone == 0) return 0x80;
        if (gOv002_Duel.selectedAction != 4 && gOv002_Duel.selectedAction != 6) return 0x7f;
        Ov002_StartSelectedSummon(gOv002_Duel.selectedAction == 4 ? 1 : 0,0,p->value+1);
        return 0x7d;
    case 0x7d:
        return gOv002_Selection.flag3 ? 0x7f : 0;
    case 0x78:
        Ov002_RequestCardPrompt(1-side,p->id);
        return 0x77;
    case 0x77:
        Ov002_QueueSetHandOpen(side,0);
        return 0;
    }
    return 0;
}
