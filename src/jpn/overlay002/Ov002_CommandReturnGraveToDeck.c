#include "../game/ov002_card_word.h"
#include "../game/ov002_view.h"
#include "../game/ov002_command.h"
#include "../game/ov002_queue_moves.h"

extern int Card_IsFusion(int id);
#include "../game/ov002_screen_command.h"

void Ov002_CommandReturnGraveToDeck(void) {
    Ov002Selection source, dest;
    int player = COMMAND_PLAYER;

    if (COMMAND_QUEUE.step == 0) {
        if (DUEL.players[player & 1].graveCount != 0) {
            Ov002_CopyCardWord(&gOv002_MovingCard,
                    Ov002_GetCardWord(player, GRAVE, DUEL.players[player & 1].graveCount - 1));
            source.location.player = (u16)player;
            source.location.area = GRAVE;
            source.location.index = (u16)(DUEL.players[player & 1].graveCount - 1);
            source.location.battlePosition = 0;
            source.location.faceUp = 1;
            dest.location.player = (u16)player;
            dest.location.area = (u16)(Card_IsFusion(COMMAND_QUEUE.card.id) ? 12 : 13);
            dest.location.index = 0;
            dest.location.battlePosition = 0;
            dest.location.faceUp = 0;
            Ov002_RemoveCardAt(player, GRAVE, DUEL.players[player & 1].graveCount - 1);
            Ov002_PlaceCardAt(dest.location.player, dest.location.area, dest.location.index, &gOv002_MovingCard);
            Ov002_StartScreenCommand(24, (u16)COPY(COMMAND_QUEUE.card), source.raw, dest.raw);
        } else {
            COMMAND_QUEUE.active = 0;
        }
    }
}
