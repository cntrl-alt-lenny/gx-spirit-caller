        .bss

        .global data_02186a68
data_02186a68:
        .space 0x80
        /* gObject3dState is one object, an Object3dState: Object3d_Init fills it through its start.
         * Main_Init, Script_LoadModel and Script_SetModelRanges load the addresses of the labels
         * inside it, which the compiler does not do for members of a struct. */
        .global gObject3dState
gObject3dState:
        .space 0x6
        .global gObject3dState_FirstRangeCount
gObject3dState_FirstRangeCount:
        .space 0x2
        .global gObject3dState_TextureSkipMask
gObject3dState_TextureSkipMask:
        .space 0x8
        .global gModelPaletteSkipMask
gModelPaletteSkipMask:
        .space 0x4
        .global gObject3dState_Objects
gObject3dState_Objects:
        .space 0x4
