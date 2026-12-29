#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern char gOv002_BattleSides_CardCopy[];
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter, unsigned short value);

/* The opposing monster must still be the face-up copy that battled. */
int Ov002_ResolveRocketWarrior(Ov002Effect *effect) {
    int other = BATTLE.other;
    int offset = (other & 1) * (int)sizeof(Ov002Player);
    int player = BATTLE.player;
    int slot = BATTLE.otherSlot;
    char *row = (char *)&DUEL + offset;
    Ov002CardWord *card = (Ov002CardWord *)(row + 0x30 + slot * sizeof(Ov002Slot));

    if (BATTLE.sides[1 - player].packed ==
            card->index * 2 + card->player) {
        /* The faceUp load needs the precomputed player offset to match. */
        if (*(u16 *)(gOv002_Duel_SlotActive + offset + slot * sizeof(Ov002Slot)) != 0) {
            Ov002_QueueAddSlotEffect(other, slot, effect->id, 2, 0);
        }
    }
    return 0;
}
