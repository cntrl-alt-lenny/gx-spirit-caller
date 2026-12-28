#include "../game/ov002_ai_event.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_battle.h"
#include "game/ov002_decision_cards.h"

extern u32 Ov002_FindCard(u32 copy);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern unsigned int Card_GetLevel(int id);

int Ov002_AiRepliesWithTimeMachine(Ov002Effect *effect) {
    u32 i;

    for (i = 0; i < EFFECTS.eventCount; i++) {
        if (EFFECTS.events[i] == EVENT_DESTROYED) {
            u32 location = Ov002_FindCard(gOv002_Chain_EventDetails[i].copy);
            if (location != 0x1000) {
                Ov002CardWord *card = Ov002_GetCardWord((u8)location, (u8)((u16)location >> 8),
                        (u16)(location >> 16));
                u32 player = gOv002_Chain_EventDetails[i].player;
                if (player == effect->player) {
                    if ((int)Card_GetLevel(card->id) > 4) {
                        return 1;
                    }
                }
                switch (card->id) {
                case SANGAN:
                case WITCH_OF_THE_BLACK_FOREST:
                    if (card->player == effect->player) {
                        return 1;
                    }
                    break;
                }
            }
        }
    }
    return 0;
}
