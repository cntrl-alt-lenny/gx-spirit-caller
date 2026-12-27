/* Ov002_FitsSlotTributeGravekeeperExcept158C (ov002): guard chain via Ov002_GetSlotCardId's "kind"
 * result (passed straight through to Card_IsGravekeeper, still in r0), the
 * owner bit (bit0 of *(obj+2)), Ov002_CanTribute, then a final
 * data_ov002_022cf1a4 table check. C-60 table family for the tail.
 */

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

struct Obj2 { char _pad0[2]; unsigned short owner : 1; unsigned short _rest : 15; };

extern u8  data_ov002_022cf1a4[];
extern int Card_IsGravekeeper(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanTribute(int self, int player, int slot);

int Ov002_FitsSlotTributeGravekeeperExcept158C(void *obj, int side, int state)
{
    int kind;
    int owner;

    kind = Ov002_GetSlotCardId(side, state);
    if (state > 4) {
        return 0;
    }
    if (Card_IsGravekeeper(kind) == 0) {
        return 0;
    }
    if (kind == 0x158c) {
        return 0;
    }

    owner = ((struct Obj2 *)obj)->owner;
    if (Ov002_CanTribute(owner, side, state) == 0) {
        goto ret0;
    }

    owner = ((struct Obj2 *)obj)->owner;
    if (owner == side) {
        goto ret1;
    }
    if (*(u16 *)(data_ov002_022cf1a4 + (side & 1) * 0x868 + state * 0x14) == 0) {
        goto ret0;
    }

ret1:
    return 1;

ret0:
    return 0;
}
