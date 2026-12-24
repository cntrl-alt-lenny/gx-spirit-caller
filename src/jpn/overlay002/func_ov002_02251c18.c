/* func_ov002_02251c18: guard chain forwarding to Ov002_AddToCardList(a,0xb,c). */
#include "../game/ov002_duel.h"

extern unsigned int Card_GetAttribute(int a);
extern int Ov002_CardHasAttribute(int a, int b);
extern int func_ov002_021ca360(int player, int id);
extern void Ov002_AddToCardList(int a, int b, int c);

void func_ov002_02251c18(int arg0, int arg1, int arg2) {
    int player = arg0 & 1;
    Ov002CardWord *row = data_ov002_022cf08c.players[player].hand;
    unsigned int id13 = row[arg2].id;
    int normalized;
    normalized = Card_GetAttribute(arg1);
    if (Ov002_CardHasAttribute(id13, normalized) == 0) return;
    if (func_ov002_021ca360(arg0, id13) == 0) return;
    Ov002_AddToCardList(arg0, 0xb, arg2);
}
