/* Ov002_ResolveExchangeOfTheSpirit: hard-tier forwarder — calls Ov002_QueueSwapDecksAndGraves with
 * the caller's arg, then returns 0. Classic "delegate and report
 * failure/default" shape.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    Ov002_QueueSwapDecksAndGraves
 *     mov   r0, #0x0
 *     ldmia sp!, {r3, pc}
 */

extern void Ov002_QueueSwapDecksAndGraves(void);

struct Ov002Effect;
int Ov002_ResolveExchangeOfTheSpirit(struct Ov002Effect *x) {
    Ov002_QueueSwapDecksAndGraves();
    return 0;
}
