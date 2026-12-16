#include "runtime/intrinsics.h"
typedef struct { unsigned char b[0x800]; int len; } Buffer;
typedef struct Conn {
 int sock; char pad4[0x80]; signed char id[4]; char pad88[0x14];
 void (*reply)(int, signed char *, void *);
 char padA0[8]; void (*addr_cb)(unsigned int, unsigned short, int);
 char padAC[0xc]; int state; char padBC[0x18];
 void (*special)(signed char *, int, void *); char padD8[0x34]; void *user;
} Conn;
extern Conn *data_021015e0;
extern int func_02054ca8(int, void *, int, int, void *, int);
extern int func_020665e0(Conn *, int);
extern void func_02066650(Conn *, unsigned char *, int);
extern void func_0206677c(void *, Buffer *);
extern void func_020669c4(int, int, unsigned char *, int);
extern void func_02066d44(Conn *, char *);
extern void func_02066e00(void *, Buffer *, signed char *, int);
extern void func_02066ea0(Buffer *, int, const unsigned char *);
extern void *func_020a7368(void *, signed char *, int);
void func_0206627c(Conn *c, signed char *p, int n, void *from) {
 Buffer b;
 int i;
 signed char *id;
 signed char *payload;
 signed char tag;
 b.len = 0;
 if(c == 0) c = data_021015e0;
 if(p[0] == 0x3b) {
  if(c->special == 0) return;
  c->special(p,n,from);
  return;
 }
 if(p[0] == 0x5c) {
  func_0206677c(c,&b);
  func_02054ca8(c->sock,&b,b.len,0,from,8);
  return;
 }
 if(n < 7) return;
 if((unsigned char)p[0] != 0xfe) return;
 if((unsigned char)p[1] != 0xfd) return;
 if(c->state > 0) c->state = 0;
 id = p+3;
 tag = p[2];
 payload = p+7;
 n -= 7;
 func_02066ea0(&b,tag,(unsigned char *)id);
 switch(tag) {
 case 0:
  func_020669c4((int)c,(int)&b,(unsigned char *)payload,n);
  break;
 case 1:
  if(n >= 13 && c->addr_cb != 0) func_02066d44(c,(char *)(payload+n-13));
  func_02066e00(c,&b,payload,n);
  break;
 case 2:
  if(n > 32) n = 32;
  b.b[0] = 5;
  func_020a7368(b.b+b.len,payload,n);
  b.len += n;
  break;
 case 4:
  if(c->state == -1) return;
  for(i=0;i<4;i++) if(id[i] != c->id[i]) return;
  if(n < 2) return;
  c->state = -1;
  c->reply(payload[0],payload+1,c->user);
  return;
 case 6:
  for(i=0;i<4;i++) if(id[i] != c->id[i]) return;
  if(n < 4) return;
  b.b[0] = 7;
  __memcpy(b.b+b.len,payload,4);
  b.len += 4;
  __memcpy(&i,payload,4);
  if(func_020665e0(c,i) == 0) func_02066650(c,(unsigned char *)payload+4,n-4);
  break;
 case 8:
 default:
  return;
 }
 func_02054ca8(c->sock,&b,b.len,0,from,8);
}
