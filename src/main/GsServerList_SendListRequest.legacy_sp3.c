typedef unsigned int u32;
struct S {
 int state; char pad4[8]; char name[0x24]; char name2[0x44]; char key[8]; char *mem; int pos;
 char pad84[0x420]; int f4a4; char pad4a8[8]; int socket; int f4b4; int f4b8;
 char pad4bc[0x108]; u32 flags; int f5c8;
};
struct P { unsigned char *cur; };
struct Two { unsigned char a,b; };
extern char data_02101db0[], data_02101dd8[], data_02101df8[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int func_020aaddc(const char *s);
extern int GsServerList_ConnectToListServer(struct S *ctx);
extern void func_0206aea0(struct S *p);
extern void GsServerList_Disconnect(struct S *p);
extern void func_0206b048(struct P *p,int ch,int *counter);
extern void func_0206afec(unsigned char **a0,int a1,int *a2);
extern void func_0206b06c(char **pdst,char *src,int *padv);
extern void func_0206afb8(unsigned char **dst, const void *src, int size, int *total);
extern int func_02054cf8(int sock, const void *buf, int len, int flags);
extern void *GsMem_Alloc(int size);
extern void *__memcpy(void *dst,const void *src,unsigned long n);
int GsServerList_SendListRequest(struct S *p,char *a,char *b,u32 flags,int extra) {
 unsigned char buffer[0x300];
 int size;
 unsigned char *cur;
 unsigned short len;
 int result;
 if(p->state != 1) Assert_Fail(data_02101dd8,data_02101db0,0,0x20a);
 if(a == 0) a = data_02101df8;
 if(b == 0) b = data_02101df8;
 if((u32)func_020aaddc(a) > 0x100) return 6;
 if((u32)func_020aaddc(b) > 0x100) return 6;
 result = GsServerList_ConnectToListServer(p);
 if(result != 0) return result;
 p->flags = flags;
 func_0206aea0(p);
 size = 2;
 cur = buffer+2;
 func_0206b048((struct P *)&cur,0,&size);
 func_0206b048((struct P *)&cur,1,&size);
 func_0206b048((struct P *)&cur,3,&size);
 func_0206afec(&cur,p->f4b8,&size);
 func_0206b06c((char **)&cur,p->name,&size);
 func_0206b06c((char **)&cur,p->name2,&size);
 func_0206afb8(&cur, p->key, 8, &size);
 func_0206b06c((char **)&cur,b,&size);
 func_0206b06c((char **)&cur,a,&size);
 func_0206afec(&cur, ((flags >> 24)&0xff) | ((flags >> 8)&0xff00) | ((flags << 8)&0xff0000) | ((flags << 24)&0xff000000), &size);
 if(p->flags & 8) func_0206afec(&cur,p->f4a4,&size);
 if(p->flags & 0x80) func_0206afec(&cur,extra,&size);
 len = (((unsigned short)size >> 8)&0xff) | (((unsigned short)size << 8)&0xff00);
 __memcpy(buffer,&len,2);
 if(func_02054cf8(p->socket,buffer,size,0) <= 0) { GsServerList_Disconnect(p); return 3; }
 p->state = 3;
 p->f5c8 = 0;
 if(p->mem == 0) {
 p->mem = GsMem_Alloc(0x1000);
 if(p->mem == 0) return 5;
 p->pos = 0;
 }
 return 0;
}



