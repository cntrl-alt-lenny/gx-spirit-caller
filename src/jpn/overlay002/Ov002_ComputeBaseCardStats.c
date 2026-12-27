#include "../game/ov002_duel.h"
#include "game/ov002_core.h"

extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Card_IsHarpie(int id);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_IsTrapMonster(int, int);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int func_ov002_021bd49c(u32, u32);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *ctx);
void Ov002_ComputeBaseCardStats(int side, int slot, Ov002CardStats *out)
{
    u32 flags;
    int active;
    int swapped;
    int id;
    Ov002Node *e;
    int effect;
    u32 link;
    Ov002CardStats temp;
    id = data_ov002_022cf08c.players[side & 1].slots[slot].card.id;
    flags = data_ov002_022cf08c.players[side & 1].slots[slot].flags;
    active = data_ov002_022cf08c.players[side & 1].slots[slot].active;
    active = active & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1);
    out->id = id;
    swapped = 0;
    out->baseAttack = Card_GetAttack(out->id);
    out->baseDefense = Card_GetDefence(out->id);
    if (data_ov002_022cf08c.players[side & 1].slots[slot].active == 0) return;
    out->id = Ov002_GetSlotCardId(side, slot);
    switch (out->id) {
    case 0x120e:
        if (data_ov002_022cf08c.players[side & 1].slots[slot].counter != 0) {
            if (data_ov002_022cf08c.turnCount > data_ov002_022cf08c.players[side & 1].slots[slot].counter) {
                out->baseAttack *= 2; out->baseDefense *= 2;
            } else {
                out->baseAttack = (out->baseAttack + 1) >> 1; out->baseDefense = (out->baseDefense + 1) >> 1;
            }
        }
        break;
    case 0x1472:
        if (Ov002_IsTrapMonster(side, slot)) { out->baseAttack = 1600; out->baseDefense = 1800; }
        break;
    case 0x14fc: swapped = 1; break;
    case 0x1636:
        if (Ov002_IsTrapMonster(side, slot)) out->baseDefense = 3000;
        break;
    case 0x172f:
        if (Ov002_IsTrapMonster(side, slot)) { out->baseAttack = 1800; out->baseDefense = 500; }
        break;
    case 0x1809:
        if (Ov002_IsTrapMonster(side, slot)) out->baseDefense = 2000;
        break;
    case 0x1838:
        if (data_ov002_022cf08c.players[side & 1].slots[slot].counter) { out->baseAttack /= 2; out->baseDefense /= 2; }
        break;
    case 0x1864:
        if (data_ov002_022cf08c.players[side & 1].slots[slot].counter) out->baseAttack = 2000;
        break;
    case 0x18b0:
        if (active) out->baseDefense = func_ov002_021bd49c(side, 6) * 700;
        break;
    case 0x18c5:
        if (active) {
            int a = Ov002_CountInGrave(side, 0xfbe);
            out->baseAttack = a * 1000 + Ov002_CountInGrave(side, 0x18c5) * 1000;
        }
        break;
    case 0x18b4: case 0x18fb:
        out->baseAttack = data_ov002_022cf08c.players[side & 1].slots[slot].counter;
        out->baseDefense = data_ov002_022cf08c.players[side & 1].slots[slot].counter;
        break;
    case 0x191b:
        if (active) out->baseAttack = func_ov002_021bd49c(side, 9) * 1000;
        break;
    case 0x19d2:
        if (data_ov002_022cf08c.players[side & 1].slots[slot].counter) {
            int t = out->baseAttack; out->baseAttack = out->baseDefense; out->baseDefense = t;
        }
        break;
    case 0x1a1e:
        if (active && Ov002_CountFaceUpMonstersWhere(side, Card_IsHarpie) >= 2) { out->baseAttack *= 2; out->baseDefense *= 2; }
        break;
    case 0x1a4e:
        out->baseAttack = data_ov002_022cf08c.players[side & 1].slots[slot].counter * 800;
        out->baseDefense = data_ov002_022cf08c.players[side & 1].slots[slot].counter * 800;
        break;
    case 0x19ed:
        id = Ov002_GetEquippedSlot(side, slot);
        if (id != 0xffff) {
            Ov002_ComputeCardStats(id & 0xff, ((u16)id >> 8) & 0xff, &temp);
            out->baseAttack = temp.attack; out->baseDefense = temp.defense;
        }
        swapped = 1;
        break;
    }
    link = data_ov002_022cf08c.players[side & 1].slots[slot].chain;
    while (link != 0) {
        e = &data_ov002_022cf08c.nodes[link];
        int kind = e->kind;
        effect = e->pair;
        link = e->next;
        switch (kind) { case 2: case 4: case 5:
            switch (effect) {
            case 0x12cb: case 0x19f1:
                if (!swapped) { int t = out->baseAttack; out->baseAttack = out->baseDefense; out->baseDefense = t; }
                break;
            case 0x14b0: out->baseAttack = e->value; break;
            case 0x1602: case 0x1608:
                e = &data_ov002_022cf08c.nodes[link];
                out->baseAttack = e->value;
                e = &data_ov002_022cf08c.nodes[e->next];
                out->baseDefense = e->value;
                link = e->next;
                break;
            case 0x1621: out->baseAttack = 200; break;
            }
        }
    }
}
