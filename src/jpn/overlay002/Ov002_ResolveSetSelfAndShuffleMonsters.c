#include "../game/ov002_effect.h"

typedef struct {
    char pad[0x5a8];
    u32 mode;
} Data;

extern Data gOv002_Chain;
extern void Ov002_TrySetFaceDownDefence(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueShuffleMonsterSlots(u32 player, u32 mask);

u32 Ov002_ResolveSetSelfAndShuffleMonsters(Ov002Effect *effect)
{
    switch (gOv002_Chain.mode) {
    case 0x80:
        Ov002_TrySetFaceDownDefence(effect, effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        Ov002_QueueShuffleMonsterSlots(effect->player, 0x1f);
        return 0;
    }
    return 0;
}
