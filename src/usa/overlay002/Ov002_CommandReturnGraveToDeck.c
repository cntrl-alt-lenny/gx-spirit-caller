#include "../game/ov002_command.h"

typedef union {
    struct {
        u16 player : 1;
        u16 kind : 5;
        u16 index : 8;
        u16 flag14 : 1;
        u16 flag15 : 1;
    } b;
    u16 raw;
} Location;

extern Ov002CardWord gOv002_MovingCard;
extern int Card_IsFusion(int id);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int player, int kind, int options, Ov002CardWord *card);
extern int Ov002_StartScreenCommand(int command, ...);

void Ov002_CommandReturnGraveToDeck(void) {
    Location source, dest;
    int player = COMMAND_PLAYER;

    if (COMMAND_QUEUE.step == 0) {
        if (DUEL.players[player & 1].graveCount != 0) {
            Ov002_CopyCardWord(&gOv002_MovingCard,
                    Ov002_GetCardWord(player, GRAVE, DUEL.players[player & 1].graveCount - 1));
            source.b.player = (u16)player;
            source.b.kind = GRAVE;
            source.b.index = (u16)(DUEL.players[player & 1].graveCount - 1);
            source.b.flag15 = 0;
            source.b.flag14 = 1;
            dest.b.player = (u16)player;
            dest.b.kind = (u16)(Card_IsFusion(COMMAND_QUEUE.card.id) ? 12 : 13);
            dest.b.index = 0;
            dest.b.flag15 = 0;
            dest.b.flag14 = 0;
            Ov002_RemoveCardAt(player, GRAVE, DUEL.players[player & 1].graveCount - 1);
            Ov002_PlaceCardAt(dest.b.player, dest.b.kind, dest.b.index, &gOv002_MovingCard);
            Ov002_StartScreenCommand(24, (u16)COPY(COMMAND_QUEUE.card), source.raw, dest.raw);
        } else {
            COMMAND_QUEUE.active = 0;
        }
    }
}
