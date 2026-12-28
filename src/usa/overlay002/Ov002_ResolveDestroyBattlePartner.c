#include "../game/ov002_chain.h"
#include "../game/ov002_battle.h"

extern char gOv002_BattleSides_CardCopy[]; /* packed of the first battle card */
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);

/* Event 22 names the copy of one battle card. Requests destruction of the other battle card, if
 * Ov002_FindCard finds it in a monster slot. */
int Ov002_ResolveDestroyBattlePartner(Ov002Effect *effect) {
    int result;
    int player;
    unsigned int slot;

    if (effect->event != EVENT_DESTROYED) {
        goto fail;
    }
    {
        int other;
        int row;
        int copy;
        if (BATTLE.sides[0].packed == ((DestructionEvent *)&effect->value)->copy) {
            other = 1;
        } else {
            other = 0;
        }
        row = other * (int)sizeof(Ov002BattleCard);
        copy = *(int *)(gOv002_BattleSides_CardCopy + row);
        result = Ov002_FindCard(copy);
    }
    player = result;
    {
        unsigned short u = (unsigned short)result;
        slot = (unsigned char)(u >> 8);
    }
    if (slot > LAST_MONSTER_SLOT) {
        goto fail;
    }
    Ov002_DestroySlot(effect, (unsigned char)player, slot);
fail:
    return 0;
}
