/* func_0203e3d4: clamp a2 to 12, look it up in data_020bec58, OR with a3, and
 * forward to WCM_SearchAsync(a0,a1,merged). legacy_sp3 tier (1.2/sp4). */
extern int data_020bec58[];
extern void WCM_SearchAsync(int, int, int);
void func_0203e3d4(int a0, int a1, int a2, int a3){
    if (a2 > 12) a2 = 12;
    WCM_SearchAsync(a0, a1, a3 | data_020bec58[a2]);
}
