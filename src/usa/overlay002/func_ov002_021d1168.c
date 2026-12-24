/* func_ov002_021d1168: unless Ov002_IsScreenCommandBusy(5) is busy, run step 10 and
 * clear the queue tail. */
struct g950 { char _a[2060]; int f2060; };
extern struct g950 data_ov002_022ce870;
extern int Ov002_IsScreenCommandBusy(int arg);
extern void func_ov002_021b0a74(int a, int b);
void func_ov002_021d1168(void) {
    if (Ov002_IsScreenCommandBusy(5) != 0)
        return;
    func_ov002_021b0a74(10, 0);
    data_ov002_022ce870.f2060 = 0;
}
