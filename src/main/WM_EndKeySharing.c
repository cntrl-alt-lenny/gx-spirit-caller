/* WM_EndKeySharing: minimal pass-through thunk to WM_EndDataSharing. */

extern int WM_EndDataSharing(void *p);

int WM_EndKeySharing(void *p) {
    return WM_EndDataSharing(p);
}
