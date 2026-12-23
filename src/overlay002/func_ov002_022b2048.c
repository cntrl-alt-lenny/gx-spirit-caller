/* func_ov002_022b2048: one frame of the result list after a duel: scroll it, count up the
 * experience, the opponent rank and the points, add the next row, or react to scrolling. */
typedef unsigned long u32;
typedef unsigned short u16;
typedef struct { int p0[2]; int count; int p1[5]; int mode, n, scroll, oldscroll; int p2[7]; int stage, remaining, delay, total; int p3[14]; u16 rows[1]; } State;
extern int data_021040ac[];
extern u16 data_02104bac[];
typedef struct { u16 level; u16 pad; u32 exp; } Rank;
typedef struct {
    char pad0[0xa52];
    u16 level;
    u32 exp;
    u16 otherLevel;
    u32 otherExp;
    u32 points;
    u32 flags;
    char pada68[0x18];
    Rank ranks[16];
} Save;
extern Save data_02104f4c;
extern u16 data_ov002_022cc822[][4];
extern int data_ov002_022d1400[];
extern int data_ov002_022d0f2c[];
extern unsigned int func_02006164(void);
extern void PlayerTitle_Unlock(int n);
extern unsigned int Player_GetNextLevelExp(int i);
extern void func_0202ba94(int arg0,int arg1);
extern int func_02034784(void);
extern int func_02037208(int,int,int,int);
extern unsigned short func_ov002_0229a04c(int i);
extern int func_ov002_022a3918(int *p);
extern void func_ov002_022a57b8(int *p,unsigned int state,int index);
extern int func_ov002_022b18a0(State *p,int kind);
extern int func_ov002_022b1bac(State *p,int row,int kind);
void func_ov002_022b2048(State *p) {
    u32 *rankExp;
    int player;
    Rank *rank;
    int busy;
    u32 idx;
    u16 *level;
    u32 *exp;
    int value, result, next;
    if (p->stage <= 117) {
        if (func_02034784() == 2 && data_021040ac[0x2eb] < 0) level = &data_02104f4c.otherLevel;
        else level = &data_02104f4c.level;
        if (func_02034784() == 2 && data_021040ac[0x2eb] < 0) exp = &data_02104f4c.otherExp;
        else exp = &data_02104f4c.exp;
        player = (u16)((data_02104f4c.flags & 0x1f00000) >> 20);
        idx = player - 1;
        rank = &data_02104f4c.ranks[idx];
        /* Steps over the Rank records two words at a time; the plain ranks[idx].exp does not match. */
        rankExp = &data_02104f4c.ranks[0].exp;
        busy = 0;
        if (p->scroll + 104 < p->n * 16) { p->scroll += 2; busy = 1; }
        if (p->delay != 0) { p->delay--; busy = 1; }
        else if (func_ov002_022a3918(data_ov002_022d1400) != 0) { busy = 1; }
        else if (p->remaining != 0 && p->stage == 1) {
            p->remaining--;
            (*exp)++;
            if (p->remaining % 8 == 0) func_02037208(64,-1,0,1);
            if (Player_GetNextLevelExp(*level) <= *exp && *level < 99) {
                (*level)++; *exp = 0; p->count++;
                func_ov002_022a57b8(data_ov002_022d1400,10,0);
            }
            busy = 1;
        } else if (p->remaining != 0 && p->stage == 2) {
            p->remaining--;
            rankExp[idx * 2]++;
            if (p->remaining % 8 == 0) func_02037208(64,-1,0,1);
            if (data_ov002_022cc822[player][rank->level] <= rankExp[idx * 2] && rank->level < 2) {
                rank->level++; rankExp[idx * 2] = 0;
                func_ov002_022a57b8(data_ov002_022d1400,10,0);
                func_0202ba94(func_ov002_0229a04c(idx),1);
            }
            busy = 1;
        } else if (p->remaining != 0 && p->stage == 117) {
            if (func_02006164() != 0 || (data_02104bac[0x2a] & 1)) {
                data_02104f4c.points += p->remaining; p->remaining = 0;
            } else { p->remaining--; data_02104f4c.points++; }
            if (data_02104f4c.points >= 100000) PlayerTitle_Unlock(8);
            if (p->remaining % 8 == 0) func_02037208(64,-1,0,1);
            busy = 1;
        }
        if (busy) p->mode = 0;
        else if (p->stage == 117) p->stage++;
        else if (data_021040ac[14] % 24 == 0) {
            for (; p->stage < 117; p->stage++) {
                value = func_ov002_022b18a0(p,p->stage+1);
                if (p->stage < 3 || p->stage+1 == 117 || value != 0) {
                    result = func_ov002_022b1bac(p,p->n,p->stage+1);
                    if (p->stage == 0) {
                        if (*level < 99) { p->remaining = value; p->delay = 60; }
                        else { p->remaining = 0; p->delay = 0; }
                    } else {
                        next = p->stage+1;
                        if (next == 2) {
                        if (((data_02104f4c.flags & 0x1f00000) >> 20) == 0) { p->stage = next; break; }
                        if (rank->level < 2) { p->remaining = value; p->delay = 60; }
                        else { p->remaining = 0; p->delay = 0; }
                    } else if (next == 117) { p->remaining = value; p->delay = 30; }
                    else p->total += value;
                    }
                    p->rows[p->n++] = p->stage+1;
                    if (result > 1) p->rows[p->n++] = (p->stage+1) | 0x8000;
                    p->stage++;
                    if (p->stage+1 < 117 && p->n >= 91) p->stage = 116;
                    func_02037208(70,-1,0,1);
                    break;
                }
            }
        }
        value = data_ov002_022d0f2c[0x35];
        if (value < 2) value = 2;
        data_ov002_022d0f2c[0x35] = value;
        if (busy == 0) p->mode = 2;
    } else {
        if (p->scroll > 0 && p->mode == 1) p->scroll -= 2;
        if (p->scroll + 104 < p->n * 16 && p->mode == 2) p->scroll += 2;
        if (p->scroll < p->oldscroll) {
            int i = p->scroll / 16;
            int end = p->oldscroll / 16;
            if (end >= i+16) end = i+16;
            for (; i < end; i++) func_ov002_022b1bac(p,i,p->rows[i]);
        } else if (p->scroll > p->oldscroll) {
            int i = (p->scroll+103)/16;
            int end = i-16;
            if (end <= (p->oldscroll+103)/16) end = (p->oldscroll+103)/16;
            for (; i > end; i--) func_ov002_022b1bac(p,i,p->rows[i]);
        }
    }
    p->oldscroll = p->scroll;
}
