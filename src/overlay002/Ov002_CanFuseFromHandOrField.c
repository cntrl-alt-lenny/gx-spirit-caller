typedef unsigned int u32;
typedef unsigned short u16;
typedef union { u32 word; struct { u32 id:13; u32 rest:19; } bits; } Entry;
struct S {
    char pad0[0x494];
    int head;
    u16 entries[128];
    char pad1[0x104];
    int key, f6a0, count, f6a8, used, flag;
};
extern struct S data_ov002_022ce288;
extern int Card_GetFrame(int id);
extern int func_02030b84(int a0);
extern int func_02031684(int x);
extern int Ov002_IsCardProhibited(int a, int b);
extern int Ov002_GetFusionMaterialCount(int fusionId);
extern void Ov002_LoadFusionRequirements(void);
extern Entry *Ov002_FindHandOrFieldFusionMaterial(int a);
extern int Ov002_FindInHand(u32 a, u32 b);
extern int Ov002_MatchFusionMaterialCard(int cardId, int use);
extern int Ov002_FindCard(int copy);
extern int Ov002_MatchFusionMaterialSlot(int player, int slot, int use);
int Ov002_CanFuseFromHandOrField(int arg0, int arg1)
{
    int i;
    Entry *p;
    int result;
    if (Card_GetFrame(arg1) != 3) return 0;
    if (Ov002_IsCardProhibited(arg1, -1) != 0) return 0;
    if (func_02030b84(arg1) == 0) return 0;
    data_ov002_022ce288.key = arg1;
    data_ov002_022ce288.count = Ov002_GetFusionMaterialCount(arg1);
    data_ov002_022ce288.used = 0;
    data_ov002_022ce288.flag = func_02031684(arg1) == 0;
    Ov002_LoadFusionRequirements();
    for (i = 0; i < data_ov002_022ce288.count; i++) {
        p = Ov002_FindHandOrFieldFusionMaterial(arg0);
        if (p == 0) return 0;
        data_ov002_022ce288.entries[(u32)(data_ov002_022ce288.head + data_ov002_022ce288.used++) % 128] = ((p->word << 2) >> 24) * 2 + ((p->word << 18) >> 31);
        if (Ov002_FindInHand(arg0, ((p->word << 2) >> 24) * 2 + ((p->word << 18) >> 31)) >= 0) {
            Ov002_MatchFusionMaterialCard(p->bits.id, 1);
        } else {
            result = Ov002_FindCard(((p->word << 2) >> 24) * 2 + ((p->word << 18) >> 31));
            Ov002_MatchFusionMaterialSlot(result & 255, ((u16)result >> 8) & 255, 1);
        }
    }
    return 1;
}

