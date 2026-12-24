/* func_020680cc: tear down o — notify Gs_CloseSocket(o->f20), mark o->f20 = -1,
 * then func_02068368 on the o+0x14 and o+8 sub-blocks. */
extern int Gs_CloseSocket(int);
extern void func_02068368(void *);
void func_020680cc(char *o){
    Gs_CloseSocket(*(int *)(o + 0x20));
    *(int *)(o + 0x20) = -1;
    func_02068368(o + 0x14);
    func_02068368(o + 8);
}
