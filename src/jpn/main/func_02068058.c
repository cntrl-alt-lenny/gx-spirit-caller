/* func_02068058: tear down o — notify Gs_CloseSocket(o->f20), mark o->f20 = -1,
 * then func_020682f4 on the o+0x14 and o+8 sub-blocks. */
extern int Gs_CloseSocket(int);
extern void func_020682f4(void *);
void func_02068058(char *o){
    Gs_CloseSocket(*(int *)(o + 0x20));
    *(int *)(o + 0x20) = -1;
    func_020682f4(o + 0x14);
    func_020682f4(o + 8);
}
