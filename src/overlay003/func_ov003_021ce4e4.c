typedef struct { char pad[0x2c]; int field_2c; } Ctx;
extern void func_ov003_021cedf8(int unused0, int a1, Ctx *self, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
extern void func_ov003_021ceb84(int unused, int screen, int kind, int palette, int x);
extern char data_ov003_021cf6c0[];
typedef struct { Ctx *item[8]; Ctx *cursor[8]; } Player;
typedef struct { int unk, state, sub, timer; char pad[0x30]; Player players[2]; } Scene;
void func_ov003_021ce4e4(Scene *p) {
    int cursor11, cursor, selected;
    char *s = data_ov003_021cf6c0;
    switch (p->state) {
    case 10: {
        int screen, side, index, i;
        if (*(int *)(s + 0x50) < 0) {screen=1; side=1; index=2;}
        else {side=0; index=0; cursor11=0; screen=2;}
        for (i=0; i<2; i++) {
            func_ov003_021cedf8((int)p,screen,p->players[side].item[index],0,0x100-p->timer*0xa0/16,0x90+i*0x18,1,1,0x4c00,0xc0);
            func_ov003_021ceb84((int)p,side,i,10,0x100-p->timer*0xa0/16);
        }
        break;
    }
    case 11: {
        int side, screen, i, flag, y, x, index;
        if (*(int *)(s+0x50)<0) {screen=1; index=2; side=1; cursor11=2; selected=1-*(int *)(s+0x4c);}
        else {side=0; selected=*(int *)(s+0x4c); index=0; cursor11=0; screen=2;}

        for(i=0,y=0x90;i<2;i++) {
            flag=selected==i;
            x=0x70-(flag<<4);
            func_ov003_021cedf8((int)p,screen,p->players[side].item[index+flag],0,x,y,1,1,0x4c00,0xc0);
            func_ov003_021ceb84((int)p,side,i,flag?11:10,x);
            y+=0x18;
        }
        func_ov003_021cedf8((int)p,screen,p->players[side].cursor[cursor11],-1,0x5f,0x8f+selected*0x18,0,1,0x5600,0x100);
        break;
    }
    case 12:
        switch(p->sub) {
        case 0: {
            int i, y, screen, side, index, flag;
            if (*(int *)(s+0x50)<0) {selected=1-*(int *)(s+0x4c); screen=1; side=1; index=2; cursor=3;}
            else {side=0;selected=*(int *)(s+0x4c);index=0;screen=2;cursor=1;}
            for(i=0,y=0x90;i<2;i++) {
                flag=selected==i;
                func_ov003_021cedf8((int)p,screen,p->players[side].item[index+flag],0,flag?0x60:0x70+p->timer*8,y,1,1,0x4c00,0xc0);
                func_ov003_021ceb84((int)p,side,i,flag?11:10,flag?0x60:0x70+p->timer*8);
                y+=0x18;
            }
            func_ov003_021cedf8((int)p,screen,p->players[side].cursor[cursor],-1,0x5f,0x8f+selected*0x18,0,1,0x5600,0x100);
            break;
        }
        case 1: {
            int y,screen,side,index,selected;
            if (*(int *)(s+0x50)<0) {selected=1-*(int *)(s+0x4c);side=1;screen=1;index=3;}
            else {selected=*(int *)(s+0x4c);side=0;screen=2;index=1;}
            y=selected*0x18;
            func_ov003_021cedf8((int)p,screen,p->players[side].item[index],0,0x60,y+0x90,1,1,0x4c00,0xc0);
            func_ov003_021ceb84((int)p,side,selected,11,0x60);
            func_ov003_021cedf8((int)p,screen,p->players[side].cursor[index],0,0x5f,y+0x8f,0,1,0x5600,0x100);
            side=1-side;
            screen=screen==1?2:1;
            index=index==3?1:3;
            selected=1-selected;
            func_ov003_021cedf8((int)p,screen,p->players[side].item[index],0,0x100-(p->timer%16)*0xa0/16,0x90+selected*0x18,1,1,0x4c00,0xc0);
            func_ov003_021ceb84((int)p,side,selected,11,0x100-(p->timer%16)*0xa0/16);
            break;
        }
        }
        break;
    case 13: case 14: case 15: {
        int screen,side,index,selected;
        if (*(int *)(s+0x50)<0) {selected=1-*(int *)(s+0x4c);side=1;screen=1;index=3;}
        else {selected=*(int *)(s+0x4c);side=0;screen=2;index=1;}
        func_ov003_021cedf8((int)p,screen,p->players[side].item[index],0,0x60,selected*0x18+0x90,1,1,0x4c00,0xc0);
        func_ov003_021ceb84((int)p,side,selected,11,0x60);
        screen=screen==1?2:1;
        side=1-side;
        index=index==3?1:3;
        selected=1-selected;
        func_ov003_021cedf8((int)p,screen,p->players[side].item[index],0,0x60,selected*0x18+0x90,1,1,0x4c00,0xc0);
        func_ov003_021ceb84((int)p,side,selected,11,0x60);
        break;
    }
    }
}
