/* func_020680f8: call GsQuery_InitQueue twice on (p+0x14) then (p+0x8). */

extern void GsQuery_InitQueue(void *p);

void func_020680f8(void *p) {
    GsQuery_InitQueue((char *)p + 0x14);
    GsQuery_InitQueue((char *)p + 0x8);
}
