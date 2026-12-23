typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Ent;

typedef struct {
    char pad0[0xc];
    unsigned int count;
    char pad1[0x120 - 0x10];
    Ent ents[1];
    char pad2[0x868 - 0x124];
} Side;

typedef struct {
    unsigned int count;
    char pad[0x868 - 4];
} Count;

typedef struct {
    unsigned int id : 13;
    unsigned int idHigh : 13;
    unsigned int field3 : 6;
} Ov002Item;

extern Side data_ov002_022cf16c[];
extern Count data_ov002_022cf178[];
extern Ov002Item data_ov002_022cacc0[];
extern int func_ov002_021bd85c(int a, int b);

int func_ov002_02246ecc(int arg0, int arg1) {
    unsigned int i = 0;

    if (i < data_ov002_022cf178[arg0 & 1].count) {
        do {
            if (data_ov002_022cacc0[arg1].id == data_ov002_022cf16c[arg0 & 1].ents[i].id) {
                if (!func_ov002_021bd85c(data_ov002_022cf16c[arg0 & 1].ents[i].id, -1)) {
                    return 1;
                }
            }
            i++;
        } while (i < data_ov002_022cf16c[arg0 & 1].count);
    }
    return 0;
}
