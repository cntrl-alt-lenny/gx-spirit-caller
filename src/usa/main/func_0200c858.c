typedef struct { int m[12]; } Mtx;
struct s_020115a8 { int a,z0,z1,z2,b,z3,z4,z5,c,z6,z7,z8; };
typedef struct { int m00,m01,m02,m03,m10,m11,m12,m13,m20,m21,m22,m23; } mtx33_t;
typedef struct {
 char pad[0x41]; signed char parent,child; char pad43[5];
 int sx,sy,sz; unsigned short rx,ry,rz; short pad5a; int tx,ty,tz;
} Node;
typedef struct {
 char pad[8]; Node *nodes; int *indices; Mtx *matrices; char pad14[12];
 int count; char pad24[12]; int shift;
} Obj;
extern Mtx data_021882e8[],data_02186ae8[],data_0218b2e8[],data_02189ae8[];
extern Mtx data_02186a50;
extern void func_0201115c(Mtx *src,Mtx *dst);
extern void func_020111c8(Mtx *,Mtx *,Mtx *);
extern void func_020110e4(int *p,int shift);
extern void func_0201158c(struct s_020115a8 *p,int v1,int v2,int v3);
extern void func_020115c4(mtx33_t *m,int tx,int ty,int tz);
extern void func_02011604(int *m,int angle);
extern void func_0201166c(int *m,int angle);
extern void func_020116d0(int *m,int angle);
extern void func_0208e338(void *m);
void func_0200c858(Obj *obj,int idx,Mtx *a,Mtx *b) {
 char *baseB;
 Mtx *baseA;
 Node *n;
 int matrixOffset, i;
 Mtx *baseD;

 if (!obj) return;
 i=idx*0x68;
 n=(Node *)((char *)obj->nodes+i);
 if (!n) return;
 matrixOffset=idx*0x30;
 baseA=data_021882e8;
 baseB=(char *)data_02186ae8;
 func_0201115c(a,(Mtx *)((char *)baseA+matrixOffset));
 func_0201115c(b,(Mtx *)(baseB+matrixOffset));
 func_0201115c(a,(Mtx *)((char *)data_0218b2e8+matrixOffset));
 baseD=data_02189ae8;
 func_0201115c(b,(Mtx *)((char *)baseD+matrixOffset));
 if (n->tx || n->ty || n->tz) {
  func_020115c4((mtx33_t *)&data_02186a50,n->tx,n->ty,n->tz);
  func_020111c8((Mtx *)((char *)baseA+matrixOffset),&data_02186a50,(Mtx *)((char *)baseA+matrixOffset));
 }
 if (n->rz) {
  func_020116d0(data_02186a50.m,n->rz);
  func_020111c8((Mtx *)((char *)baseA+matrixOffset),&data_02186a50,(Mtx *)((char *)baseA+matrixOffset));
  func_020111c8((Mtx *)(baseB+matrixOffset),&data_02186a50,(Mtx *)(baseB+matrixOffset));
 }
 if (n->ry) {
  func_0201166c(data_02186a50.m,n->ry);
  func_020111c8((Mtx *)((char *)baseA+matrixOffset),&data_02186a50,(Mtx *)((char *)baseA+matrixOffset));
  func_020111c8((Mtx *)(baseB+matrixOffset),&data_02186a50,(Mtx *)(baseB+matrixOffset));
 }
 if (n->rx) {
  func_02011604(data_02186a50.m,n->rx);
  func_020111c8((Mtx *)((char *)baseA+matrixOffset),&data_02186a50,(Mtx *)((char *)baseA+matrixOffset));
  func_020111c8((Mtx *)(baseB+matrixOffset),&data_02186a50,(Mtx *)(baseB+matrixOffset));
 }
 if (n->sx!=0x1000 || n->sy!=0x1000 || n->sz!=0x1000) {
  func_0201158c((struct s_020115a8 *)&data_02186a50,n->sx,n->sy,n->sz);
  func_020111c8((Mtx *)((char *)baseA+matrixOffset),&data_02186a50,(Mtx *)((char *)baseA+matrixOffset));
 }
 i=idx*0x68;
 n=(Node *)((char *)obj->nodes+i);
 if (!n) return;
 if (n->parent!=-1) func_0200c858(obj,n->parent,(Mtx *)((char *)baseA+matrixOffset),(Mtx *)(baseB+matrixOffset));
 if (!obj->matrices) {
  for(i=0;i<obj->count;i++) {
   if(idx==obj->indices[i]) {
    *(volatile int *)0x04000440=2;
    func_0208e338((Mtx *)(baseB+matrixOffset));
    *(volatile int *)0x0400044c=i;
    *(volatile int *)0x04000440=1;
    func_020110e4(((Mtx *)((char *)baseA+matrixOffset))->m,obj->shift);
    func_0208e338((Mtx *)((char *)baseA+matrixOffset));
    *(volatile int *)0x0400044c=i;
    break;
   }
  }
 } else {
  for(i=0;i<obj->count;i++) {
   if(idx==obj->indices[i]) {
    func_020110e4(((Mtx *)((char *)baseA+matrixOffset))->m,obj->shift);
    i*=2;
    func_0201115c((Mtx *)((char *)baseA+matrixOffset),&obj->matrices[i]);
    func_0201115c((Mtx *)(baseB+matrixOffset),&obj->matrices[i+1]);
    break;
   }
  }
 }
 if(n->child!=-1) func_0200c858(obj,n->child,(Mtx *)((char *)data_0218b2e8+matrixOffset),(Mtx *)((char *)baseD+matrixOffset));
}







