typedef struct ParentCallback ParentCallback;

extern int WMi_StartParentEx(void *callback, int option);

int WM_StartParent(void (*callback)(ParentCallback *)) {
    return WMi_StartParentEx(callback, 0x1);
}
