/* The ritual summons: which monster a ritual card may summon, which cards may
 * be offered for it, and the steps of the ritual itself. The table of ritual
 * monsters belongs to this file: only these functions use it, and four of
 * them walk it. */
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct {
    u32 id : 13;       /* the monster */
    u32 ritual : 13;   /* the ritual card that summons it */
    u32 level : 6;
} Ritual;

typedef struct { u32 id : 13; u32 side : 1; u32 : 8; u32 index : 8; u32 : 2; } Card;
typedef struct { Card card; char pad4[4]; u16 faceUp; char pada[10]; } Entry;
typedef struct {
    char pad0[12];
    u32 count;
    char pad10[32];
    Entry entries[12];
    Card hand[80];
    char pad260[1544];
} Player;
typedef struct { u32 count; char pad4[2148]; } PlayerCount;
typedef struct {
    struct { u16 faceUp; char pad2[18]; } entries[12];
    char padf0[1912];
} PlayerFaceUp;   /* the .faceUp fields of the entries, under their own symbol */

typedef struct {
    u16 id;
    u16 side : 1; u16 : 15;
    u16 : 2; u16 blocked : 1; u16 : 13;
    u16 pad6;
    u16 index;         /* the chosen entry of the table */
    u16 count;         /* cards offered so far */
    u16 flags;
} Request;

typedef struct {
    char pad0[0x48c];
    Request *request;
    char pad490[4];
    u32 start;
    u16 ring[128];
    char pad598[0x10];
    int state, remaining, minimum;
} Game;
typedef struct { char pad[0xd70]; int side, kind, index; } Selection;
typedef struct { int pad, side; } Owner;

Ritual data_ov002_022cacc0[29] = {
    { 4362, 4679, 7 },
    { 4366, 4677, 8 },
    { 4370, 4676, 8 },
    { 4371, 4680, 6 },
    { 4707, 4682, 6 },
    { 4708, 4683, 6 },
    { 4710, 4685, 7 },
    { 4715, 4700, 7 },
    { 4716, 4698, 8 },
    { 4722, 4703, 7 },
    { 4723, 4702, 8 },
    { 4724, 4706, 7 },
    { 4725, 4705, 6 },
    { 4728, 4727, 8 },
    { 4737, 4802, 1 },
    { 5094, 5103, 8 },
    { 5175, 5176, 8 },
    { 5185, 5186, 6 },
    { 5600, 5601, 4 },
    { 5697, 5721, 8 },
    { 5781, 5783, 7 },
    { 5782, 5785, 8 },
    { 6342, 6351, 8 },
    { 6343, 6350, 3 },
    { 6612, 6617, 8 },
    { 6613, 6617, 8 },
    { 6991, 6997, 6 },
    { 6992, 6998, 6 },
    { 0, 0, 0 },
};

extern Game data_ov002_022ce288;
extern Selection data_ov002_022d016c;
extern Owner data_ov002_022cd73c;
extern int data_ov002_022cd744[];
extern Player data_ov002_022cf16c[];
extern PlayerCount data_ov002_022cf178[];
extern PlayerFaceUp data_ov002_022cf1a4[];
extern u16 data_ov002_022ce720[];

