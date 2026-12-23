typedef unsigned int u32;
typedef struct { u32 id:13; u32 side:1; u32 unused:8; u32 index:8; u32 rest:2; } Ent;
typedef struct { u32 count; char pad[0x864]; } Count;
typedef struct { char pad[0xc]; u32 count11; u32 count13; char pad14[0x10c]; Ent cards11[80]; Ent cards13[80]; char tail[0x4c8]; } Player;
extern Player data_ov002_022cf08c[];
extern Count data_ov002_022cf098[];
extern Count data_ov002_022cf09c[];
extern int func_0202ed3c(int a0);
extern unsigned int func_0202b854(int id);
extern int func_ov002_021c37e4(int side, int index);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_022518dc(int a) {
    u32 player = a & 1;
    u32 i = 0;
    int id;


    if (i < data_ov002_022cf098[player].count) {


        do {
            id = data_ov002_022cf08c[player].cards11[i].id;
            if (func_0202ed3c(id) != 0 && func_ov002_021c37e4(a, data_ov002_022cf08c[player].cards11[i].index * 2 + data_ov002_022cf08c[player].cards11[i].side) <= 4 && func_ov002_021ca360(a, id) != 0)
                func_ov002_02253370(a, 11, i);
            i++;

        } while (i < data_ov002_022cf08c[player].count11);
    }
    i = 0;
    if (i < data_ov002_022cf09c[player].count) {


        do {
            id = data_ov002_022cf08c[player].cards13[i].id;
            if (func_0202ed3c(id) != 0 && (int)func_0202b854(id) <= 4 && func_ov002_021ca360(a, id) != 0)
                func_ov002_02253370(a, 13, i);
            i++;

        } while (i < data_ov002_022cf08c[player].count13);
    }
}




