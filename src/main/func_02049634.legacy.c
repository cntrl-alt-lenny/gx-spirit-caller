/* func_02049634: guarded dual-store through a pointer global (re-read between
 * stores). Clone of func_02046c60 (offsets 0x54/0x58). Legacy mwcc 1.2/sp2p3
 * predicates the stores; 2.0 branches. Keep the `if (!g) return 0;` form so
 * the `moveq r0,#0` schedules right after the compare. */
extern char *gDwcFriends;

int func_02049634(int a0, int a1) {
    if (!gDwcFriends) return 0;
    *(int *)(gDwcFriends + 0x54) = a0;
    *(int *)(gDwcFriends + 0x58) = a1;
    return 1;
}
