typedef struct { unsigned short f0, f2; int f4; unsigned int f8; int fc, f10; void *f14; } Hdr1;
typedef struct { int f0, f4, f8; void *fc; } Hdr2;
typedef struct { int f0, f4; } Out;
typedef struct { char pad[4]; unsigned int mode:3; unsigned int rest:29; } Selector;
typedef struct { short slots[13]; short count; } Record;
typedef struct { char pad[0x880]; int *resource; char pad2[0x800]; int entries[13]; } State;
/* gOv022_Allocator is the start of the block of memory that State lies in, 0x48 bytes
 * further on: these four fields are the words at 8, 0xc, 0x874 and 0x878 of
 * the State. */
typedef struct { char pad[0x50]; int duration,timer; char pad2[0x864]; int task874,task878; } Control;
extern void *gOv022_GameOverFilePaths[];
extern int gOv022_UpperColours, gOv022_LowerColours, gOv022_ImageProxy[], gOv022_PaletteProxy[];
extern int gOv022_LetterColours[], gOv022_AnimationBank, gOv022_CellBank;
extern const Record gOv022_Messages[];
extern Selector gSave;
extern State gOv022_GameOver;
extern Control gOv022_Allocator;
extern void Ov022_LoadBackground(int, int, int, int);
extern int SpriteFile_LoadPicture(int,int), SpriteFile_LoadPalette(int,int), SpriteFile_LoadAnimations(int,int), SpriteFile_LoadCells(int,int);
extern void NNS_G2dLoadImage1DMapping(Hdr1 *, int, int, int *);
extern void NNS_G2dLoadPalette(Hdr2 *, int, int, Out *);
extern void Task_Invoke(void *);
extern void Copy32(void *, void *, int);
extern int NNS_G2dGetCellDataByIdx(int *, unsigned);
extern void GXx_SetMasterBrightness_(unsigned short *, int);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayMusic(int,int,int,int);
int Ov022_LoadGameOverGraphics(void) {
    State *state = &gOv022_GameOver; Hdr1 *a; Hdr2 *b; int h; int i;
    Ov022_LoadBackground(0,0,1,(int)&gOv022_UpperColours);
    Ov022_LoadBackground(1,5,1,(int)&gOv022_LowerColours);
    h = SpriteFile_LoadPicture((int)&a,(int)gOv022_GameOverFilePaths[3]);
    NNS_G2dLoadImage1DMapping(a,0,1,gOv022_ImageProxy);
    Task_Invoke((void *)h);
    h = SpriteFile_LoadPalette((int)&b,(int)gOv022_GameOverFilePaths[4]);
    NNS_G2dLoadPalette(b,0,1,(Out *)gOv022_PaletteProxy);
    Task_Invoke((void *)h);
    Copy32((void *)0x05000200,gOv022_LetterColours,0x20);
    gOv022_Allocator.task874 = SpriteFile_LoadAnimations((int)&gOv022_AnimationBank,(int)gOv022_GameOverFilePaths[5]);
    gOv022_Allocator.task878 = SpriteFile_LoadCells((int)&gOv022_CellBank,(int)gOv022_GameOverFilePaths[6]);
    for (i=0;i<13;i++) {
        int id = gOv022_Messages[gSave.mode].slots[i];
        if (id != -1) state->entries[i] = NNS_G2dGetCellDataByIdx(state->resource,(unsigned short)id);
    }
    gOv022_Allocator.duration = 0x14000;
    gOv022_Allocator.timer = 0x14000;
    GXx_SetMasterBrightness_((unsigned short *)0x0400006c,-16);
    GXx_SetMasterBrightness_((unsigned short *)0x0400106c,-16);
    Sound_PlayMusic(0x2e,1,0,-1);
    return 1;
}


