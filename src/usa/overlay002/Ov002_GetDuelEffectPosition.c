#include "../game/ov002_animation.h"
#include "../game/ov002_turn.h"
#include <nitro/mi.h>

enum { AREAS = 16, FULL_PILE = 40, FULL_PILE_HEIGHT = 20 };

/* Positions of the areas for the local player: x, y and z of each. */
extern short gOv002_DuelEffectAreaPositions[][3], gOv002_EffectAreaPosition_Y[][3], gOv002_EffectAreaPositions_Z[][3];
extern Ov002BoardView gOv002_BoardView;
/* A label 0x500 bytes into gOv002_BoardView; the original reads the board's cursor through it. */
extern struct { char pad0[0x90]; Ov002Selection cursor; } data_ov002_022d1830;
extern Ov002HandView gOv002_HandViews[];

/* Keep the base before the area check to preserve the original load order. */
static inline Ov002PileView *GetPile(Ov002BoardEntries *board, int player, int area) {
    char *base = (char *)board;

    if (area >= EXTRA_DECK) {
        base = (char *)&((Ov002BoardEntries *)base)->piles[player][area - EXTRA_DECK];
    } else {
        base = 0;
    }
    return (Ov002PileView *)base;
}

/* Where an effect plays for a card. In a hand the positions beside the cursor's card move
 * apart while that card's entry in visible is set. On a pile the position rises with the number of
 * cards. The other player's side is mirrored. */
int Ov002_GetDuelEffectPosition(Ov002Animation *effects, int player, int area, int index,
        Ov002EffectPoint *out) {
    Ov002EffectPoint position;
    Ov002Selection cursor;

    if (area < 0 || area >= AREAS) {
        /* The original uses the tick label as a base. The area table starts 0x80
         * bytes later and HAND is row 11, another 0x42 bytes into that table. */
        typedef struct { char pad[0x80 + HAND * 6]; short x, y, z; } HandPositionView;

        position.x = ((HandPositionView *)gOv002_AttackSoundTicksAtStart)->x;
        position.y = ((HandPositionView *)gOv002_AttackSoundTicksAtStart)->y;
        position.z = ((HandPositionView *)gOv002_AttackSoundTicksAtStart)->z;
        Copy32(&position, out, sizeof(position));
        return 1;
    }
    position.x = gOv002_DuelEffectAreaPositions[area][0];
    position.y = gOv002_EffectAreaPosition_Y[area][0];
    position.z = gOv002_EffectAreaPositions_Z[area][0];
    if (area == HAND) {
        Ov002HandView *hand = &gOv002_HandViews[player];
        int count = hand->count;

        cursor.raw = data_ov002_022d1830.cursor.raw;
        if (count >= HAND_WINDOW) {
            count = HAND_WINDOW;
        }
        index -= hand->first;
        if (count > 0) {
            position.x += (2 * index - (count - 1)) * 30;
        }
        if (cursor.location.area == HAND && cursor.location.player == player) {
            cursor.location.index -= hand->first;
            if (effects->visible[cursor.location.index % 3] != 0) {
                if (index < cursor.location.index) {
                    position.x -= 8;
                } else if (index > cursor.location.index) {
                    position.x += 8;
                }
            }
        }
    } else if ((unsigned)(area - EXTRA_DECK) <= REMOVED - EXTRA_DECK) {
        Ov002PileView *pile;
        int count;

        pile = GetPile(&gOv002_BoardView.entries, player, area);
        count = pile->count;
        if (count > FULL_PILE) {
            count = FULL_PILE;
        }
        position.y += count * FULL_PILE_HEIGHT / FULL_PILE;
    }
    if (player == (DUEL_INFO.localPlayer ^ 1)) {
        position.x = -position.x;
        position.z = -position.z;
    }
    Copy32(&position, out, sizeof(position));
    return 1;
}
