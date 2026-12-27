typedef struct T_0206b7d8 T_0206b7d8;
extern int Gs_IsSocketReadable(int a0);
extern int func_02054cd8(int unused0, int unused1, int unused2, int unused3);
extern void func_020677fc(void *obj, unsigned char *buf, int count);
extern int GsServerList_ProcessListUpdates(void *obj);
extern int func_02069e50(T_0206b7d8 *o);
extern void func_0206b1e4(unsigned char *ctx);
struct Obj {
 int state;
 unsigned char pad4[0x78];
 unsigned char *buf;
 int size;
 unsigned char pad84[0x42c];
 int socket;
 unsigned char pad4b4[0x114];
 int step;
};
int func_020695c0(struct Obj *o) {
 int result;
 int n;
 int old;
 if (Gs_IsSocketReadable(o->socket) == 0) return 0;
 old = o->size;
 n = func_02054cd8(o->socket, (int)(o->buf + old), 0x1000 - old, 0);
 if ((unsigned int)(n + 1) <= 1) {
  func_0206b1e4((unsigned char *)o);
  return 3;
 }
 result = 0;
 o->size += n;
 if (o->state == 2 || o->step > 0) {
  func_020677fc((unsigned char *)o + 0x4bc, o->buf + old, o->size - old);
 }
 if (o->state == 3) result = func_02069e50((T_0206b7d8 *)o);
 if (result != 0) return result;
 if (o->state == 2 && o->size > 0) return GsServerList_ProcessListUpdates(o);
 return 0;
}

