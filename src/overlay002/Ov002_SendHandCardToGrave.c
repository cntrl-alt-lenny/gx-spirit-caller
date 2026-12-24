/* Ov002_SendHandCardToGrave: C-42 — pass-through with appended literals (14, 0, 0).
 *
 *   sub sp, #8; mov ip, #0; str ip, [sp]; mov r3, #14; str ip, [sp, #4]
 *   bl helper(arg0, arg1, arg2, 14, 0, 0)
 *   add sp, #8; pop
 */

extern void Ov002_QueueHandCardDeparture(void *a, void *b, void *c, int k, int z0, int z1);

void Ov002_SendHandCardToGrave(void *a, void *b, void *c) {
    Ov002_QueueHandCardDeparture(a, b, c, 14, 0, 0);
}
