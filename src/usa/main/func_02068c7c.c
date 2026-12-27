/* func_02068c7c: call GsServerList_Disconnect(p+0x4c), then func_02068084(p). */

extern void GsServerList_Disconnect(void *p);
extern void func_02068084(void *p);

void func_02068c7c(void *p) {
    GsServerList_Disconnect((char *)p + 0x4c);
    func_02068084(p);
}
