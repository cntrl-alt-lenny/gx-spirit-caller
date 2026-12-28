#include "../game/ov002_effect.h"

struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Row { unsigned id:13; unsigned bit13:1; unsigned pad:8; unsigned field:8; unsigned rest:2; char tail[16]; };
struct SideRow { char prefix[48]; struct Row row; };
struct Entry { u16 id:13; u16 state:2; u16 rest:1; u16 other; };
extern struct Slot gOv002_ExtraTargets[];
extern char gOv002_Duel[];
extern struct Entry gOv002_DuelCardRecords[];
int Ov002_IsTargetStillThere(Ov002Effect *effect, int idx, int *out) {
    struct Slot *p;
    int count;
    unsigned kind;
    unsigned side;
    unsigned offset;
    unsigned base;
    struct Row *row;
    unsigned number;
    if (idx < 5) p = (struct Slot *)&effect->targets[idx];
    else p = &gOv002_ExtraTargets[(effect->targetBase + idx - 5) % 128];
    if (out != 0) *out = (u16)((u8)p->side | ((u8)p->kind << 8));
    count = effect->unk7 > effect->targetCount ? effect->unk7 : effect->targetCount;
    if (idx >= count) return 0;
    kind = p->kind;
    if (kind > 10) return 0;
    side = p->side;
    offset = (side & 1) * 0x868;
    base = offset + (unsigned)gOv002_Duel;
    if (((struct SideRow *)(base + kind * 20))->row.id == 0) return 0;
    row = (struct Row *)(base + 0x30);
    number = p->number;
    if (number != row[kind].field * 2 + row[kind].bit13) return 0;
    return p->state == gOv002_DuelCardRecords[number].state;
}








