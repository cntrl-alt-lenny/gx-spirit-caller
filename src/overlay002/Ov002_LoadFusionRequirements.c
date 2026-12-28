struct S {
    char pad0[0x69c];
    int f69c;
    char pad1[4];
    int f6a4;
    char pad2[12];
    int materialCodes[5];
};
extern struct S gOv002_Chain;
extern int Ov002_GetFusionMaterialRequirement(int key, int idx);

void Ov002_LoadFusionRequirements(void)
{
    int max;
    int i;

    i = 0;
    max = 5;
    for (; i < (gOv002_Chain.f6a4 > 5 ? max : gOv002_Chain.f6a4); i++) {
        gOv002_Chain.materialCodes[i] =
                Ov002_GetFusionMaterialRequirement(gOv002_Chain.f69c, i);
    }
}
