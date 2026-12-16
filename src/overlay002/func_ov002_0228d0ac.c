typedef unsigned int u32;
typedef struct { u32 id:13; u32 rest:19; u32 pad[3]; u32 flags; } Slot;
typedef struct { u32 id:13; u32 rest:19; } Card;
typedef struct { u32 pad0[3]; u32 count; char pad1[0x20]; Slot slot[11]; char pad2[0x14]; Card deck[80]; char tail[0x608]; } State;
extern State data_ov002_022cf16c[];
extern unsigned int func_ov002_021b00d0(unsigned int x);
extern unsigned int func_0202b890(int id);
extern unsigned int func_0202b8a8(int id);
extern int func_0203058c(int i);
extern int func_ov002_021b9ecc(int player, int slot);
extern int func_ov002_021c10e8(int player, int slot, int mode);
/* The existing void definition discards the return tested by this caller. */
extern int func_ov002_021b30ac(int arg0, int arg1, int arg2);
extern void func_ov002_0227b090(int arg, int i, int b);
extern int func_ov002_022815a4(int id, int flag);
extern int func_ov002_0228c584(int player, unsigned int mask, int attack, int defense);
extern int func_ov002_0228cb48(int i, unsigned int mask);
int func_ov002_0228d0ac(int player, u32 mask, int limit) {
    int list[11];
    int info[11];
    u32 excluded = 0;
    int baseShift = player << 4;
    int slot;
    u32 k;
    int i, shift, j, temp, id, result;
    int b;
    int count = 0;


    i = 0;
    shift = baseShift;
    for (; i<=10; i++) {
        if (mask & (1 << shift)) { list[count] = i; count++; }
        shift++;
    }
    for (i=count-1; i>0; i--) {
        j=func_ov002_021b00d0(i+1);
        temp=list[i]; list[i]=list[j]; list[j]=temp;
    }
    for (i=0; i<count; i++) {
        int slot=list[i];
        if (player != func_ov002_021c10e8(player,slot,1)) return slot;
    }
    for (b=0; b<count; b++) {
        slot=list[b];
        if (!((data_ov002_022cf16c[player & 1].slot[slot].flags >> 6)&1)) {
            switch (func_ov002_021b9ecc(player,slot)) {
            case 0x1521: case 0x1798: case 0x17e8: case 0x17e9: case 0x1873: case 0x1874:
                for (k=0; k<data_ov002_022cf16c[player & 1].count; k++) {
                    id=data_ov002_022cf16c[player & 1].deck[k].id;
                    if ((int)func_0202b8a8(id)>=7 && !func_0203058c(id)) {
                        id=func_0202b890(id);
                        if ((u32)id==func_0202b890(func_ov002_021b9ecc(player,slot))) return slot;
                    }
                }
            }
        }
    }
    for (i=0; i<count; i++) {
        int slot=list[i];
        switch (data_ov002_022cf16c[player & 1].slot[slot].id) {
        case 0xfd6: case 0x11e4: case 0x14f3: case 0x163f: case 0x1a8e: return slot;
        }
    }
    for (i=0; i<count; i++) {
        int slot=list[i];
        if (func_ov002_021b30ac(player,slot,0x149d)) return slot;
        if (func_ov002_021b30ac(player,slot,0x1286)) return slot;
        if (func_ov002_021b30ac(player,slot,0x13f3)) return slot;
        if (func_ov002_021b30ac(player,slot,0x14b2)) return slot;
    }
    for (i=0; i<count; i++) {
        int slot=list[i];
        if (func_ov002_022815a4(data_ov002_022cf16c[player & 1].slot[slot].id,0)) excluded |= 1 << (slot+baseShift);
    }
    result=func_ov002_0228c584(player,mask^excluded,-1,-1);
    if (limit) {
        if (result>=0) {
            func_ov002_0227b090(player,result,(int)info);
            if ((info[5]>info[6]?info[5]:info[6]) <= 0x578) return result;
        }
        return -1;
    }
    if (result<0) result=func_ov002_0228cb48(player,mask);
    return result;
}
