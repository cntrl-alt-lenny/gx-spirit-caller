#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_MeetsEquipRules(Ov002Effect *self, int player, int slot);

int Ov002_CanRetargetEquip(int player, int slot, int targetPlayer, int targetSlot) {
    int target;
    Ov002Effect effect;
    int *words;
    Ov002Slot *source;

    target = Ov002_GetEquippedSlot(player, slot);
    words = (int *)&effect;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    effect.id = Ov002_GetSlotCardId(player, slot);
    effect.player = (u16)player;
    effect.slot = (u16)slot;
    effect.category = 0;
    source = &SLOT(player, slot);
    effect.copy = (u16)(source->card.player + (source->card.index << 1));
    if (target != NO_LINK) {
        int kind = Ov002_GetSlotLinkKind(target & 0xff, (target >> 8) & 0xff, player, slot);
        switch (kind) {
        case 12:
        case 13:
            return 0;
        }
    }
    return Ov002_MeetsEquipRules(&effect, targetPlayer, targetSlot) == 1;
}