extern int Card_IsMonster(int x);
extern int Card_IsToken(int unused0);
extern void func_ov002_021ae400(int a, int b);
extern int func_ov002_021ae78c(int x, int y);
extern void func_ov002_021b0c04(int self, int arg1);
extern int Ov002_CardHasAttribute(int id, int kind);
extern u32 Ov002_FindCard(u32 key);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsZoneUsable(int a, int b);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_IsCardProhibited(int a, int b);
extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int func_ov002_021c38c4(int side, int index);
extern int Ov002_CountInHand(int arg0, int arg1);
extern int Ov002_FindInHandById(int player, int arg1);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern void Ov002_TributeHandCard(int player, int index, int flag);
extern int func_ov002_021dec10(int a, int b);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void func_ov002_02259324(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0227adb8(int side, void *p, int c, int d);
extern void Ov002_AiPickTarget(int player, int kind, int (*callback)());
extern int func_ov002_0229ade0(int command, ...);

#define ROW(s) data_ov002_022cf16c[(s) & 1]
#define ARR(s) ROW(s).hand
#define VALUE(p) ((p)->index * 2 + (p)->side)

int func_ov002_02247670(int *arr, int n, int target, int budget);
int func_ov002_022477e8(Request *req, int index);

/* May the ritual card arg0 summon table entry arg1? */
int func_ov002_02246e5c(int arg0, int arg1) {
    Ritual *e = &data_ov002_022cacc0[arg1];
    if (arg0 == (int)e->ritual) {
        return 1;
    }
    switch (arg0) {
    case 0x1698:
        return Ov002_CardHasAttribute((int)e->id, 2);
    case 0x1716:
        return Ov002_CardHasAttribute((int)e->id, 5);
    default:
        return 0;
    }
}

int func_ov002_02246ecc(int arg0, int arg1) {
    unsigned int i = 0;

    if (i < data_ov002_022cf178[arg0 & 1].count) {
        do {
            if (data_ov002_022cacc0[arg1].id == data_ov002_022cf16c[arg0 & 1].hand[i].id) {
                if (!Ov002_IsCardProhibited(data_ov002_022cf16c[arg0 & 1].hand[i].id, -1)) {
                    return 1;
                }
            }
            i++;
        } while (i < data_ov002_022cf16c[arg0 & 1].count);
    }
    return 0;
}

int func_ov002_02246f68(int arg0, int arg1) {
    int sum = 0;
    unsigned int i = 0;
    int id;
    Card *p;
    Player *s;

    /* .count of this row; the member form swaps two registers. */
    if (i < *(u32 *)((char *)data_ov002_022cf178 + (arg0 & 1) * 0x868)) {
        s = data_ov002_022cf16c + (arg0 & 1);
        p = s->hand;
        do {
            id = p->id;
            if (Card_IsMonster(id) != 0) {
                if (id == arg1) {
                    arg1 = -1;
                } else {
                    sum += func_ov002_021c38c4(arg0, p->index * 2 + p->side);
                }
            }
            i++;
            p++;
        } while (i < s->count);
    }
    return sum;
}

int func_ov002_0224701c(int arg0) {
    int i;
    int j;
    int sum = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (Ov002_CanTribute(arg0, i, j) == 0) continue;
            if (Ov002_IsUnaffectedBySpell(i, j, 0) != 0) continue;
            if (arg0 != i && ROW(i).entries[j].faceUp == 0) continue;
            sum += Ov002_GetSlotLevel(i, j);
        }
    }
    return sum;
}

