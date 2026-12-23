#include "../game/ov002_selection.h"

extern void func_ov002_02285874(void *buf, int a);
extern void func_ov002_022858a4(void *arg0, int a);
extern int func_ov002_0228598c(int a, int b, int c, int n, void *entries);
extern void func_ov002_021c4bbc(int a, int b, int *out);
extern int func_ov002_021c83c8(int a, int b);
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b83c(int id);
extern unsigned int func_0202b854(int id);
extern int func_0202b89c(int unused0);
/* This caller supplies the card ID, omitted by the current C definition. */
extern int func_0202b8cc(int id);
extern char data_ov002_022ce1a8[];
extern char data_ov002_022cf0c2[];
extern char data_ov002_022cf0c8[];
void func_ov002_02286000(int a, int id, int n, void *entries, int *out)
{
    char buf[0xc8];
    int slot;
    func_ov002_02285874(buf, a);
    slot = func_ov002_0228598c(a, id, 0, n, entries);
    if (slot >= 0) {
        if (data_ov002_022cd220.flags & 1) {
            switch (id) {
            case 0x18b4:
                *(int *)(data_ov002_022cf0c8 + (a & 1) * 0x868 + slot * 0x14) = data_ov002_022cd220.list[0] * 0x2bc;
                break;
            case 0x18fb: {
                int value = *(int *)(data_ov002_022ce1a8 + 0x6a8);
                if (value > 0xffff) value = 0xffff;
                *(int *)(data_ov002_022cf0c8 + (a & 1) * 0x868 + slot * 0x14) = value;
                break;
            }
            case 0x1a4e:
                *(int *)(data_ov002_022cf0c8 + (a & 1) * 0x868 + slot * 0x14) = *(int *)(data_ov002_022ce1a8 + 0x6a4);
                break;
            }
        }
        func_ov002_021c4bbc(a, slot, out);
        *(unsigned short *)(data_ov002_022cf0c2 + (a & 1) * 0x868 + slot * 0x14) = 1;
        out[6] = func_ov002_021c83c8(a, slot);
    } else {
        out[0] = id;
        out[2] = func_0202b83c(id);
        out[4] = func_0202b854(id);
        out[1] = func_0202b824(id);
        out[5] = func_0202b89c(id);
        out[6] = func_0202b8cc(id);
    }
    func_ov002_022858a4(buf, a);
}
