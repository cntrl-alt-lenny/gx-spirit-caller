#include "../game/ov004_core.h"

/* Puts the opponent's record into the list of friends: over the old one, into a free place, or over
 * the one that the player met the longest time ago. Returns the place. */
int Ov004_StoreOpponent(Friend *opponent) {
    int i;
    ConnectScene *scene = &gOv004_Scene;
    Friend *friend = gOv004_Scene.friends;
    int oldest;
    u32 oldestMet;

    for (i = 0; i < MAX_FRIENDS; i++, friend++) {
        if (DWC_IsEqualFriendData(opponent, friend)) {
            opponent->wins = scene->friends[i].wins;
            opponent->losses = scene->friends[i].losses;
            opponent->draws = scene->friends[i].draws;
            opponent->unk4c = scene->friends[i].unk4c;
            MI_CpuCopyBytes(opponent, &scene->friends[i], sizeof(Friend));
            return i;
        }
    }
    friend = scene->friends;
    for (i = 0; i < MAX_FRIENDS; i++, friend++) {
        if (!DWC_IsValidFriendData(friend)) {
            break;
        }
    }
    if (i < MAX_FRIENDS) {
        opponent->isUsed = 1;
        MI_CpuCopyBytes(opponent, &scene->friends[i], sizeof(Friend));
        return i;
    }
    oldest = -1;
    oldestMet = 0xffffffff;
    for (i = 0; i < MAX_FRIENDS; i++) {
        u32 lastMet = scene->friends[i].lastMet;

        if (lastMet < oldestMet) {
            oldest = i;
            oldestMet = lastMet;
        }
    }
    opponent->isUsed = 1;
    MI_CpuCopyBytes(opponent, &scene->friends[oldest], sizeof(Friend));
    return oldest;
}
