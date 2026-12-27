#include "game/ov002_effect_steps.h"
#include "game/ov002_ai_event.h"

extern void func_ov002_021d8904(int player, int area, int copy);
extern int func_ov002_021de598(void *, int bit9, int);

int Ov002_ResolveNegateAndDestroySummon(Ov002Effect *effect) {
    Ov002AiEventDetail *details = (Ov002AiEventDetail *)&effect->value;
    char *base = ((char *)&DUEL) + (details->player & 1) * 0x868;
    int idx = details->slot;
    int id = ((Ov002CardWord *)(base + idx * (int)sizeof(Ov002Slot) + 0x30))->id;

    if (id == 0) {
        goto done;
    }
    func_ov002_021d8904(details->player, details->slot, details->copy);
    func_ov002_021de598(effect, details->player, details->slot);
done:
    return 0;
}