int func_ov002_022470c4(Request *arg, int side, int type, int slot) {
    int index;
    int id = data_ov002_022cacc0[arg->index].id;
    int target = data_ov002_022ce288.remaining;
    int total;
    int budget = data_ov002_022ce288.minimum;
    int value;
    int n;
    int i,j,k;
    int values[42];
    if (type == 11) {
        Card *p = data_ov002_022cf16c[side & 1].hand;
        int cid = p[slot].id;
        index = p[slot].index*2 + p[slot].side;
        value = func_ov002_021c38c4(side,index);
        if (side != arg->side) return 0;
        if (arg->count == 0) {
            if (Ov002_FindFreeMonsterZone(arg->side)<0) return 0;
        }
        if (Card_IsMonster(cid)==0) return 0;
        if (cid == id) {
            if (Ov002_CountInHand(side,(u16)cid)<2) return 0;
        }
    } else {
        if (type+slot <= 4) {
            Card *p = &data_ov002_022cf16c[side & 1].entries[type + slot].card;
            index=p->index*2+p->side;
            value=Ov002_GetSlotLevel(side,type+slot);
            if (Ov002_CanTribute(arg->side,side,type+slot)==0) return 0;
            if (Ov002_IsUnaffectedBySpell(side,type+slot,0)!=0) return 0;
            if (side != arg->side) {
                if (data_ov002_022cf1a4[side & 1].entries[type + slot].faceUp==0) return 0;
            }
            if (arg->count == 0) {
                if (Ov002_FindFreeMonsterZone(arg->side)<0) {
                    if (side != arg->side || Ov002_IsZoneUsable(side,type+slot)==0) return 0;
                }
            }
        } else return 0;
    }
    if (value == 0) return 0;
    for (i=0;i<arg->count;i++) {
        if (index == data_ov002_022ce288.ring[(data_ov002_022ce288.start+i)&127]) return 0;
    }
    if (arg->id==0x1698 || arg->id==0x1716 || arg->id==0x19d9) budget=1;
    if (value>=target) {
        if (value<target+budget) return 1;
    }
    if (budget>=value) budget=value;
    target-=value;
    n=0;
    i=0;
    if (i < data_ov002_022cf178[arg->side & 1].count) do {
        int cid=data_ov002_022cf16c[arg->side & 1].hand[i].id;
        int idx;
        if (type==11 && slot==i) continue;
        if (Card_IsMonster(cid)==0) continue;
        if (cid==id) { id=-1; continue; }
        idx=data_ov002_022cf16c[arg->side & 1].hand[i].index*2+data_ov002_022cf16c[arg->side & 1].hand[i].side;
        for (j=0;j<arg->count;j++) {
            if (idx==data_ov002_022ce288.ring[(data_ov002_022ce288.start+j)&127]) { idx=0; break; }
        }
        if (idx!=0 && n<42) values[n++]=func_ov002_021c38c4(arg->side,idx);
    } while (++i<data_ov002_022cf16c[arg->side & 1].count);
    total=type+slot;
    for (j=0;j<2;j++) {
        for (k=0;k<5;k++) {
            if (Ov002_CanTribute(arg->side,j,k)==0) continue;
            if (Ov002_IsUnaffectedBySpell(j,k,0)!=0) continue;
            if (side==j && k==total) continue;
            if (side!=j && data_ov002_022cf16c[j & 1].entries[k].faceUp==0) continue;
            index=data_ov002_022cf16c[j & 1].entries[k].card.index*2+data_ov002_022cf16c[j & 1].entries[k].card.side;
            for (i=0;i<arg->count;i++) {
                if (index==data_ov002_022ce288.ring[(data_ov002_022ce288.start+i)&127]) { index=0; break; }
            }
            if (index!=0 && n<42) values[n++]=Ov002_GetSlotLevel(j,k);
        }
    }
    return func_ov002_02247670(values,n-1,target,budget);
}

int func_ov002_02247670(int *arr, int n, int target, int budget) {
    if (n >= 0) {
        int upper = target + budget;
        do {
            int v = arr[n];
            if (v < target) {
                if (n != 0) {
                    int newBudget = (budget < v) ? budget : v;
                    if (func_ov002_02247670(arr, n - 1, target - v, newBudget) != 0)
                        return 1;
                }
            } else {
                if (v < upper)
                    return 1;
            }
            n--;
        } while (n >= 0);
    }
    return 0;
}

int func_ov002_022476e8(int arg0, int arg1, int arg2) {
    int i;
    if (arg0 == data_ov002_022ce288.request->side && arg1 == 0xb) {
        for (i = 0; data_ov002_022cacc0[i].id; i++) {
            if (data_ov002_022cacc0[i].id == ROW(arg0).hand[arg2].id) {
                if (func_ov002_022477e8(data_ov002_022ce288.request, i) != 0) {
                    return 0x800;
                }
            }
        }
    }
    return 0;
}

int func_ov002_022477a0(int arg0, int arg1, int arg2) {
    return func_ov002_022470c4(data_ov002_022ce288.request, arg0, arg1, arg2) != 0 ? 0x800 : 0;
}

int func_ov002_022477d8(void) {
    return data_ov002_022ce288.remaining;
}

