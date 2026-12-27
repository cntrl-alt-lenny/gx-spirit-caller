#include "../game/ov002_board.h"
#include "../game/ov002_field.h"
#include <nitro/mi.h>

typedef struct { int x, y, z; } Vec;
extern struct { char pad[0xc2]; short x, y, z; } data_ov002_022ccae8;
extern short data_ov002_022ccb68[][3], data_ov002_022ccb6a[][3], data_ov002_022ccb6c[][3];
extern char data_ov002_022d1710[];
extern char data_ov002_022d1830[];
extern Ov002BoardEntries data_ov002_022d1330;
extern int data_ov002_022cd65c[];
/* Keep the base before the area check to preserve the original load order. */
static inline Ov002PileView *getPile(Ov002BoardEntries *board, int player, int area) {
    char *base = (char *)board;

    if (area >= EXTRA_DECK) {
        base = base + 0x280 + player * 0xb0 + (area - EXTRA_DECK) * 0x2c;
    } else {
        base = 0;
    }
    return (Ov002PileView *)base;
}

int Ov002_GetDuelEffectPosition(char *effects,int player,int area,int index,void *out) {
    Vec position;
    Ov002BoardLocation cursor;

    if (area < 0 || area >= 16) {
        position.x = data_ov002_022ccae8.x;
        position.y = data_ov002_022ccae8.y;
        position.z = data_ov002_022ccae8.z;
        Copy32(&position, out, sizeof(position));
        return 1;
    }
    position.x = data_ov002_022ccb68[area][0];
    position.y = data_ov002_022ccb6a[area][0];
    position.z = data_ov002_022ccb6c[area][0];
    if (area == HAND) {
        Ov002HandView *hand = (Ov002HandView *)(data_ov002_022d1710 + player * 0xcc);
        int count = hand->count;
        *(unsigned short *)&cursor = *(unsigned short *)(data_ov002_022d1830 + 0x90);
        if (count >= HAND_WINDOW) {
            count = HAND_WINDOW;
        }
        index -= hand->first;
        if (count > 0) {
            position.x += (2 * index - (count - 1)) * 30;
        }
        if (cursor.area == HAND && cursor.player == player) {
            cursor.index -= hand->first;
            if (*(int *)(effects + 0xd00 + (cursor.index % 3) * 4) != 0) {
                if (index < cursor.index) {
                    position.x -= 8;
                } else if (index > cursor.index) {
                    position.x += 8;
                }
            }
        }
    } else if ((unsigned)(area - EXTRA_DECK) <= 3) {
        Ov002PileView *pile;
        int pileCount;
        pile = getPile(&data_ov002_022d1330, player, area);
        pileCount = pile->count;
        if (pileCount > 40) {
            pileCount = 40;
        }
        position.y += pileCount * 20 / 40;
    }
    if (player == (data_ov002_022cd65c[1] ^ 1)) {
        position.x = -position.x;
        position.z = -position.z;
    }
    Copy32(&position, out, sizeof(position));
    return 1;
}
