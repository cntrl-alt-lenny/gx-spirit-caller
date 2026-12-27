#include "../game/ov002_effect_steps.h"

extern int Ov002_FindCard(unsigned int copy);
extern int Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_CanRemoveFromGrave(int, int);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);

int Ov002_ResolveRemoveGraveTargets(Ov002Effect *effect, int unusedPrevious) {
    int count, i;

    count = effect->unk7;
    if (count != 0) {
        for (i = count - 1; i >= 0; i--) {
            int location, area, player;
            location = Ov002_FindCard(Ov002_GetTargetCopy(effect, i));
            area = ((int)(u16)location >> 8) & 0xff;
            if (area == GRAVE) {
                player = location & 0xff;
                if (Ov002_CanRemoveFromGrave(effect->player, player) == 0) {
                    return 0;
                }
            }
        }
        func_ov002_021e2a4c();
        count = effect->unk7;
        for (i = count - 1; i >= 0; i--) {
            int location, area, player;
            location = Ov002_FindCard(Ov002_GetTargetCopy(effect, i));
            area = ((int)(u16)location >> 8) & 0xff;
            if (area == GRAVE) {
                u16 index = (u16)((u32)location >> 16);
                Ov002CardWord *card;
                int owner;
                player = location & 0xff;
                card = (Ov002CardWord *)Ov002_GetCardWord(player, area, index);
                owner = card->player;
                Ov002_QueueRemoveFromPlayByGraveCopy(owner, card, effect->player != owner);
            }
        }
        func_ov002_021e2b6c();
    }
    return 0;
}
