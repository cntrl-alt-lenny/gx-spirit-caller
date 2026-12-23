/* WM_StartParent: thunk — `WMi_StartParentEx` with r1 = mov #0x1. */

typedef struct ParentCallback ParentCallback;

extern int WMi_StartParentEx(void *callback, int flag);

int WM_StartParent(void (*callback)(ParentCallback *)) {
    return WMi_StartParentEx(callback, 0x1);
}
