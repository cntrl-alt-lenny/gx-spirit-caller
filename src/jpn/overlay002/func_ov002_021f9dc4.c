#include "../game/ov002_duel.h"

struct St { u16 f0; u16 bit:1; u16 field:5; u16 rest:10; u16 pad[2]; u16 id; u16 mask; u16 count; };
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_021ae320(int a,int b);
extern void Ov002_OpenCardList(int a,int b,int c,int d);
extern int *Ov002_GetChosenListCard(void);
extern void func_ov002_021dea38(int a,int b);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int func_ov002_0223b340(int a,int b,int c);
extern int func_ov002_0223b378(int key);
extern int func_ov002_0223b3d4(int key,int idx);
extern int Ov002_EffectFitsSlot(int a0,int a1,int a2);
extern void func_ov002_022592c0(int a,int b,int c);
extern int Ov002_IsTargetPicked(void);
int func_ov002_021f9dc4(struct St *p) {
    switch (data_ov002_022ce1a8.step) {
    case 0:
        func_ov002_021ae320(p->bit,0x1a);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        Ov002_OpenCardList(p->bit,6,p->f0,0);
        func_ov002_021e2a4c();
        data_ov002_022ce1a8.step++;
        return 0;
    case 2:
        p->id = (unsigned)(*Ov002_GetChosenListCard() << 19) >> 19;
        p->mask=0;
        p->count=0;
        func_ov002_021ae320(p->bit,0x12);
        data_ov002_022ce1a8.step++;
        return 0;
    case 3:
        func_ov002_022592c0(p->bit,1,(int)Ov002_EffectFitsSlot);
        data_ov002_022ce1a8.step++;
        return 0;
    case 4:
        if (Ov002_IsTargetPicked()!=0) {
            int idx, base, i, player, id, n;
            id=p->id;
            player=data_ov002_022cf08c.selectedPlayer;
            base=data_ov002_022cf08c.selectedArea;
            idx=data_ov002_022cf08c.selectedIndex;
            n=func_ov002_0223b378(id);

            for (i=0;i<n;i++) {
                if (!(p->mask & (1<<i))) {
                    if (func_ov002_0223b340(func_ov002_0223b3d4(id,i),player,base+idx)!=0) {
                        p->mask |= 1<<i;
                        break;
                    }
                }
            }
            func_ov002_021dea38(player,base+idx);
            p->count++;
            if (p->count >= n-1) {
                data_ov002_022ce1a8.step++;
                return 0;
            }
        }
        data_ov002_022ce1a8.step--;
        return 0;
    case 5:
        func_ov002_021dea38(p->bit,p->field);
        func_ov002_021e2b6c();
        data_ov002_022ce1a8.step++;
        return 0;
    default: return 1;
    }
}
