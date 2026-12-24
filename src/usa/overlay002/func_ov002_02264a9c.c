#include "../game/ov002_duel.h"

struct Entry { u32 id; int flag; };

extern struct Entry data_ov002_022c8258[];
extern int data_ov002_022cd664[];
extern int func_ov002_021fd72c(u32 packed, u16 value, int extra);
extern int Ov002_FindCopyByCardId(int a, u32 b);
extern int func_ov002_021ae3dc(int self, int idx);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
extern void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3);
int func_ov002_02264a9c(u32 self) {
    u32 id;
    u32 packed;
    u32 i = data_ov002_022cf08c.scanIndex;
    if (i < 5) {
        /* The original tests i < 5 again before its loop. A for or while loop does that too, but with
         * two registers swapped, so the test is written out. */
        if (i < 5) {
            packed = ((self << 31) & 0x80000000) | 0xa500000;
            do {
                id = data_ov002_022c8258[i].id;
                if (func_ov002_021fd72c(packed | (u16)id, 0, 0)) {
                    if (data_ov002_022cd664[self] == 0 && data_ov002_022c8258[i].flag != 0) {
                        func_ov002_021ae3dc(250, Ov002_FindCopyByCardId(self, id));
                    } else {
                        data_ov002_022cf08c.dialogResult = 1;
                    }
                    data_ov002_022cf08c.scanIndex += 5;
                    return 0;
                }
                i = data_ov002_022cf08c.scanIndex + 1;
                data_ov002_022cf08c.scanIndex = i;
            } while (i < 5);
        }
    } else {
        u32 index = i - 5;
        if (data_ov002_022cf08c.dialogResult) {
            func_ov002_021e2fc4(((self << 31) & 0x80000000) | 0xa500000 | (u16)data_ov002_022c8258[index].id, 0, 0);
        } else {
            Ov002_QueueRemoveSlotEffect(self, 11, data_ov002_022c8258[index].id, 0);
            data_ov002_022cf08c.scanIndex++;
        }
        data_ov002_022cf08c.scanIndex -= 5;
        return data_ov002_022cf08c.scanIndex >= 5;
    }
    return 1;
}
