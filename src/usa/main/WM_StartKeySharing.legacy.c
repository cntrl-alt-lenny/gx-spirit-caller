/* WM_StartKeySharing: forward to WM_StartDataSharing(a0, a1, 0xffff, 2, 1) (5th arg on the
 * stack). Legacy 1.2/sp2p3. */
extern int WM_StartDataSharing(void *, int, int, int, int);
int WM_StartKeySharing(void *a0, int a1){
    return WM_StartDataSharing(a0, a1, 0xffff, 2, 1);
}
