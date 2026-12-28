#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetIcon(int id);
extern int Ov002_HasResolveEffectHandler(Ov002Effect *effect);
int Ov002_CanResolveLink(Ov002Effect *card)
{
    int type;
    if (card->activationNegated) return 0;
    if (card->unk5) return 1;
    if (!Ov002_HasResolveEffectHandler(card)) return 0;
    if (card->effectNegated) {
        type = Card_GetIcon(card->id);
        switch (type) { case 2: case 3:
            if (card->category != 0 && card->id != 0x1909) return 0;
        break; default:
            switch ((int)card->id) {
            case 0xfee: case 0x1103: case 0x1231: case 0x1238:
            case 0x1243: case 0x13eb: case 0x13f0: case 0x1432:
            case 0x14b2: case 0x1514: case 0x166c: case 0x16a2:
            case 0x173f: case 0x17f6: case 0x180f: case 0x184b:
            case 0x18d3:
                if (card->category != 0) return 0;
                break;
            default: return 0;
            }
        }
    }
    type = Card_GetIcon(card->id);
    switch (type) { case 2: case 3: case 4:
        switch ((int)card->id) {
        case 0x1232: case 0x146f: case 0x150d: case 0x15ee: case 0x17af: case 0x19d8:
            break;
        default:
            if (card->category != 2) {
                if (card->copy != gOv002_Duel.players[card->player & 1].slots[card->slot].card.index * 2 + gOv002_Duel.players[card->player & 1].slots[card->slot].card.player) return 0;
            }
            break;
        }
    }
    return 1;
}
