#include "../game/ov016_core.h"

/* Quicksort: moves the middle one to the front, then those that come before it. */
void Ov016_SortFriends(Friend *friends, int count) {
    Friend *friend = friends + 1;
    Friend *boundary;
    int before = 0;
    int i;

    if (count <= 1) {
        return;
    }
    if (count == 2) {
        if (Ov016_CompareFriends(friends, friend) <= 0) {
            return;
        }
        Ov016_SwapFriends(friends, friend);
        return;
    }
    Ov016_SwapFriends(friends, friends + count / 2);
    boundary = friends;
    for (i = 1; i < count; i++) {
        if (Ov016_CompareFriends(friend, friends) < 0) {
            boundary++;
            before++;
            if (friend != boundary) {
                Ov016_SwapFriends(friend, boundary);
            }
        }
        friend++;
    }
    if (boundary != friends) {
        Ov016_SwapFriends(friends, boundary);
    }
    Ov016_SortFriends(friends, before);
    Ov016_SortFriends(boundary + 1, count - before - 1);
}
