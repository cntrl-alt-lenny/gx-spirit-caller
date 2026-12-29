#include "../game/ov022_message_table.h"

/* The message in each language, as cells of game_over01: "GAME OVER" four times, then the Italian
 * "FINE PARTITA" and the Spanish "FIN DEL JUEGO". It is one table of six records, Message in
 * game/ov022_message.h. Because the length of the first one has a symbol of its own, the first
 * record is cut in two here. */

const short gOv022_Messages[MESSAGE_LETTERS] = {
    0, 1, 2, 3, SPACE, 4, 5, 6, 7, SPACE, SPACE, SPACE, SPACE,
};

const MessageTail gOv022_MessageLengths = {
    9,
    {
        {{0, 1, 2, 3, SPACE, 4, 5, 6, 7, SPACE, SPACE, SPACE, SPACE}, 9},
        {{0, 1, 2, 3, SPACE, 4, 5, 6, 7, SPACE, SPACE, SPACE, SPACE}, 9},
        {{0, 1, 2, 3, SPACE, 4, 5, 6, 7, SPACE, SPACE, SPACE, SPACE}, 9},
        {{8, 9, 10, 11, SPACE, 12, 13, 14, 15, 16, 17, 18, SPACE}, 12},
        {{19, 20, 21, SPACE, 22, 23, 24, SPACE, 25, 26, 27, 28, 29}, 13},
    },
};
