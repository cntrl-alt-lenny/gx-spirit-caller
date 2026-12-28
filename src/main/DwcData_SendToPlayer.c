/* DwcData_SendToPlayer: C-42 — 2-helper with arg pass-through.
 *
 *   push {r4, r5, r6, lr}
 *   mov r6, r1; mov r5, r2; mov r4, r3
 *   bl Dwc_FindPlayerConnection                      ; helper1(self)
 *   mov r1, r6; mov r2, r5; mov r3, r4
 *   bl Gt2_SendMessage                      ; helper2(helper1_ret, a, b, c)
 *   pop
 */

extern struct Gt2Connection *Dwc_FindPlayerConnection(int key);
struct Gt2Connection;
extern void Gt2_SendMessage(struct Gt2Connection *connection, char *message, int size,
                            int isReliable);

void DwcData_SendToPlayer(int self, void *a, int b, int c) {
    Gt2_SendMessage(Dwc_FindPlayerConnection(self), a, b, c);
}
