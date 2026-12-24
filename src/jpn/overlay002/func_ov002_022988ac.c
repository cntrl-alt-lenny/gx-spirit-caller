typedef struct { int a; int b; } Rec;
extern int data_ov002_022cd444[];
extern char data_ov002_022d008c[];
extern Rec data_ov002_022c9140[];

extern int func_ov002_02297048(int, Rec *);
extern int Ov002_CountFreeSpellZones(int);
extern int func_ov002_021c9b68(int);
extern int func_ov002_022818c4(int);
extern int func_ov002_022978ac(int, int);
extern int func_ov002_02298658(int);

int func_ov002_022988ac(void)
{
    int p = *(int *)(data_ov002_022d008c + 0xcec);
    unsigned int i;

    switch (data_ov002_022cd444[2]) {
    case 0:
        for (i = 0; i < 0x57; i++) {
            if (func_ov002_02297048(p, &data_ov002_022c9140[i]) != 0) {
                return 0;
            }
        }
        data_ov002_022cd444[2]++;
    case 1:
        if (Ov002_CountFreeSpellZones(p) >= 2 && func_ov002_021c9b68(p) != 0
            && func_ov002_022818c4(p) != 0 && func_ov002_022978ac(p, 1) != 0) {
            if (func_ov002_02298658(p) != 0) {
                return 0;
            }
        }
        return 1;
    default:
        return 1;
    }
}
