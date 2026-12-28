#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

typedef struct {
    u32 copy : 9;
} EventCopy;

extern char gOv002_BattleSides_CardCopy[]; /* sides[0].packed of the battle */

extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Card_GetAttack(int id);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);

/* After a destruction: the other player takes damage equal to the ATK of the battle card that is
 * not the one in the event value, its current ATK in a monster slot and else its printed ATK. */
int Ov002_ResolveDealRecordedAttackDamage(Ov002Effect *effect) {
    int location;
    int copy;

    if (effect->event == EVENT_DESTROYED) {
        {
            int side;
            if (BATTLE.sides[0].packed == ((EventCopy *)&effect->value)->copy) {
                side = 1;
            } else {
                side = 0;
            }
            copy = *(int *)(gOv002_BattleSides_CardCopy + side * sizeof(Ov002BattleCard));
            location = Ov002_FindCard(copy);
        }
        {
            u16 halfLocation = (u16)location;
            u32 slot = (u8)(halfLocation >> 8);
            int attack;

            if (slot <= LAST_MONSTER_SLOT) {
                attack = Ov002_GetSlotAttack((u8)location, slot);
            } else {
                Ov002CardRecord *record = &DUEL.records[copy];
                attack = Card_GetAttack(record->id);
            }
            Ov002_DealEffectDamage(effect, 1 - effect->player, attack);
        }
    }
    return 0;
}
