/* The ID at offset 10 chooses the target test. Other IDs use Ov002_FitsSlotTributeByStats. */

struct self_t021efd38 { char _pad[10]; unsigned short fA; };

extern int Ov002_FitsSlotDestroyMonsterTarget(struct self_t021efd38 *effect, int player,
        int targetSlot);
extern int Ov002_FitsSlotDestroyOtherSpellTrap(struct self_t021efd38 *effect, int player, int slot);
extern int Ov002_FitsSlotTributeByStats(struct self_t021efd38 *effect, int player, int slot);

void Ov002_FitsSlotTributeOrDestroyByTributeId(struct self_t021efd38 *self, int player, int idx) {
    switch (self->fA) {
    case 0x1706:
        Ov002_FitsSlotDestroyMonsterTarget(self, player, idx);
        return;
    case 0x1709:
        Ov002_FitsSlotDestroyOtherSpellTrap(self, player, idx);
        return;
    default:
        Ov002_FitsSlotTributeByStats(self, player, idx);
        return;
    }
}
