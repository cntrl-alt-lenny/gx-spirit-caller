typedef unsigned int u32;
struct Entry { u32 id:13; u32 flag:1; u32 mid:8; u32 high:8; u32 tail:2; u32 pad; unsigned short active; unsigned short pad2; u32 pad3; u32 flags; };
struct View { char pad[0x38]; unsigned short active; unsigned short pad2; u32 pad3; u32 flags; };
extern char data_ov002_022cf08c[];
extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_GetSlotCounterBelowLimit(int player, int idx);
extern int Ov002_CountFaceUpCards(int arg0);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_021d9054(int arg0, int arg1, int arg2);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern void Ov002_QueueSetSlotFlag(int arg0, int arg1, int arg2, int arg3);
void func_ov002_02253dbc(int a, int b) {
    int i,j, enabled;
    struct View *p;
    struct Entry *q;
    for(i=0;i<2;i++) {
        p=(struct View *)(data_ov002_022cf08c+(i&1)*0x868);
        q=(struct Entry *)((char *)p+0x30);
        for(j=0;j<5;j++) {
            if(Ov002_GetSlotCardId(i,j)==0x1009 && p->active!=0 && (((p->flags>>1)|(p->flags>>2))&1)==0) {
                if(Ov002_CountFaceUpCards(0xff9)!=0) {
                    enabled=((p->flags>>6)&1)==0;
                    if(enabled && ((p->flags>>5)&1)==0) {
                        Ov002_QueueCardActivation(i,j,q->high*2+q->flag);
                        Ov002_QueueSetSlotFlag(i,j,5,1);
                    }
                    if(i==a && Ov002_GetSlotCounterBelowLimit(i,j)<4) {
                        func_ov002_021d9054(i,j,1);
                        if(enabled && b==0) {
                            Ov002_QueueCardActivation(i,j,q->high*2+q->flag);
                            Ov002_QueueAddSlotEffect(i,j,0x1009,3,0);
                        }
                    }
                } else {
                    Ov002_QueueSetSlotFlag(i,j,5,0);
                    Ov002_QueueRemoveSlotEffect(i,j,0x1009,1);
                    func_ov002_021d9054(i,j,0);
                }
            }
            p=(struct View *)((char *)p+20);
            q++;
        }
    }
}

