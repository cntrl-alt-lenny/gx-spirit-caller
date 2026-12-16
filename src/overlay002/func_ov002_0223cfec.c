typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 id:13; u32 bit:1; u32 pad:8; u32 value:8; u32 top:2; } Card;
struct Player { char pad[0x10]; u32 count; char rest[0x24c]; Card cards[128]; char tail[0x408]; };
struct Count { u32 count; char pad[0x864]; };
struct State { char pad[0x494]; u32 start; u16 entries[128]; char gap[0x104]; int key; int unk; u32 max; int unk2; u32 count; int flag; };
extern struct State data_ov002_022ce288;
extern struct Player data_ov002_022cf16c[];
extern struct Count data_ov002_022cf17c[];
extern int func_0202de9c(int unused0);
extern int func_02030b84(int a0);
extern int func_ov002_021bd85c(int a, int b);
extern int func_ov002_0223b468(int key);
extern void func_ov002_0223b584(void);
extern int func_ov002_0223b5cc(int arg0, int arg1);
extern int func_ov002_0223cf18(int player, int kind, int slot);
int func_ov002_0223cfec(int player, int key)
{
    u32 i;
    if (func_0202de9c(key) != 3) return 0;
    if (func_ov002_021bd85c(key, -1) != 0) return 0;
    if (func_02030b84(key) == 0) return 0;
    data_ov002_022ce288.key = key;
    data_ov002_022ce288.max = func_ov002_0223b468(key);
    data_ov002_022ce288.count = 0;
    data_ov002_022ce288.flag = 1;
    func_ov002_0223b584();
    i = 0;
    if (i < data_ov002_022cf17c[player & 1].count) {
        do {
            if (func_ov002_0223cf18(player, 13, i)) {
                func_ov002_0223b5cc(data_ov002_022cf16c[player & 1].cards[i].id, 1);
                data_ov002_022ce288.entries[(data_ov002_022ce288.start + data_ov002_022ce288.count++) & 0x7f] = data_ov002_022cf16c[player & 1].cards[i].value * 2 + data_ov002_022cf16c[player & 1].cards[i].bit;
                if (data_ov002_022ce288.count >= data_ov002_022ce288.max) return 1;
            }
            i++;
        } while (i < data_ov002_022cf16c[player & 1].count);
    }
    return 0;
}