int func_ov002_022477e8(Request *req, int index) {
    int side, id, value, sum;
    int i, j;
    if (func_ov002_02246e5c(req->id, index) == 0) return 0;
    if (func_ov002_02246ecc(req->side, index) == 0) return 0;
    if (func_ov002_021ca3f0(req->side, data_ov002_022cacc0[index].id) == 0) return 0;
    req->index = index;
    data_ov002_022ce288.remaining = data_ov002_022cacc0[index].level;
    data_ov002_022ce288.minimum = 0xff;
    if (Ov002_FindFreeMonsterZone(req->side) < 0) {
        for (i = 0; i < 5; i++) {
            if (data_ov002_022cf16c[req->side & 1].entries[i].card.id != 0) {
                if (func_ov002_022470c4(req, req->side, 0, i) != 0) {
                    if (Ov002_IsZoneUsable(req->side, i) != 0) return 1;
                }
            }
        }
        return 0;
    }
    if (req->id == 0x1698 || req->id == 0x1716 || req->id == 0x19d9) {
        id = data_ov002_022cacc0[index].id;
        for (side = 0; side < 2; side++) {
            for (j = 0; j < 5; j++) {
                if (data_ov002_022cf16c[side & 1].entries[j].card.id != 0) {
                    if (func_ov002_022470c4(req, side, 0, j) != 0) return 1;
                }
            }
        }
        i = 0;
        if (i < data_ov002_022cf178[req->side & 1].count) {
            do {
                value = ROW(req->side).hand[i].id;
                if (Card_IsMonster(value) != 0) {
                    if (value == id) id = -1;
                    else if (func_ov002_022470c4(req, req->side, 0xb, i) != 0) return 1;
                }
                i++;
            } while (i < ROW(req->side).count);
        }
    } else {
        sum = func_ov002_02246f68(req->side, data_ov002_022cacc0[index].id);
        sum += func_ov002_0224701c(req->side);
        return sum >= (int)data_ov002_022cacc0[index].level;
    }
    return 0;
}

/* Can this player perform any ritual at all? */
int func_ov002_02247ad8(Request *arg0) {
    int i;
    if (Ov002_CanSpecialSummon(arg0->side) == 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(0x13f2) != 0) {
        return 0;
    }
    for (i = 0; data_ov002_022cacc0[i].id; i++) {
        if (func_ov002_022477e8(arg0, i) != 0) {
            return 1;
        }
    }
    return 0;
}

