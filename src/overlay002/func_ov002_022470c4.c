typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 id:13; u32 bit:1; u32 pad:8; u32 hi:8; u32 rest:2; } Card;
typedef struct { Card card; char pad4[4]; u16 f8; char pada[10]; } Entry;
typedef struct { char pad0[0xc]; u32 count; char pad10[0x20]; Entry cards[5]; char pad94[0x8c]; Card hand[466]; } Player;
typedef struct { u16 id; u16 side:1; u16 flags:15; u16 x4; u16 x6; u16 card; u16 count; } Arg;
typedef struct { char pad[0x494]; unsigned int pos; u16 used[128]; char pad2[0x14]; int target; int budget; } State;
extern Card data_ov002_022cacc0[];
extern State data_ov002_022ce288;
extern Player data_ov002_022cf16c[];
extern char data_ov002_022cf178[];
extern char data_ov002_022cf1a4[];
extern int func_0202e234(int x);
extern int func_ov002_021bc288(int a,int b);
extern int func_ov002_021bc6c4(int arg0);
extern int func_ov002_021bc8c8(int self,int player,int slot);
extern int func_ov002_021c1d28(int a,int b,int c);
extern int func_ov002_021c38c4(int side,int index);
extern int func_ov002_021c3ae4(int arg0,int arg1);
/* Original call sites explicitly supply only two arguments. */
extern int func_ov002_021c84e0();
extern int func_ov002_02247670(int *arr,int n,int target,int budget);
int func_ov002_022470c4(Arg *arg,int side,int type,int slot) {
    int index;
    int id = data_ov002_022cacc0[arg->card].id;
    int target = data_ov002_022ce288.target;
    int total;
    int budget = data_ov002_022ce288.budget;
    int value;
    int n;
    int i,j,k;
    int values[42];
    if (type == 11) {
        Card *p = data_ov002_022cf16c[side & 1].hand;
        int cid = p[slot].id;
        index = p[slot].hi*2 + p[slot].bit;
        value = func_ov002_021c38c4(side,index);
        if (side != arg->side) return 0;
        if (arg->count == 0) {
            if (func_ov002_021bc6c4(arg->side)<0) return 0;
        }
        if (func_0202e234(cid)==0) return 0;
        if (cid == id) {
            if (func_ov002_021c3ae4(side,(u16)cid)<2) return 0;
        }
    } else {
        if (type+slot <= 4) {
            /* &data_ov002_022cf16c[side&1].cards[type+slot].card: the member form does not match. */
            Card *p=(Card *)((char *)data_ov002_022cf16c+(side&1)*0x868+0x30+(type+slot)*20);
            index=p->hi*2+p->bit;
            value=func_ov002_021c84e0(side,type+slot);
            if (func_ov002_021bc8c8(arg->side,side,type+slot)==0) return 0;
            if (func_ov002_021c1d28(side,type+slot,0)!=0) return 0;
            if (side != arg->side) {
                if (*(u16 *)(data_ov002_022cf1a4+(side&1)*0x868+(type+slot)*20)==0) return 0;
            }
            if (arg->count == 0) {
                if (func_ov002_021bc6c4(arg->side)<0) {
                    if (side != arg->side || func_ov002_021bc288(side,type+slot)==0) return 0;
                }
            }
        } else return 0;
    }
    if (value == 0) return 0;
    for (i=0;i<arg->count;i++) {
        if (index == data_ov002_022ce288.used[(data_ov002_022ce288.pos+i)&127]) return 0;
    }
    if (arg->id==0x1698 || arg->id==0x1716 || arg->id==0x19d9) budget=1;
    if (value>=target) {
        if (value<target+budget) return 1;
    }
    if (budget>=value) budget=value;
    target-=value;
    n=0;
    i=0;
    /* The loop reads hand[i].id and the row's count as byte offsets: the member forms do not match. */
    if (i<*(u32 *)(data_ov002_022cf178+(arg->side&1)*0x868)) do {
        int cid=((Card *)((char *)data_ov002_022cf16c+(arg->side&1)*0x868+0x120))[i].id;
        int idx;
        if (type==11 && slot==i) continue;
        if (func_0202e234(cid)==0) continue;
        if (cid==id) { id=-1; continue; }
        idx=data_ov002_022cf16c[arg->side & 1].hand[i].hi*2+data_ov002_022cf16c[arg->side & 1].hand[i].bit;
        for (j=0;j<arg->count;j++) {
            if (idx==data_ov002_022ce288.used[(data_ov002_022ce288.pos+j)&127]) { idx=0; break; }
        }
        if (idx!=0 && n<42) values[n++]=func_ov002_021c38c4(arg->side,idx);
    } while (++i<*(u32 *)((char *)data_ov002_022cf16c+(arg->side&1)*0x868+0xc));
    total=type+slot;
    for (j=0;j<2;j++) {
        for (k=0;k<5;k++) {
            if (func_ov002_021bc8c8(arg->side,j,k)==0) continue;
            if (func_ov002_021c1d28(j,k,0)!=0) continue;
            if (side==j && k==total) continue;
            if (side!=j && data_ov002_022cf16c[j & 1].cards[k].f8==0) continue;
            index=data_ov002_022cf16c[j & 1].cards[k].card.hi*2+data_ov002_022cf16c[j & 1].cards[k].card.bit;
            for (i=0;i<arg->count;i++) {
                if (index==data_ov002_022ce288.used[(data_ov002_022ce288.pos+i)&127]) { index=0; break; }
            }
            if (index!=0 && n<42) values[n++]=func_ov002_021c84e0(j,k);
        }
    }
    return func_ov002_02247670(values,n-1,target,budget);
}
