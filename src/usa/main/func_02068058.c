/* func_02068058: tear down o — notify Gs_CloseSocket(o->f20), mark o->f20 = -1,
 * then GsQuery_InitQueue on the o+0x14 and o+8 sub-blocks. */
extern int Gs_CloseSocket(int socket);
extern void GsQuery_InitQueue(void *);
void func_02068058(char *o){
    Gs_CloseSocket(*(int *)(o + 0x20));
    *(int *)(o + 0x20) = -1;
    GsQuery_InitQueue(o + 0x14);
    GsQuery_InitQueue(o + 8);
}
