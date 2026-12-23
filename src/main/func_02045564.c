/* func_02045564: minimal pass-through thunk to WCM_GetLinkLevel. */

extern void WCM_GetLinkLevel(void *p);

void func_02045564(void *p) {
    WCM_GetLinkLevel(p);
}
