/* Mail_CheckThirtyDuels: sum of three accessor calls, conditional tail call.
 *   a = r6; GetSystemWork() (discarded);
 *   x2 = Duelist_GetRecord(a, 2);
 *   x0 = Duelist_GetRecord(a, 0);
 *   x1 = Duelist_GetRecord(a, 1);
 *   if (x2 + (x0 + x1) == 0x1e) Mail_SendAfterThirtyDuels(a);   (tail)
 */

extern char *GetSystemWork(void);
extern int Duelist_GetRecord(int a, int sel);
extern void Mail_SendAfterThirtyDuels(int a);

void Mail_CheckThirtyDuels(int a) {
    int x2, x0, x1;
    GetSystemWork();
    x2 = Duelist_GetRecord(a, 2);
    x0 = Duelist_GetRecord(a, 0);
    x1 = Duelist_GetRecord(a, 1);
    if (x2 + (x0 + x1) == 0x1e) {
        Mail_SendAfterThirtyDuels(a);
    }
}
