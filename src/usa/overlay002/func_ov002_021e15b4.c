typedef unsigned int u32;
typedef unsigned short u16;
struct E { u32 id:13; u32 side:1; u32 middle:8; u32 index:8; u32 end:2; };
struct S { char pad[0x10]; u32 count1; u32 gap; u32 count2; char pad2[0x244]; struct E first[80]; struct E second[80]; char tail[0x388]; };
extern char data_ov002_022cf09c[];
extern char data_ov002_022cf0a4[];
extern char data_ov002_022cf08c[];
extern int func_0202e1e0(int x);
extern int func_0202df24(int a,int b);
extern int func_ov002_021ca55c(int a,int b);
extern int func_ov002_021ba5ec(int self,int arg1);
extern int func_ov002_021ba668(int side,int id);
extern void func_ov002_021e1830(int a,int b,int c,int d);
extern void func_ov002_021e1324(int a,int idx,int c);
/* Original leaves the unused argument unset. */
extern void func_ov002_021e2a4c();
/* Original leaves the unused argument unset. */
extern void func_ov002_021e2b6c();
void func_ov002_021e15b4(int player,int id,int all,int flag) {
    struct E *q;
    int sum;
    int count=0;
    u32 offset;
    u32 i,j;
    struct E *p;
    struct S *s;
    if (!func_ov002_021ca55c(player,func_0202e1e0(id))) {
        func_ov002_021e1830(player,id,all,flag);
        return;
    }
    sum=func_ov002_021ba5ec(player,(u16)id);
    sum+=func_ov002_021ba668(player,id & 0xffff);
    if (sum==0) return;
    func_ov002_021e2a4c();
    offset=(player & 1)*0x868;
    i=count;
    if (i < *(u32 *)(data_ov002_022cf09c+offset)) {
        s=(struct S *)(data_ov002_022cf08c+offset); p=s->first;
        do {
            if (func_0202df24(p->id,id) && (player ^ p->side)==0) {
                if (all==0 && count!=0) break;
                count++;
                func_ov002_021e1324(player,p->side+(p->index<<1),flag);
            }
            i++; p++;
        } while (i<s->count1);
    }
    j=0;
    if (j < *(u32 *)(data_ov002_022cf0a4+offset)) {
        s=(struct S *)(data_ov002_022cf08c+offset); q=s->second;
        do {
            if (func_0202df24(q->id,id)) {
                if (all==0 && count!=0) break;
                count++;
                func_ov002_021e1324(player,q->side+(q->index<<1),flag);
            }
            j++; q++;
        } while (j<s->count2);
    }
    func_ov002_021e2b6c();
}





