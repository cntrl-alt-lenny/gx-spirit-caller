/* DwcFriends_DetachWork: clear global int. */

extern int gDwcFriends;
void DwcFriends_DetachWork(void) {
    gDwcFriends = 0;
}
