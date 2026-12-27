typedef struct {
    char pad0[0x19a];
    unsigned short b0 : 1;
    unsigned short b1 : 1;
    unsigned short b2 : 1;
    unsigned short b3 : 1;
    unsigned short b4 : 1;
    unsigned short b5 : 1;
    unsigned short b6 : 1;
} Obj;

extern int Script_AddSprite(Obj *o);
extern int Script_AddAnimatedSprites(Obj *o);
extern int Script_StepSpritePalette(Obj *o);

int Script_DrawSprite(Obj *object) {
    if (object->b0 && object->b1) {
        if (object->b2) {
            if (!object->b5 || !object->b6) {
                Script_AddSprite(object);
            }
        } else {
            Script_AddAnimatedSprites(object);
        }
        if (object->b4 && *(int *)((char *)object + 0x188) != 0) {
            Script_StepSpritePalette(object);
        }
    }
    return 1;
}
