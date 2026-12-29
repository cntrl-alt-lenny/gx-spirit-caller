#include "../game/ov002_chain.h"
#include "../game/ov002_events.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

extern const unsigned int gOv002_OjamaTokenIds[];

/* Summons three Ojama Tokens to the opponent's field. */
int Ov002_ResolveOjamaTrio(Ov002Effect *effect, Ov002Effect *context) {

    int allowed;
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_CanActivateEffect(effect, context) == 0) {
            return 0;
        }
        allowed = Ov002_IsSummonTypeAndAttributeAllowed(effect->player, OJAMA_TOKEN_1670);
        if (allowed == 0) {
            return 0;
        }
        Ov002_BeginEventGroup();
        EFFECTS.targetIndex = 0;
        return 0x7f;
    case 0x7f: {
        if ((u32)EFFECTS.targetIndex >= 3) {
            return 0x7e;
        }
        Ov002CardWord token = {0};
        token.id = gOv002_OjamaTokenIds[EFFECTS.targetIndex];
        Ov002_StartSpecialSummon(1 - effect->player, &token, 1, 1, (effect->id << 16) | 0x11);
        EFFECTS.targetIndex++;
        return 0x7f;
    }
    case 0x7e:
        Ov002_EndEventGroup();
    }
    return 0;
}
