/* USA: friends is at 0x0220efc8, 0x260 bytes earlier than in EUR. */
#include "ov004_wifi_task.h"

#define FRIEND_AT(i) ((ConnectScene *)((Friend *)scene + (i)))->friends[0]

/* The library may find that two records are the same person: the results are added, and the record
 * of the later meeting stays. Then the opponent's record is renewed, if there is one. */
void Ov004_MergeFriends(Friend *opponent) {
    u8 *sameAs = func_020342f4();       /* for each record: the other one + 1, or 0 */
    int i;
    int slot = 0;
    ConnectScene *at;
    ConnectScene *scene = &gOv004_Scene;
    Friend *friend = scene->friends;

    at = scene;
    for (i = 0; i < MAX_FRIENDS; at = (ConnectScene *)((Friend *)at + 1), friend++, i++) {
        if (sameAs && sameAs[i]) {
            Friend *kept;
            ConnectScene *other = (ConnectScene *)((Friend *)scene + (sameAs[i] - 1));

            at->friends[0].isUsed = 0;
            if (at->friends[0].lastMet > other->friends[0].lastMet) {
                kept = &other->friends[0];
                FriendKey key = kept->key;

                at->friends[0].wins += other->friends[0].wins;
                at->friends[0].losses += other->friends[0].losses;
                at->friends[0].draws += other->friends[0].draws;
                func_02094688(friend, kept, sizeof(Friend));
                kept->key = key;
                other->friends[0].isUsed = 1;
            } else {
                other->friends[0].wins += at->friends[0].wins;
                other->friends[0].losses += at->friends[0].losses;
                other->friends[0].draws += at->friends[0].draws;
            }
            scene->friendsChanged = 1;
        } else if (func_02032638()) {
            func_02032ee4(func_02032638(), slot, &friend->key);
            slot++;
        }
    }
    for (i = 0; i < MAX_FRIENDS; i++) {
        if (!scene->friends[i].isUsed) {
            for (slot = i; slot < MAX_FRIENDS - 1; slot++) {
                func_02094688(&scene->friends[slot + 1], &scene->friends[slot], sizeof(Friend));
            }
            MI_CpuFill8(&scene->friends[slot], 0, sizeof(Friend));
        }
    }
    func_02034310();
    if (opponent == 0) {
        return;
    }
    for (i = 0; i < MAX_FRIENDS; i++) {
        if (DWC_IsEqualFriendData(opponent, &scene->friends[i])) {
            opponent->wins = scene->friends[i].wins;
            opponent->losses = scene->friends[i].losses;
            opponent->draws = scene->friends[i].draws;
            opponent->unk4c = scene->friends[i].unk4c;
            func_02094688(opponent, &scene->friends[i], sizeof(Friend));
            return;
        }
    }
}
