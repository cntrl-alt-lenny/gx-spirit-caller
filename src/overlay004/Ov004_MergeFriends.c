#include "ov004_wifi_task.h"

/* The library may find that two records are the same person: the results are added, and the record
 * of the later meeting stays. Then the opponent's record is renewed, if there is one. */
void Ov004_MergeFriends(Friend *opponent) {
    u8 *sameAs = Wifi_GetDuplicateFriendMap();       /* for each record: the other one + 1, or 0 */
    int i;
    int slot = 0;
    ConnectScene *at;
    ConnectScene *scene = &gOv004_Scene;
    Friend *friend = scene->friends;

    /* "at" and "other" are the scene moved on by whole records: their friends[0] is one record. */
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
        } else if (Wifi_GetSession()) {
            Wifi_GetFriendKey(Wifi_GetSession(), slot, &friend->key);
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
    Wifi_ClearDuplicateFriendMap();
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
