/* func_ov002_02285e28: which card in the hand is best for the computer to summon, or -1. `flag` is 1 for cards that
 * need tributes only, 0 for cards that need none, -1 for any card. The first five slots of both players are saved,
 * each card is tried on the real duel state, and the saved slots are put back. */
#include "game/ov002_core.h"
#include "game/ov002_duel.h"

typedef struct {
    char pad[0x1d4];
    u32 otherRemoved;               /* 0x1d4: the opponent's cards removed; func_ov002_02285be0 counts them */
    int ownCards;                   /* 0x1d8: cards left in the first five slots after the trial */
    int otherCards;
} TrialState;

extern TrialState data_ov002_022cd524;
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountsAsTwoTributes(int self, int id, int player, int slot);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int func_ov002_0226eb48(int player, int copy);
extern int func_ov002_0227b9b8(int player, int id, int flag, int other);
extern int func_ov002_0227c678(int player, int level, int id);
extern int func_ov002_0227d6f8(int player, int id, int mode, int count, u16 *list);
extern int func_ov002_0227d8c4(int player, int copy, int flag);
extern void func_ov002_02285984(void *backup, int player);
extern void func_ov002_022859b4(void *backup, int player);
extern void func_ov002_022859e8(int player);
extern int func_ov002_02285a9c(int player, int id, u16 value, int count, u16 *list);
extern int func_ov002_02285be0(int player);
extern int func_ov002_02285d68(int player);

int func_ov002_02285e28(int player, int flag) {
    int id;
    char backup[0xc8];
    int used;
    Ov002CardStats stats;
    int i;
    int best = -1;
    int score = func_ov002_02285d68(player);
    u32 kept = data_ov002_022cd524.otherRemoved;
    int slot;
    int n;
    int result;
    int better;
    int j;
    for (i = 0; i < data_ov002_022cf16c.players[player & 1].handCount; i++) {
        u16 list[4];
        int packed;
        id = data_ov002_022cf16c.players[player & 1].hand[i].id;
        if (!(func_ov002_0226eb48(player, data_ov002_022cf16c.players[player & 1].hand[i].index * 2 + data_ov002_022cf16c.players[player & 1].hand[i].player) & 0x10)) {
            continue;
        }
        if (func_ov002_0227c678(player, 2, (u16)id) != 0) {
            continue;
        }
        if (func_ov002_0227b9b8(player, id, 0, 0) == 1) {
            continue;
        }
        n = func_ov002_0227d8c4(player, data_ov002_022cf16c.players[player & 1].hand[i].index * 2 + data_ov002_022cf16c.players[player & 1].hand[i].player, 0);
        int valid = 1;
        if (flag == (n == 0)) {
            continue;
        }
        j = 0;
        while (j < n) {
            packed = func_ov002_0227d6f8(player, id, 0, j, list);
            if (packed < 0) {
                valid = 0;
                break;
            }
            /* A card that counts as two tributes is entered twice. */
            if (Ov002_CountsAsTwoTributes(player, id, (u8)packed, (u8)((u16)packed >> 8)) != 0) {
                list[j++] = packed;
            }
            list[j++] = packed;
        }
        if (!valid) {
            continue;
        }
        better = 0;
        func_ov002_02285984(backup, player);
        func_ov002_022859e8(player);
        slot = func_ov002_02285a9c(player, id, 0, n, list);
        if (slot >= 0) {
            Ov002_ComputeCardStats(player, slot, &stats);
        }
        result = func_ov002_02285be0(player);
        data_ov002_022cd524.ownCards = Ov002_CountMonsters(player);
        data_ov002_022cd524.otherCards = Ov002_CountMonsters(1 - player);
        used = data_ov002_022cf16c.players[player & 1].slots[slot].flags >> 22 & 1;
        func_ov002_022859b4(backup, player);
        if (slot >= 0 && stats.attack >= 900 && used != 0) {
            if (score < result) {
                better = 1;
            }
            if (result == score && kept < data_ov002_022cd524.otherRemoved) {
                if (data_ov002_022cd524.ownCards != 0) {
                    better = 1;
                }
            }
            if (better) {
                kept = data_ov002_022cd524.otherRemoved;
                score = result;
                best = i;
            }
        }
    }
    return best;
}
