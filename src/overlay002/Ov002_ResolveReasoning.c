#include "game/ov002_choice_ids.h"
#include "game/ov002_areas.h"

typedef unsigned short u16;
typedef unsigned int u32;
struct Self { u16 id; u16 bit:1; u16 rest:15; };
struct Card { u32 id:13; u32 bit:1; u32 rest:18; };
struct State { char pad[0x5a8]; int state; unsigned int value; };
struct Data { char pad[0xb0]; u16 value; };
extern struct State data_ov002_022ce288;
extern struct Data data_ov002_022d0e6c;
struct Count { int count; char pad[0x864]; };
extern struct Count data_ov002_022cf17c[];
extern char data_ov002_022cf16c[];
extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern int func_020305d8(int arg);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_ShowOpponentSelection(int player, const char *selection);
extern int Ov002_CountMonstersInDeck(int idx);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int func_ov002_021c988c(int player, int area, int index);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern void func_ov002_0226b054(int player);
extern void Ov002_RequestNumber(int player, int effectId, int amount);
extern void func_ov002_0227adb8(int player, void *card, int faceUp, int sourceAndFlags);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);
int Ov002_ResolveReasoning(struct Self *self) {
    char buf[0x100];

    switch (data_ov002_022ce288.state) {
    case 0x80: { unsigned int player;
        player = self->bit;
        if (data_ov002_022cf17c[player & 1].count == 0) return 0;
        if (Ov002_CountMonstersInDeck(player) == 0) return 0x64;
        Ov002_RequestNumber(1 - self->bit, self->id, 0);
        return 0x7f; }
    case 0x7f:
        data_ov002_022ce288.value = data_ov002_022d0e6c.value;
        Ov002_FormatDialogNumber(buf, (const char *)0x130, data_ov002_022d0e6c.value);
        Ov002_ShowOpponentSelection(self->bit, buf);
        return 0x7e;
    case 0x7e:
        func_ov002_021e2b3c();
        return 0x7d;
    case 0x7d: { unsigned int player; char *base; unsigned int id; unsigned int flag; unsigned int offset;
        player = self->bit;
        offset = 0x868 * (player & 1);
        if (data_ov002_022cf17c[player & 1].count != 0) {
            base = data_ov002_022cf16c + offset;

            id = ((struct Card *)(base + 0x260))->id;
            flag = ((struct Card *)(base + 0x260))->bit;
            Ov002_QueueSendCardId(player, id);
            if (func_ov002_021c988c(player, DECK, 0) == 0) Ov002_QueueFlipDeckTopDisplay(player);
            Ov002_QueueShowTargetAtDeckTop(player);
            if (Card_IsMonster(id) != 0 && func_020305d8(id) != 0) {
                if (data_ov002_022ce288.value == Card_GetLevel(id)) {
                    Ov002_SendDeckTopToGrave(player, 1, 0);
                } else {
                    if (Ov002_CountFreeMonsterZones(self->bit) != 0 && Ov002_CanSpecialSummon(self->bit) != 0 && func_ov002_021ca440(self->bit, id) != 0) {
                        func_ov002_0227adb8(flag, base + 0x260, 1, 0);
                    } else {
                        Ov002_SendDeckTopToGrave(player, 1, 0);
                    }
                }
            } else {
                Ov002_SendDeckTopToGrave(player, 1, 0);
                return 0x7d;
            }
        }
        return 0x7c; }
    case 0x7c:
        func_ov002_021e2c5c();
        return 0;
    case 0x64:
        Ov002_ShowPrompt(self->bit, MSG_NO_DECK_TARGET);
        return 0x63;
    case 0x63:
        func_ov002_0226b054(1 - self->bit);
        return 0x62;
    case 0x62:
        Ov002_QueueDeckShuffle(self->bit);
        return 0;
    }
    return 0;
}








