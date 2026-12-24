/* CPS_TcpListen: obj = gOsThreadInfo->mgr->obj; if !obj return;
 * obj->f9 ? CPSi_SslListen() : CPSi_TcpListenRaw(). */

typedef struct Obj {
    char _pad09[0x9];
    unsigned char f9;       /* +0x9 (ldrb) */
} Obj;

typedef struct Mgr {
    char _pad_a4[0xa4];
    Obj *obj;               /* +0xa4 */
} Mgr;

typedef struct Root {
    char _pad04[0x4];
    Mgr *mgr;               /* +0x4 */
} Root;

extern Root gOsThreadInfo;
extern void CPSi_SslListen(void *);
extern void CPSi_TcpListenRaw(void *self);

void CPS_TcpListen(void) {
    Obj *obj = gOsThreadInfo.mgr->obj;
    if (obj == 0)
        return;
    if (obj->f9 != 0)
        CPSi_SslListen(obj);
    else
        CPSi_TcpListenRaw(obj);
}
