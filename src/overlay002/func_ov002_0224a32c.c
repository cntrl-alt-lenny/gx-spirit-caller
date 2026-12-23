typedef unsigned int u32;
struct Card { u32 id:13; u32 pad13:5; u32 f18:1; u32 pad19:1; u32 f20:1; u32 pad21:11; };
struct Player { char pad[0x14]; u32 count; char pad18[0x400]; struct Card cards[276]; };
struct Count { u32 count; char rest[0x864]; };
extern struct Player data_ov002_022cf16c[];
extern struct Count data_ov002_022cf180[];
extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int area, int index);

void func_ov002_0224a32c(int player) {
    u32 i = 0;
    struct Card *card;

    if (data_ov002_022cf180[player & 1].count > i) {
        card = data_ov002_022cf16c[player & 1].cards;
        do {
            if (func_0202b878(card->id) == 0x16 && card->f18 && !card->f20) {
                func_ov002_02253458(player, 14, i);
            }
            i++;
            card++;
        } while (i < data_ov002_022cf16c[player & 1].count);
    }
}
