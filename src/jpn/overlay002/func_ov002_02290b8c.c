#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int data_ov002_022cd444;
extern int func_ov002_0226ea6c(int, int, int, int);
extern int func_ov002_0227b870(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_0225968c(int bit0, int val5, int val8, int flag);
extern int func_0202f994(int);
extern unsigned int func_0202b854(int id);
extern int func_0202e1e0(int x);
void func_ov002_02290b8c(int arg) {
    u32 i;
    int id, flags, result;
    data_ov002_022cd444 = arg;
    i=0; if (i < data_ov002_022cf08c.players[arg & 1].handCount) do {
        id = data_ov002_022cf08c.players[arg & 1].hand[i].id;
        switch (id) {
        case 0x1386: case 0x1387: case 0x1388: case 0x13b5: case 0x154b: case 0x1905:
            flags = func_ov002_0226ea6c(arg, data_ov002_022cf08c.players[arg & 1].hand[i].player + (data_ov002_022cf08c.players[arg & 1].hand[i].index << 1), 1, data_ov002_022cd220.option);
            if (flags) {
                result = func_ov002_0227b870(arg,id,0,0);
                if (result) { if (!(flags & 0x40)) result=0; }
                if (!result) { if (!(flags & 0x10)) result=1; }
                func_ov002_0225968c(arg,0xb,i,result ? 6 : 4);
                return;
            }
            break;
        }
        i++;
    } while (i < data_ov002_022cf08c.players[arg & 1].handCount);
    i=0; if (i < data_ov002_022cf08c.players[arg & 1].handCount) do {
        if (func_0202f994(data_ov002_022cf08c.players[arg & 1].hand[i].id)) {
            flags=func_ov002_0226ea6c(arg, data_ov002_022cf08c.players[arg & 1].hand[i].player + (data_ov002_022cf08c.players[arg & 1].hand[i].index << 1), 1, data_ov002_022cd220.option);
            if (flags & 0x40) {
                func_ov002_0225968c(arg,0xb,i,6); return;
            }
        }
        i++;
    } while (i < data_ov002_022cf08c.players[arg & 1].handCount);
    { int cardid, bits; Ov002CardWord *p; Ov002Player *state; u32 j;
    j=0; if (j < data_ov002_022cf08c.players[arg & 1].handCount) { state=&data_ov002_022cf08c.players[arg & 1]; p=state->hand; do {
        cardid=p->id;
        if ((int)func_0202b854(cardid)>=5) {
            bits=func_ov002_0226ea6c(arg, p->player + (p->index << 1), 1, data_ov002_022cd220.option);
            if (bits) {
                result=func_ov002_0227b870(arg,cardid,0,0);
                if (result) { if (!(bits & 0x40)) result=0; }
                if (!result) { if (!(bits & 0x10)) result=1; }
                func_ov002_0225968c(arg,0xb,j,result ? 6 : 4); return;
            }
        }
        j++; p++;
    } while (j < state->handCount); }
    }
    { int cardid, bits; Ov002CardWord *p; Ov002Player *state; u32 j;
    j=0; if (j < data_ov002_022cf08c.players[arg & 1].handCount) { state=&data_ov002_022cf08c.players[arg & 1]; p=state->hand; do {
        cardid=p->id;
        if (func_0202e1e0(cardid)) {
            bits=func_ov002_0226ea6c(arg, p->player + (p->index << 1), 1, data_ov002_022cd220.option);
            if (bits) {
                result=func_ov002_0227b870(arg,cardid,0,0);
                if (result) { if (!(bits & 0x40)) result=0; }
                if (!result) { if (!(bits & 0x10)) result=1; }
                func_ov002_0225968c(arg,0xb,j,result ? 6 : 4); return;
            }
        }
        j++; p++;
    } while (j < state->handCount); }
    }
}
