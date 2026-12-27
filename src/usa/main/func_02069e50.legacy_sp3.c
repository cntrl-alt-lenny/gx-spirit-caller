#include "runtime/intrinsics.h"
#include <runtime/string.h>

typedef struct { int count; } Self0205407c;
typedef struct obj_0206a984_t obj_0206a984_t;
typedef struct T_0206b7d8 T_0206b7d8;
struct T_0206b7d8 {
 int state; int f4; Self0205407c *table; char padc[0x70];
 unsigned char *buf; int size; char *values[255];
 int count; int expected;
 void (*callback)(void *, int, int, int); char pad48c[8]; int arg;
 char pad498[8]; unsigned int header; int f4a4; unsigned short kind;
 char pad4aa[0x11a]; int flags; int step;
};
extern void DArray_AppendItem(Self0205407c *self, void *val);
extern int DArray_GetCount(void *array);
extern void *DArray_CreateArray(int elemSize, int count, void (*extra)(void *));
extern void func_020677fc(void *obj, unsigned char *buf, int count);
extern void func_0206a2a0(void *p, int value);
extern int func_0206a2a8(T_0206b7d8 *ctx, unsigned char *s, int n);
extern void func_0206a910(obj_0206a984_t *o, signed char *in, int len);
extern int GsServerList_CStringSize(signed char *s, int n);
extern char *func_0206b488(void *a0, void *a1);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int data_0219ebec;
extern char data_02101ce0[], data_02101cd0[];
int func_02069e50(T_0206b7d8 *o) {
 unsigned char *p = o->buf;
 int len = o->size;
 int n, k, keylen;
 struct { char *key; int len; } kv;
 switch (o->step) {
 case 0:
  if (len < 1) break;
  n = (p[0] ^ 0xec) + 2;
  if (len < n) break;
  keylen = p[n-1] ^ 0xea;
  k = n + keylen;
  if (len < k) break;
  func_0206a910((obj_0206a984_t *)o, (signed char *)(p+n), keylen);
  p += k; len -= k;
  o->step = 1;
  func_020677fc((char *)o+0x4bc, p, len);
 case 1:
  if (len < 6) break;
  __memcpy(&o->header,p,4);
  o->callback(o,6,data_0219ebec,o->arg);
  __memcpy(&o->kind,p+4,2);
  if (o->kind == 0xffff) {
   if (GsServerList_CStringSize((signed char *)(p+6),len-6) == -1) break;
   func_0206a2a0(o,(int)(p+6));
   o->callback(o,5,data_0219ebec,o->arg);
   if (o->buf == 0) break;
  }
  p += 6; len -= 6;
  if ((o->flags & 2) || o->kind == 0xffff) {
   o->step = 5; o->state = 2; break;
  }
  o->step = 2; o->expected = -1;
 case 2:
  if (o->expected == -1) {
   if (len < 1) break;
   o->expected = *p;
   o->table = DArray_CreateArray(8,o->expected,0);
   if (o->table == 0) return 5;
   p++; len--;
  }
  while (o->expected > DArray_GetCount(o->table)) {
   if (len < 2) break;
   n = GsServerList_CStringSize((signed char *)(p+1),len-1);
   if (n == -1) break;
   kv.len = *p;
   kv.key = func_0206b488(o,(p+1));
   DArray_AppendItem(o->table,&kv);
   p += n+1; len -= n+1;
  }
  if (o->expected > DArray_GetCount(o->table)) break;
  o->step = 3; o->expected = -1;
 case 3:
  if (o->expected == -1) {
   if (len < 1) break;
   o->expected = *p;
   p++;
   o->count = 0;
   len--;
  }
  while (o->expected > o->count) {
   n = GsServerList_CStringSize((signed char *)p,len);
   if (n == -1) break;
   o->values[o->count++] = func_0206b488(o,p);
   p += n; len -= n;
  }
  if (o->expected > o->count) break;
  o->step = 4;
 case 4:
  if (len < 5) break;
  do {
   n = func_0206a2a8(o,p,len);
   if (n == -2) return 5;
   if (n == -1) {
    o->step = 5; o->state = 2;
    len -= 5; p += 5;
    o->callback(o,3,data_0219ebec,o->arg);
    break;
   }
   p += n; len -= n;
   if (o->buf == 0) n = 0;
  } while (n != 0);
 }
 if (len < 0) Assert_Fail(data_02101ce0,data_02101cd0,0,0x4af);
 if (o->buf == 0) return 0;
 if (len != 0) memmove((signed char *)o->buf,(signed char *)p,len);
 o->size = len;
 return 0;
}