int func_ov002_02247b6c(Request *self) {
    Card *slots;
    unsigned int n;
    int id;
    int player;
    int result;
    int i;
    int index;
    int kind;
    int amount;
    int j;
    int side;
    int bits;
    if (self->blocked) return 0;
    switch (data_ov002_022ce288.state) {
    case 0x80:
        data_ov002_022ce288.remaining = 0;
        self->flags = 0;
        if (func_ov002_02247ad8(self) == 0) return 0;
        id = self->id;
        if (id == 0x1698 || id == 0x1716 || id == 0x19d9) {
            side = self->side;
            if (data_ov002_022cd744[side] == 1) {
                n = 0;
                if (n < data_ov002_022cf178[side & 1].count) do {
                    if (func_ov002_022476e8(side, 0xb, n) != 0) {
                        id = ARR(self->side)[n].id;
                        for (i = 0; data_ov002_022cacc0[i].id; i++) {
                            if (data_ov002_022cacc0[i].id == id) self->index = i;
                        }
                        return 0x7e;
                    }
                    n++;
                    side = self->side;
                } while (n < ROW(side).count);
            } else {
                func_ov002_021ae400(side, 0x11e);
                func_ov002_02259324((int)func_ov002_022476e8);
            }
            return 0x7f;
        }
        for (i = 0; data_ov002_022cacc0[i].ritual; i++) {
            if (data_ov002_022cacc0[i].ritual == id) { self->index = i; break; }
        }
        return 0x7e;
    case 0x7f:
        if (Ov002_IsTargetPicked() != 0) {
            side = self->side;
            id = ARR(side)[data_ov002_022d016c.index].id;
            for (i = 0; data_ov002_022cacc0[i].id; i++) {
                if (data_ov002_022cacc0[i].id == id) self->index = i;
            }
            return 0x7e;
        }
        return 0x80;
    case 0x7e:
        data_ov002_022ce288.remaining = data_ov002_022cacc0[self->index].level;
        data_ov002_022ce288.minimum = 0xff;
        self->count = 0;
        if (data_ov002_022cd744[self->side] == 0)
            func_ov002_021ae78c(0xcf, data_ov002_022ce288.remaining);
        return 0x7d;
    case 0x7d:
        side = self->side;
        if (data_ov002_022cd744[side] == 1)
            Ov002_AiPickTarget(side, self->id, func_ov002_022477a0);
        else func_ov002_02259324((int)func_ov002_022477a0);
        return 0x7c;
    case 0x7c:
        if (Ov002_IsTargetPicked() != 0) {
            kind = data_ov002_022d016c.kind;
            if (kind == 0xb) {
                side = data_ov002_022d016c.side;
                index = data_ov002_022d016c.index;
                amount = func_ov002_021c38c4(self->side, VALUE(&ARR(self->side)[index]));

                slots = ARR(side);
                func_ov002_0229ade0(0x28, side, 0xb, VALUE(&slots[index]));
                data_ov002_022ce720[(data_ov002_022ce288.start + self->count) & 0x7f] = VALUE(&slots[index]);
                self->count++;
                self->flags |= 1 << slots[index].side;
            } else {
                player = data_ov002_022d016c.side;
                j = kind + data_ov002_022d016c.index;
                amount = Ov002_GetSlotLevel(player, j);

                func_ov002_0229ade0(0x28, player, j, VALUE(&ROW(player).entries[j].card));
                data_ov002_022ce720[(data_ov002_022ce288.start + self->count) & 0x7f] = VALUE(&ROW(player).entries[j].card);
                self->count++;
                if (Card_IsToken(ROW(player).entries[j].card.id) == 0)
                    self->flags |= 1 << ROW(player).entries[j].card.side;
            }
            result = data_ov002_022ce288.remaining - amount;
            if (result < 0) result = 0;
            data_ov002_022ce288.remaining = result;
            data_ov002_022ce288.minimum = amount < data_ov002_022ce288.minimum ? amount : data_ov002_022ce288.minimum;
            return data_ov002_022ce288.remaining == 0 ? 0x64 : 0x7d;
        }
        func_ov002_0229ade0(0x29, 0, 0, 0);
        data_ov002_022ce288.remaining = data_ov002_022cacc0[self->index].level;
        data_ov002_022ce288.minimum = 0xff;
        self->count = 0;
        return 0x7d;
    case 0x64:
        bits = 0;
        for (j = 0; j < self->count; j++) {
            result = Ov002_FindCard(data_ov002_022ce288.ring[(data_ov002_022ce288.start + j) & 0x7f]);
            i = (unsigned char)((u16)result >> 8);
            if ((u32)i <= 0xa) bits |= 1 << (i + ((unsigned char)result << 4));
            else Ov002_TributeHandCard((unsigned char)result, (u16)((u32)result >> 16), 1);
        }
        func_ov002_021dec10((int)self, bits);
        return 0x63;
    case 0x63:
        i = Ov002_FindInHandById(self->side, data_ov002_022cacc0[self->index].id);
        side = self->side;
        func_ov002_0227adb8(side, &ARR(side)[i], 1, 1);
        if (self->side == data_ov002_022cd73c.side) func_ov002_021b0c04(0x24, 1);
        return 0x62;
    case 0x62:
        if (Ov002_CountActiveCards(0x19da) != 0) {
            side = self->side;
            if (self->flags & (1 << side)) Ov002_QueueDeckShuffle(side);
            side = 1 - self->side;
            if (self->flags & (1 << side)) Ov002_QueueDeckShuffle(side);
        }
        return 0;
    default:
        return 0;
    }
}
