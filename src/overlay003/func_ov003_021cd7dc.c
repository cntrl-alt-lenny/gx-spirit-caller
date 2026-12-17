typedef struct { char pad[0x2c]; int field_2c; } Ctx;
extern void func_ov003_021cedf8(int unused0, int a1, Ctx *self, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
extern int func_0201e7e4(void *p);
extern int func_02034784(void);
extern int func_020a991c(void);
typedef struct { char pad[0x38]; int frame; } System;
typedef struct { char pad[0x44]; int choice[2]; int unk4c; int turn; int remote; } Duel;
extern System data_021040ac;
extern Duel data_ov003_021cf6c0;
typedef struct { Ctx *effect; char pad[0x10]; Ctx *cursor[8]; Ctx *card[14]; } Player;
typedef struct { int unk, state, phase, time, selected, opponent; char pad[0xa8]; Player players[2]; } State;
/* Bank is State viewed from its start, stepped by sizeof(Player) 0x6c: p->cursor is s->players[side].cursor; a Player * walk does not match. */
typedef struct { char pad[0xd4]; Ctx *cursor[8]; Ctx *card[14]; } Bank;
#define DRAW(layer,obj,flag,x,y,on,depth,size) func_ov003_021cedf8(arg,layer,obj,flag,x,y,on,0,depth,size)
void func_ov003_021cd7dc(int arg) {
    State *s=(State *)arg;
    int layer,cursor3,selected3,side2,side3,side4,dist8,distance,cursor,selected;
    Duel *g=&data_ov003_021cf6c0;
    switch (s->state) {
    case 2: {
        int index, i;
        Bank *p = (Bank *)s;
        int x;
        for (side2=0;side2<2;side2++,p=(Bank *)((char *)p+0x6c)) {
            if (side2==0) { layer=2; index=1; } else { layer=1; index=0; }
            for(i=0,x=0x58;i<3;i++) {
                DRAW(layer,p->card[index],0,0x118-s->time*(0x100-x)/16,0xa4,0,0x3400,0xa0);
                if(index!=0) index++; x+=0x38;
            }
        }
        break;
    }
    case 3: {
        int i;
        Bank *p=(Bank *)s;
        int x,layer,index;
        for(side3=0;side3<2;side3++,p=(Bank *)((char *)p+0x6c)) {
            if(side3==0) {selected3=s->selected;layer=2;cursor3=2;index=1;}
            else {index=0;cursor3=index;layer=1;
                if(data_021040ac.frame%30==0) s->opponent=func_020a991c()%3;
                selected3=s->opponent;
            }
            for(i=0,x=0x70;i<3;i++) {
                DRAW(layer,p->card[index],0,x,0xa4,1,0x3400,0xa0);
                if(index!=0)index++; x+=0x38;
            }
            DRAW(layer,p->cursor[cursor3],-1,selected3*0x38+0x70,0xa4,0,0x2000,0x40);
        }
        break;
    }
    case 4: {
        int i;
        Bank *p=(Bank *)s;
        int x,layer,index;
        for(side4=0;side4<2;side4++,p=(Bank *)((char *)p+0x6c)) {
            if(side4==0) {selected=s->selected;layer=2;index=1;cursor=3;}
            else {selected=s->opponent;layer=1;cursor=1;index=0;
                if(func_02034784()!=0 && g->remote==0) {
                    cursor=0;
                    if(data_021040ac.frame%30==0) s->opponent=func_020a991c()%3;
                    selected=s->opponent;
                }
            }
            for(i=0,x=0x70;i<3;i++) {
                DRAW(layer,p->card[index],0,x,0xa4,1,0x3400,0xa0);
                if(index!=0)index++; x+=0x38;
            }
            DRAW(layer,p->cursor[cursor],-1,selected*0x38+0x70,0xa4,0,0x2000,0x40);
        }
        break;
    }
    case 5: {
        int side,i;
        Bank *p=(Bank *)s;
        for(side=0;side<2;side++,p=(Bank *)((char *)p+0x6c)) {
            if(func_02034784()!=0 && g->remote==0) {
                int i,layer,index,x;
                Bank *q;
                int selectedx,cursor,selected;
                if(side==0) {selected=s->selected;layer=2;index=1;cursor=3;}
                else {index=0;cursor=0;layer=1;
                    if(data_021040ac.frame%30==0)s->opponent=func_020a991c()%3;
                    selected=s->opponent;
                }
                selectedx=selected*0x38+0x70;
                q=(Bank *)((char *)s+side*0x6c);
                for(i=0,x=0x70;i<3;i++) {
                    DRAW(layer,q->card[index],0,x,0xa4,1,0x3400,0xa0);
                    if(index!=0)index++;
                    DRAW(layer,q->cursor[cursor],-1,selectedx,0xa4,0,0x2000,0x40);
                    x+=0x38;
                }
                return;
            } else {
                switch(s->phase) {
                case 0: {
                    int x,layer,index,selected;
                    if(side==0) {selected=s->selected;layer=2;index=1;}
                    else {selected=s->opponent;layer=1;index=0;}
                    distance=0xa8-(selected*0x38+0x70);
                    for(i=0,x=0x70;i<3;i++) {
                        if(i==selected) {
                            DRAW(layer,p->card[index],0,0xa8-distance*(16-s->time%16)/16,0xa4,1,0x3400,0xa0);
                        } else {
                            int y;
                            if(side!=0)y=0xa4-(s->time%16)*12;
                            else y=(s->time%16)*4+0xa4;
                            DRAW(layer,p->card[index],0,x,y,1,0x3400,0xa0);
                        }
                        if(index!=0)index++; x+=0x38;
                    }
                    break;
                }
                case 1: {
                    int layer,index,y;
                    if(side==0) {layer=2;index=s->selected+1;} else {layer=1;index=0;}
                    if(side!=0)y=0xa4;else y=(16-s->time%16)*0x84/16+0x20;
                    DRAW(layer,p->card[index],0,0xa8,y,1,0x3400,0xa0);
                    break;
                }
                }
            }
        }
        break;
    }
    case 6: {
        int side;
        Bank *p=(Bank *)s;
        int layer,index,flag,y;
        for(side=0;side<2;p=(Bank *)((char *)p+0x6c),side++) {
            if(side==0) {layer=2;index=g->choice[0]+1;y=4;flag=0;}
            else {layer=1;index=g->choice[1]+4;y=0x88;flag=-1;
                if(func_02034784()!=0 && g->remote==0) {index=0;flag=0;}
            }
            y+=0x1c;
            DRAW(layer,p->card[index],flag,0xa8,y,1,0x3400,0xa0);
        }
        break;
    }
    case 7: {
        if(g->turn!=0) {
            if(g->turn>0) {cursor3=0;layer=2;selected3=4;}
            else if(g->turn<0) {layer=1;cursor3=1;selected3=0x88;}
            if(func_0201e7e4(s->players[cursor3].effect)!=0) {
                DRAW(layer,s->players[cursor3].effect,-1,0xa8,selected3+0x1c,0,0x2800,0x80);
            }
        }
        {
            int i,index,layer,y;
            for(i=0;i<2;i++) {
                if(i==0) {
                    layer=2;y=0x20;
                    if(g->turn==-1)y=s->time*6/8+0x20;
                    index=g->choice[0]+1;
                } else {
                    layer=1;y=0xa4;
                    if(g->turn==1)y=0xa4-s->time*6/8;
                    index=g->choice[1]+1;
                }
                DRAW(layer,s->players[i].card[index],0,0xa8,y,1,0x3400,0xa0);
            }
        }
        break;
    }
    case 8: {
        int side,i;
        Bank *p=(Bank *)s;
        for(side=0;side<2;side++,p=(Bank *)((char *)p+0x6c)) {
            switch(s->phase) {
            case 0: {
                int layer,index,y,flag;
                if(side==0) {layer=2;index=g->choice[0]+1;y=4;flag=0;}
                else {y=0x88;flag=-1;index=g->choice[1]+7;layer=1;}
                DRAW(layer,p->card[index],flag,0xa8,y+0x1c,1,0x3400,0xa0);
                break;
            }
            case 1: {
                int layer,index,y;
                if(side==0) {layer=2;index=s->selected+1;y=(s->time%16)*0x84/16+0x20;}
                else {layer=1;index=0;y=0xa4;}
                DRAW(layer,p->card[index],0,0xa8,y,1,0x3400,0xa0);
                break;
            }
            case 2: {
                int x,layer,index,selected;
                if(side==0) {selected=s->selected;layer=2;index=1;}
                else {selected=s->opponent;layer=1;index=0;}
                dist8=0xa8-(selected*0x38+0x70);
                for(i=0,x=0x70;i<3;i++) {
                    if(i==selected) {
                        DRAW(layer,p->card[index],0,0xa8-dist8*(s->time%16)/16,0xa4,1,0x3400,0xa0);
                    } else {
                        int y;
                        if(side!=0)y=0xa4-(16-s->time%16)*12;
                        else y=(16-s->time%16)*4+0xa4;
                        DRAW(layer,p->card[index],0,x,y,1,0x3400,0xa0);
                    }
                    if(index!=0)index++; x+=0x38;
                }
                break;
            }
            }
        }
        break;
    }
    case 9: {
        int index,layer,y,side;
        if(g->turn==1) {side=0;layer=2;index=g->choice[0]+1;y=4;}
        else {side=1;layer=1;index=g->choice[1]+1;y=0x88;}
        DRAW(layer,s->players[side].card[index],0,0x118-(16-s->time)*0x70/16,y+0x1c,1,0x3400,0xa0);
        break;
    }
    }
}
