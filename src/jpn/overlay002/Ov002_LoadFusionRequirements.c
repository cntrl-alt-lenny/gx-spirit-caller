struct S {
    char pad0[0x69c];
    int f69c;
    char pad1[4];
    int f6a4;
    char pad2[12];
    int materialCodes[5];
};
extern struct S data_ov002_022ce1a8;
extern int Ov002_GetFusionMaterialRequirement(int key, int idx);

void Ov002_LoadFusionRequirements(void)
{
    int max;
    int i;

    i = 0;
    max = 5;
    for (; i < (data_ov002_022ce1a8.f6a4 > 5 ? max : data_ov002_022ce1a8.f6a4); i++) {
        data_ov002_022ce1a8.materialCodes[i] =
                Ov002_GetFusionMaterialRequirement(data_ov002_022ce1a8.f69c, i);
    }
}
