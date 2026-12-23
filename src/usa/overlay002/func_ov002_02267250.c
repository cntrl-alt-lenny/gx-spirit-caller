#include "../game/ov002_duel.h"

typedef union {
    unsigned int words[6];
    struct {
    unsigned short id;
    unsigned short side : 1;
    unsigned short type : 5;
    unsigned short value : 6;
    unsigned short kind : 2;
    unsigned short pad : 2;
    unsigned short pad2 : 6;
    unsigned short slot : 9;
    unsigned short pad3 : 1;
    unsigned short unused;
    unsigned int rest[4];
    } f;
} Request;

extern int func_ov002_021fea18(Request *req);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
int func_ov002_02267250(unsigned int a) {
    unsigned int i;
    Ov002CardWord *e;
    unsigned int key;
    Ov002Player *row;
    i = 0;
    if (data_ov002_022cf08c.players[a & 1].graveCount > i) {
        row = &data_ov002_022cf08c.players[a & 1];
        e = row->grave;
        key = ((a << 31) & 0x80000000) | 0x4e0000 | 0x4000000;
        do {
            if (e->id == 0x1775 && e->used == 0) {
                Request req = {0};
                req.f.id = 0x1775;
                req.f.side = (unsigned short)a;
                req.f.kind = 2;
                req.f.type = 14;
                req.f.value = 2;
                req.f.slot = (unsigned short)(e->index * 2 + e->player);
                if (func_ov002_021fea18(&req) == 0) {
                    if (func_ov002_021e2fc4(key | (unsigned short)e->id, (unsigned short)(e->index * 2 + e->player), 0) != 0)
                        return 0;
                }
            }
            i++;
            e++;
        } while (i < row->graveCount);
    }
    return 1;
}
