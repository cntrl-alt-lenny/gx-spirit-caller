#include "game/ov004_core.h"

extern void *func_02034344(void);
extern void func_02034360(void);
extern void *func_0203268c(void);
extern int func_02032f38(char *self,int a1,int a2);
extern int func_02052cdc(void *a,void *b);
extern void func_02094688(const void *src,void *dst,unsigned size);
extern void func_020945f4(void *p,int val,int size);
void func_ov004_021d6468(Ov004Record *out) {
    unsigned char *map=func_02034344();
    int i;
    int count=0;
    Ov004Scene *base=&data_ov004_0220b500;
    Ov004Record *q=data_ov004_0220b500.records;
    for(i=0;i<60;q++,i++) {
        if(map && map[i]) {
            Ov004Record *dst;
            int j=map[i]-1;
            base->records[i].active=0;
            if(base->records[i].time>base->records[j].time) {
                dst=&base->records[j];
                Ov004RecordKey tmp=dst->key;
                base->records[i].wins+=base->records[j].wins;
                base->records[i].losses+=base->records[j].losses;
                base->records[i].draws+=base->records[j].draws;
                func_02094688(q,dst,0x54);
                dst->key=tmp;
                base->records[j].active=1;
            } else {
                base->records[j].wins+=base->records[i].wins;
                base->records[j].losses+=base->records[i].losses;
                base->records[j].draws+=base->records[i].draws;
            }
            base->recordsChanged=1;
        } else if(func_0203268c()) {
            func_02032f38(func_0203268c(),count,(int)q);
            count++;
        }
    }
    for(i=0;i<60;i++) {
        if(!base->records[i].active) {
            for(count=i;count<59;count++) func_02094688(&base->records[count+1],&base->records[count],0x54);
            func_020945f4(&base->records[count],0,0x54);
        }
    }
    func_02034360();
    if(out==0) return;
    for(i=0;i<60;i++) {
        if(func_02052cdc(out,&base->records[i])) {
            out->wins=base->records[i].wins;
            out->losses=base->records[i].losses;
            out->draws=base->records[i].draws;
            out->unk4c=base->records[i].unk4c;
            func_02094688(out,&base->records[i],0x54);
            return;
        }
    }
}
