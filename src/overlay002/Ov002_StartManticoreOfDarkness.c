typedef unsigned short u16;
typedef unsigned int u32;
struct Obj { u16 id; u16 side:1; u16 field:5; u16 rest:10; u16 low:6; u16 index:9; u16 top:1; };
struct State { char pad[0x5b4]; int step; };
struct Pending { char pad[0xd44]; int choice; char gap[0x28]; void *side; int kind; int index; };
struct Player { char pad[0x120]; u32 cards[0x1d2]; };
extern struct State data_ov002_022ce288;
extern struct Pending data_ov002_022d016c;
extern int data_ov002_022cd744[];
extern struct Player data_ov002_022cf16c[];
extern void func_ov002_021ae400(int a,int b);
extern int func_ov002_021ae4bc(int self,int idx);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern void Ov002_QueueCardActivation(int arg0,int arg1,int idx);
extern int func_ov002_021f8a14(u32 a,int b,int c);
extern void Ov002_AiPickTarget(int,int,int (*)(u32,int,int));
extern void func_ov002_022592ec(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_SendHandCardToGrave(void *a,void *b,void *c);
extern int Ov002_SendSlotWithoutSourceId(void *arg0,int arg1,int arg2);
int Ov002_StartManticoreOfDarkness(struct Obj *self) {
    switch(data_ov002_022ce288.step) {
    case 0:
        if(data_ov002_022cd744[self->side] == 1) {
            if(Ov002_CountFaceUpCardsOf(self->side,self->id) != 0)
                data_ov002_022d016c.choice=0;
            else
                data_ov002_022d016c.choice=1;
        } else {
            func_ov002_021ae4bc(250,self->index);
        }
        data_ov002_022ce288.step++;
        return 0;
    case 1:
        if(data_ov002_022d016c.choice == 0) return -1;
        Ov002_QueueCardActivation(self->side,self->field,self->index);
        data_ov002_022ce288.step++;
        return 0;
    case 2:
        func_ov002_021ae400(self->side,0x3a);
        if(data_ov002_022cd744[self->side] == 1)
            Ov002_AiPickTarget(self->side,self->id,func_ov002_021f8a14);
        else
            func_ov002_022592ec((int)func_ov002_021f8a14);
        data_ov002_022ce288.step++;
        return 0;
    case 3:
        if(Ov002_IsTargetPicked() != 0) {
            if(data_ov002_022d016c.kind == 11) {
                Ov002_SendHandCardToGrave(data_ov002_022d016c.side,&data_ov002_022cf16c[(u32)data_ov002_022d016c.side & 1].cards[data_ov002_022d016c.index],0);
            } else {
                Ov002_SendSlotWithoutSourceId(self,(int)data_ov002_022d016c.side,data_ov002_022d016c.kind+data_ov002_022d016c.index);
            }
            return 1;
        }
        data_ov002_022ce288.step--;
        return 0;
    default: return 1;
    }
}

