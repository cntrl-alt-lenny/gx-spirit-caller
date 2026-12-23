typedef unsigned short u16;
typedef struct { u16 id; u16 side:1; u16 rest:15; u16 flag:1; u16 rest2:15; u16 pad[3]; u16 level; } Card;
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;
typedef struct { unsigned int id:13; unsigned int rest:19; u16 pad; u16 state; u16 active; char tail[10]; } Slot;
typedef struct { char pad[0x30]; Slot rows[5]; char tail[2004]; } Player;
typedef struct { u16 v; char pad[18]; } Row16;
typedef struct { Row16 rows[107]; char tail[12]; } Side16;
extern Player data_ov002_022cf08c[];
extern Side16 data_ov002_022cf0c2[];
extern Side16 data_ov002_022cf0c4[];
extern int func_0202e2a4(int unused0);
extern int func_0202e2ec(int unused0);
extern int func_0202e3d8(int x);
extern int func_0202e810(int id);
extern int func_0202ea74(int id);
extern int func_0202effc(int x);
extern int func_ov002_021b8fc8(int arg0,int arg1);
extern int func_ov002_021b9dec(int a,int b);
extern int func_ov002_021ba024(int a,int b,int c);
extern int func_ov002_021bc7e8(int self,int player,int slot);
extern int func_ov002_021be3c0(int a,int b,int c);
extern int func_ov002_021bfe70(int a,int b);
extern int func_ov002_021c1d64(Card021c1e44 *a0,int a1,int a2);
extern int func_ov002_021c1e10(Card *card,int side,int slot);
extern int func_ov002_021c8390(int a,int b);
extern int func_ov002_021c8400(int player, int slot);
extern int func_ov002_021c8860(int player, int slot);
int func_ov002_021ed514(Card *self,int player,int idx) {
    int id = data_ov002_022cf08c[player & 1].rows[idx].id;
    if(player!=self->side) return 0;
    if(idx>=5) return 0;
    if(data_ov002_022cf0c4[player & 1].rows[idx].v==0) return 0;
    if(id==0) return 0;
    if(func_ov002_021c1e10(self,player,idx)==0) return 0;
    if(func_ov002_021c1d64((Card021c1e44 *)self,player,idx)!=0) return 0;
    switch(self->id) {
    case 0x1475:
        if(func_ov002_021ba024(player,idx,0xfbc)!=0) return 1;
        if(func_ov002_021c8860(player,idx)==0x13) return 1;
        break;
    case 0x14fc: return func_ov002_021ba024(player,idx,0x1414);
    case 0x15f7: return func_0202e2ec(id);
    case 0x15ff:
        if(func_ov002_021c8860(player,idx)==0x12 && func_ov002_021c8400(player,idx)>=7 && func_ov002_021be3c0(player,idx,1)!=0) return 1;
        return 0;
    case 0x169b: return func_ov002_021ba024(player,idx,0x1691);
    case 0x16a2: return func_0202e3d8(func_ov002_021b9dec(player,idx));
    case 0x175d: {
        int type=func_ov002_021c8860(player,idx);
        switch(type) { case 7: case 15: return 1; }
        return 0;
    }
    case 0x179f:
        if(func_ov002_021b8fc8(player,idx)!=0 && func_0202e2a4(id)==0 && func_ov002_021bc7e8(player,player,idx)!=0) return 1;
        return 0;
    case 0x17b8:
        if(func_ov002_021b8fc8(player,idx)!=0 && func_ov002_021c8400(player,idx)<=2 && func_0202e2a4(id)==0 && func_ov002_021bc7e8(player,player,idx)!=0) return 1;
        return 0;
    case 0x17f6: return func_ov002_021ba024(player,idx,0xff8);
    case 0x17ff: return func_0202e810(func_ov002_021b9dec(player,idx));
    case 0x1819:
        if(data_ov002_022cf0c2[player & 1].rows[idx].v!=0) return 0;
        return func_ov002_021c8860(player,idx)==0x12;
    case 0x1889: return func_ov002_021c8860(player,idx)==0xb;
    case 0x1890: {
        int i;
        for(i=0;i<=4;i++) {
            if(i==idx) continue;
            if(data_ov002_022cf08c[player & 1].rows[i].id!=0 && data_ov002_022cf08c[player & 1].rows[i].active!=0 && data_ov002_022cf08c[player & 1].rows[i].state==0) return 1;
        }
        return 0;
    }
    case 0x1893:
        if(func_ov002_021bfe70(player,idx)==0) return 0;
        if(self->flag) return 1;
        if(func_ov002_021c8860(player,idx)==2 && func_ov002_021c8390(player,idx)<=2000) return 1;
        return 0;
    case 0x18cb: return func_ov002_021c8400(player,idx)<self->level;
    case 0x195b: return func_ov002_021ba024(player,idx,0x18a6);
    case 0x19ab: return func_0202ea74(func_ov002_021b9dec(player,idx));
    case 0x19dc: return func_0202e2a4(id)==0;
    case 0x1a32: return func_ov002_021ba024(player,idx,0x1a1c);
    case 0x1abb: return func_0202effc(func_ov002_021b9dec(player,idx));
    }
    return 0;
}
