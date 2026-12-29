typedef union { unsigned int word; struct { unsigned int lo:17, f_a:4, f_b:4, hi:7; } b; } bitfield_24_t;
typedef struct { char _pad0[0x24]; bitfield_24_t f_24; } obj_t;
typedef struct { unsigned int a,b; unsigned char _pad8[0x14]; struct { unsigned int low8:8; unsigned int:24; }; unsigned char _pad20[4]; struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; }; } state_t;
typedef struct { char _pad[0x1c]; unsigned int f_1c; } state_1c_t;
typedef struct { char pad0c[0xc]; unsigned int f_c; char pad1c[0xc]; struct { unsigned int:16; unsigned int w9:9; unsigned int:7; } f_1c; struct { unsigned int:9; unsigned int w9:9; unsigned int w4:4; unsigned int:10; } f_20; char pad28[4]; unsigned int f_28,f_2c,f_30; } Obj02001ddc;
typedef struct { unsigned int f_0,f_4; } Dims02001e94;
typedef struct { unsigned int pad; unsigned int mode:3; unsigned int:29; } ModeState;
typedef struct { unsigned int:7; unsigned int mode:2; unsigned int:23; } Flags;
extern char gOv000_Story_Window[];
extern ModeState gSave;
extern void Text_SetOwnColours(obj_t *p, unsigned int a, unsigned int b);
extern void Text_InitArea(state_t *p, int a, int b);
extern void Text_SetWidthModeForLanguage(int arg);
extern void Text_SetSpacing(void *p, int b, int c);
extern void Text_SetDelay(state_1c_t *p, unsigned int v);
extern void Text_StartTyping(Obj02001ddc *p, unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5, unsigned int a6);
extern void Text_WriteMap(Dims02001e94 *p, unsigned short *dst, int val, int shift);
extern void Text_DrawOwnWithDropShadow(void *a, int b, int c, int d, int e, int f);
extern void Text_DrawOwnWithOutline(void *a, int b, int c, int d, int e, int f);
extern int Layer_GetMap(int sel);
extern int Layer_GetTiles(int sel);
extern void Ov000_ClearText(void);
extern int Ov000_FindCentredX(int a0,int a1,int a2);
void Ov000_DrawText(char *arg, int flag) {
    int vram;
    char *m = gOv000_Story_Window;
    int base, color;
    if (arg) {
        base = *(int *)(m + 0x264);
        if (base == 0) base = 0x4a0;
        *(int *)(m + 0x250) = (int)arg;
        color = flag ? 5 : 0;
        vram = Layer_GetTiles(8);
        Text_InitArea((state_t *)(m + 0x1ac),28,6);
        Text_SetWidthModeForLanguage(gSave.mode);
        Text_SetSpacing(m + 0x1ac,0,14);
        Text_SetDelay((state_1c_t *)(m + 0x1ac),color);
        Ov000_ClearText();
        switch (((Flags *)(m + 0x26c))->mode) {
        case 0:
            Text_SetOwnColours((obj_t *)(m + 0x1ac),15,5);
            Text_StartTyping((Obj02001ddc *)(m + 0x1ac),(unsigned int)arg,base + vram,5,1,12,(unsigned int)Text_DrawOwnWithDropShadow);
            Text_WriteMap((Dims02001e94 *)(m + 0x1ac),(unsigned short *)(Layer_GetMap(8) + 0x482),base >> 5,0);
            break;
        case 1:
            Text_SetOwnColours((obj_t *)(m + 0x1ac),15,5);
            Text_StartTyping((Obj02001ddc *)(m + 0x1ac),(unsigned int)arg,base + vram,Ov000_FindCentredX((int)arg,12,224),3,12,(unsigned int)Text_DrawOwnWithOutline);
            Text_WriteMap((Dims02001e94 *)(m + 0x1ac),(unsigned short *)(Layer_GetMap(8) + 0x584),base >> 5,0);
            break;
        }
        if (flag) *(unsigned int *)(m + 0x270) |= 0x800;
        else *(unsigned int *)(m + 0x270) &= ~0x800;
    } else {
        Ov000_ClearText();
    }
}

