/* func_02068cf0: call GsServerList_Disconnect(p+0x4c), then func_020680f8(p). */

extern void GsServerList_Disconnect(void *p);
extern void func_020680f8(void *p);

void func_02068cf0(void *p) {
    GsServerList_Disconnect((char *)p + 0x4c);
    func_020680f8(p);
}
