typedef struct {
    unsigned short key;
    char rest[6];
} Elem_ov002_0223b3cc;

extern Elem_ov002_0223b3cc gOv002_FusionRecipes[96];

void *Ov002_FindFusionRecipe(unsigned short key) {
    unsigned int i;
    for (i = 0; i < 0x60; i++) {
        if (gOv002_FusionRecipes[i].key == key) {
            return &gOv002_FusionRecipes[i];
        }
    }
    return 0;
}
