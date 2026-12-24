/* SpriteList_GetAffine: switch(sel) returns base ptr/0, then adds (i << 5).
 *   cmp r0,#1; beq -> data_02103d6c[0]
 *   cmp r0,#2; beq -> data_02103d6c[1]
 *   else 0
 *   result = base + (i << 5)   (add r0,r0,r1,lsl#5  accumulator-first)
 */

extern int data_02103d6c[];

int SpriteList_GetAffine(int sel, int i) {
    int base;
    switch (sel) {
    case 1:
        base = data_02103d6c[0];
        break;
    case 2:
        base = data_02103d6c[1];
        break;
    default:
        base = 0;
        break;
    }
    return base + (i << 5);
}
