#include "game/ov002_selection.h"

extern void func_ov002_02285984(void *buf, int a);
extern void func_ov002_022859b4(void *arg0, int a);
extern int func_ov002_02285a9c(int a, int b, int c, int n, void *entries);
extern void Ov002_ComputeCardStats(int a, int b, int *out);
extern int Ov002_GetSlotDefense(int a, int b);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_GetAttack(int unused0);
extern int Card_GetDefence(int id);
extern char data_ov002_022ce288[];
extern char data_ov002_022cf1a2[];
extern char data_ov002_022cf1a8[];
void func_ov002_02286110(int a, int id, int n, void *entries, int *out)
{
    char buf[0xc8];
    int slot;
    func_ov002_02285984(buf, a);
    slot = func_ov002_02285a9c(a, id, 0, n, entries);
    if (slot >= 0) {
        if (data_ov002_022cd300.flags & 1) {
            switch (id) {
            case 0x18b4:
                *(int *)(data_ov002_022cf1a8 + (a & 1) * 0x868 + slot * 0x14) = data_ov002_022cd300.list[0] * 0x2bc;
                break;
            case 0x18fb: {
                int value = *(int *)(data_ov002_022ce288 + 0x6a8);
                if (value > 0xffff) value = 0xffff;
                *(int *)(data_ov002_022cf1a8 + (a & 1) * 0x868 + slot * 0x14) = value;
                break;
            }
            case 0x1a4e:
                *(int *)(data_ov002_022cf1a8 + (a & 1) * 0x868 + slot * 0x14) = *(int *)(data_ov002_022ce288 + 0x6a4);
                break;
            }
        }
        Ov002_ComputeCardStats(a, slot, out);
        *(unsigned short *)(data_ov002_022cf1a2 + (a & 1) * 0x868 + slot * 0x14) = 1;
        out[6] = Ov002_GetSlotDefense(a, slot);
    } else {
        out[0] = id;
        out[2] = Card_GetAttribute(id);
        out[4] = Card_GetLevel(id);
        out[1] = Card_GetType(id);
        out[5] = Card_GetAttack(id);
        out[6] = Card_GetDefence(id);
    }
    func_ov002_022859b4(buf, a);
}
