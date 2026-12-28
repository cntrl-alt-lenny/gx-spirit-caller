#include "../game/ov022_core.h"

/* The width in pixels of each cell of game_over01: the letters of "GAME OVER", "FINE PARTITA" and
 * "FIN DEL JUEGO", in that order and without the spaces. */
const u16 gOv022_LetterWidths[30] = {
    22, 22, 28, 18, 22, 22, 16, 22, 18, 10,
    22, 20, 18, 20, 22, 22, 8, 22, 12, 16,
    10, 22, 24, 20, 12, 18, 18, 22, 16, 28,
};
