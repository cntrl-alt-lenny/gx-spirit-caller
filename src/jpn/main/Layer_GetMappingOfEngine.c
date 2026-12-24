/* Layer_GetMappingOfEngine: 2-call helper. Style B with r3-spill.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    Layer_GetSpriteLayer
 *     bl    Layer_GetSpriteMapping
 *     ldmia sp!, {r3, pc}
 */

extern int Layer_GetSpriteLayer(int);
extern int Layer_GetSpriteMapping(int);

int Layer_GetMappingOfEngine(int arg0) {
    return Layer_GetSpriteMapping(Layer_GetSpriteLayer(arg0));
}
