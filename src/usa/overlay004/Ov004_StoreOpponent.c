/* USA: friends is at 0x0220efc8, 0x260 bytes earlier than in EUR. */
#include "../game/ov004_core.h"

/* Puts the opponent's record into the list of friends: over the old one, into a free place, or over
 * the one that the player met the longest time ago. Returns the place. */
int Ov004_StoreOpponent(Friend *opponent) {
    int i;
    ConnectScene *scene = &gOv004_Scene;
    Friend *friend = gOv004_Scene.friends;
    int oldest;
    u32 firstMet;

    for (i = 0; i < MAX_FRIENDS; i++, friend++) {
        if (DWC_IsEqualFriendData(opponent, friend)) {
            opponent->wins = scene->friends[i].wins;
            opponent->losses = scene->friends[i].losses;
            opponent->draws = scene->friends[i].draws;
            opponent->unk4c = scene->friends[i].unk4c;
            func_02094688(opponent, &scene->friends[i], sizeof(Friend));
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
        func_02094688(opponent, &scene->friends[i], sizeof(Friend));
        return i;
    }
    oldest = -1;
    firstMet = 0xffffffff;
    for (i = 0; i < MAX_FRIENDS; i++) {
        u32 lastMet = scene->friends[i].lastMet;

        if (lastMet < firstMet) {
            oldest = i;
            firstMet = lastMet;
        }
    }
    opponent->isUsed = 1;
    func_02094688(opponent, &scene->friends[oldest], sizeof(Friend));
    return oldest;
}
