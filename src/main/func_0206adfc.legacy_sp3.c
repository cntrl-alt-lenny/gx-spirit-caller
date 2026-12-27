/* func_0206adfc: try func_02054cf8(a0->field_4b0, a1, a2, 0) up to twice
 * (1 retry). On success (>0) or exhausted retries, fall through to the
 * tail. Otherwise run GsServerList_Disconnect/GsServerList_SendListRequest; if GsServerList_SendListRequest
 * finds something, release via func_0206b258 and return it. */

extern int func_02054cf8(int sock, const void *buf, int len, int flags);
extern void GsServerList_Disconnect(void *a0);
extern int GsServerList_SendListRequest(void *a0, int a1, int a2, int flags, int extra);
extern void func_0206b258(void *ctx);

typedef struct {
    unsigned char _pad_00[0x4b0];
    int field_4b0;
} Obj_0206adfc_t;

int func_0206adfc(Obj_0206adfc_t *a0, void *a1, int a2) {
    int result;
    int retry = 1;
    do {
        retry -= 1;
        result = func_02054cf8(a0->field_4b0, a1, a2, 0);
        if (result > 0) {
            break;
        }
        if (retry < 0) {
            break;
        }
        GsServerList_Disconnect(a0);
        {
            int obj = GsServerList_SendListRequest(a0, 0, 0, 2, 0);
            if (obj != 0) {
                func_0206b258(a0);
                return obj;
            }
        }
    } while (retry >= 0);
    return (result <= 0) ? 3 : 0;
}
