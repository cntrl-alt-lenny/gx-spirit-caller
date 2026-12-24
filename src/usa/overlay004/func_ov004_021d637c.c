#include "../game/ov004_core.h"
#include <nitro/mi.h>

extern void *func_020342f4(void);
extern void func_02034310(void);
extern void *func_02032638(void);
extern int func_02032ee4(char *self,int a1,int a2);
extern int DWC_IsEqualFriendData(void *a,void *b);
extern void func_02094688(const void *src,void *dst,unsigned size);
void func_ov004_021d637c(Ov004Record *out) {
    unsigned char *map=func_020342f4();
    int i;
    int count=0;
    /* p and other are the scene moved on by whole records, so that p->records[0] is records[i].
     * records[i] and records[map[i] - 1] themselves do not match in the first loop. */
    Ov004Scene *p;
    Ov004Scene *base=&data_ov004_0220b2a0;
    Ov004Record *q=base->records;
    p=base;
    for(i=0;i<60;p=(Ov004Scene *)((Ov004Record *)p+1),q++,i++) {
        if(map && map[i]) {
            Ov004Record *dst;
            Ov004Scene *other=(Ov004Scene *)((Ov004Record *)base+(map[i]-1));
            p->records[0].isUsed=0;
            if(p->records[0].lastMet>other->records[0].lastMet) {
                dst=&other->records[0];
                Ov004RecordKey tmp=dst->key;
                p->records[0].wins+=other->records[0].wins;
                p->records[0].losses+=other->records[0].losses;
                p->records[0].draws+=other->records[0].draws;
                func_02094688(q,dst,0x54);
                dst->key=tmp;
                other->records[0].isUsed=1;
            } else {
                other->records[0].wins+=p->records[0].wins;
                other->records[0].losses+=p->records[0].losses;
                other->records[0].draws+=p->records[0].draws;
            }
            base->recordsChanged=1;
        } else if(func_02032638()) {
            func_02032ee4(func_02032638(),count,(int)q);
            count++;
        }
    }
    for(i=0;i<60;i++) {
        if(!base->records[i].isUsed) {
            for(count=i;count<59;count++) func_02094688(&base->records[count+1],&base->records[count],0x54);
            MI_CpuFill8(&base->records[count],0,0x54);
        }
    }
    func_02034310();
    if(out==0) return;
    for(i=0;i<60;i++) {
        if(DWC_IsEqualFriendData(out,&base->records[i])) {
            out->wins=base->records[i].wins;
            out->losses=base->records[i].losses;
            out->draws=base->records[i].draws;
            out->unk4c=base->records[i].unk4c;
            func_02094688(out,&base->records[i],0x54);
            return;
        }
    }
}
