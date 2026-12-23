typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef long long s64;

typedef struct { s8 format; char pad[3]; short width, height; char pad2[16]; u32 address; u32 extra; } Texture;
typedef struct { int a, b; u32 address; } Palette;
typedef struct {
    char pad[0x40];
    s8 light0, light1, light2, light3, cull, alpha, b46, palette, texture, b49, b4a;
    s8 rgb[12];
    char end;
} Entry;
typedef struct { u16 count, divisor; u8 *bytes; } ColorCurve;
typedef struct { int active; int pad[2]; ColorCurve **curves; } ColorTrack;
typedef struct { u32 count; ColorTrack **items; } ColorTracks;
typedef struct { signed int index:10; signed int step:10; signed int rest:12; } ColorStep;
typedef struct { u32 pad; ColorStep channel[13]; } ColorTime;
typedef struct { int pad[2]; float *values; } MatrixCurve;
typedef struct { int active; int pad; MatrixCurve **curves; } MatrixTrack;
typedef struct { u32 count; MatrixTrack **items; } MatrixTracks;
typedef struct { int pad; struct { short tick, index; } channel[5]; } MatrixTime;
typedef struct { int active; int pad; u8 *textures; u8 *palettes; } FrameTrack;
typedef struct { u32 count; FrameTrack **items; } FrameTracks;
typedef struct { signed int active:1; signed int rest:31; signed int index:10; signed int more:22; } FrameTime;
typedef struct { char pad[0x18]; Texture *textures; Palette *palettes; } Resource;
typedef struct { Texture texture; int index; } TextureCache;
typedef struct { Palette palette; int index; } PaletteCache;
typedef struct {
    Entry *entries;
    char pad04[0x14];
    Texture *textures;
    Palette *palettes;
    char pad20[0x40];
    struct {
        u32 a:5, noalpha:1, scalealpha:1, lights:1, depth:1, fog:1, b10:1, owncull:1, b12:1;
        u32 c0:1, c1:1, c2:1, c3:1, lightmask:4, rest:9, cull:2;
    } flags;
    u16 colors[4];
    int pad6c;
    u32 enabled, scale, hidden;
    struct { u32 alpha:5, id:6, rest:5, mode:5, b21:8, animate:1, b30:1, ownlights:1; } poly;
    char pad80[8];
    MatrixTracks *matrixTracks;
    MatrixTime *matrixTimes;
    ColorTracks *colorTracks;
    ColorTime *colorTimes;
    FrameTracks *textureTracks;
    int textureMode;
    FrameTime *textureTimes;
    char pada4[0x18];
    TextureCache textureCache[8];
    PaletteCache paletteCache[8];
    char pad25c[0x20];
    Resource *resource;
    void **overrides;
} Obj;

extern void func_0200ce40(Obj *obj, Texture *s, Entry *t, int mode, unsigned int addr);
extern void func_0200cf48(unsigned int x, int mode);
extern void func_0208e338(void *m);
extern void func_02092800(void *p, int size);
extern short data_02186a08[];
extern const short data_020bee8c[];
extern const int data_020b4914;

#define REG_MTX_MODE     (*(volatile u32 *)0x04000440)
#define REG_MTX_IDENTITY (*(volatile u32 *)0x04000454)
#define REG_POLYGON_ATTR (*(volatile u32 *)0x040004a4)
#define REG_DIF_AMB      (*(volatile u32 *)0x040004c0)
#define REG_SPE_EMI      (*(volatile u32 *)0x040004c4)

static inline u16 rgb5(int r, int g, int b) {
    return r | (g << 5) | (b << 10);
}

static inline int fxMul(int a, int b, int shift) {
    return ((s64)a * b) >> shift;
}

/* Sends material `idx` of a model to the 3D hardware: colours, polygon attributes,
 * texture matrix, texture and palette, each with its running animation. Returns 0
 * if there is nothing to draw. */
int func_0200cf6c(Obj *o, int idx) {
    Resource *resource = o->resource;
    int lights, alpha, cull, i;
    Entry *e;
    u16 c0, c1, c2, c3;   /* diffuse, ambient, specular, emission */
    u32 attr = 0;

    if (o == 0) return 0;
    e = &o->entries[idx];
    if (e == 0) return 0;
    if (!(o->enabled & (1 << idx))) return 0;
    alpha = e->alpha;
    if (o->flags.noalpha) alpha = 0;
    else if (o->entries->b46 == 1) alpha = 0;
    else if (o->hidden & (1 << idx)) alpha = 0;
    if (o->poly.ownlights || !o->flags.lights) {
        lights = (e->light0 ? 1 : 0) | (e->light1 ? 2 : 0) | (e->light2 ? 4 : 0) | (e->light3 ? 8 : 0);
    } else {
        lights = o->flags.lightmask;
    }
    c0 = rgb5(e->rgb[0], e->rgb[1], e->rgb[2]);
    c1 = rgb5(e->rgb[3], e->rgb[4], e->rgb[5]);
    c2 = rgb5(e->rgb[6], e->rgb[7], e->rgb[8]);
    c3 = rgb5(e->rgb[9], e->rgb[10], e->rgb[11]);
    if (e->texture >= 0 && lights == 0) c3 = 0x7fff;
    if (e->texture >= 0) {
        if (o->flags.c0) c0 = o->colors[0];
        if (o->flags.c1) c1 = o->colors[1];
        if (o->flags.c2) c2 = o->colors[2];
        if (o->flags.c3) c3 = o->colors[3];
    }
    if (o->colorTracks) {
        ColorTime *time = &o->colorTimes[idx];
        if (idx < o->colorTracks->count) {
            ColorTrack *track = o->colorTracks->items[idx];
            if (track && track->active) {
                u8 rgb[13];
                for (i = 0; i < 13; i++) {
                    ColorCurve *curve = track->curves[i];
                    ColorStep *step = &time->channel[i];
                    rgb[i] = 0;
                    step->index = step->step / curve->divisor;
                    if (step->index < curve->count) rgb[i] = curve->bytes[step->index];
                }
                c0 = rgb5(rgb[0], rgb[1], rgb[2]);
                c1 = rgb5(rgb[3], rgb[4], rgb[5]);
                c2 = rgb5(rgb[6], rgb[7], rgb[8]);
                c3 = rgb5(rgb[9], rgb[10], rgb[11]);
                alpha = rgb[12];
            }
        }
    }
    if (o->flags.scalealpha && (o->scale & (1 << idx))) alpha = alpha * o->poly.alpha / 31;
    if (!o->flags.noalpha && o->entries->b46 == 0 && !(o->hidden & (1 << idx)) && alpha == 0) return 0;
    REG_DIF_AMB = c0 | (c1 << 16) | 0x8000;
    if (o->flags.c2 || o->flags.c3) REG_SPE_EMI = c2 | (c3 << 16) | 0x8000;
    else REG_SPE_EMI = c2 | (c3 << 16);
    data_02186a08[2] = c1;
    cull = o->flags.owncull ? o->flags.cull : e->cull;
    if (o->flags.depth) attr |= 0x800;
    if (o->flags.fog) attr |= 0x8000;
    if (o->poly.mode == 1) attr |= 0x4000;
    if (o->poly.animate) {
        o->poly.id = data_02186a08[0] + data_02186a08[1];
        data_02186a08[1]++;
        if (data_02186a08[1] >= data_02186a08[3]) data_02186a08[1] = 0;
    }
    lights |= o->poly.mode << 4;
    REG_POLYGON_ATTR = attr | (lights | (cull << 6)) | (o->poly.id << 24) | (alpha << 16);
    REG_MTX_MODE = 3;
    REG_MTX_IDENTITY = 0;
    if (o->matrixTracks && o->matrixTracks->items && o->matrixTracks->items[idx] && o->matrixTracks->items[idx]->active && idx < o->matrixTracks->count) {
        float values[5];
        int v[5];
        int matrix[12];
        int a, b, c, d;
        MatrixTime *time = &o->matrixTimes[idx];
        MatrixCurve **curves = o->matrixTracks->items[idx]->curves;
        Texture *tex;
        u16 angle;
        int w, h, sinv, cosv;

        for (i = 0; i < 5; i++) {
            values[i] = curves[i]->values[time->channel[i].index];
            v[i] = (int)(values[i] > 0.0f ? 0.5f + 4096.0f * values[i] : 4096.0f * values[i] - 0.5f);
        }
        if (!resource) tex = &o->textures[e->texture];
        else tex = &resource->textures[e->texture];
        angle = (u16)(int)(8.0f * ((float)v[4] / 180.0f));
        w = tex->width;
        h = tex->height;
        sinv = data_020bee8c[(angle >> 4) * 2];
        cosv = data_020bee8c[(angle >> 4) * 2 + 1];
        a = fxMul(v[2], sinv, data_020b4914);
        b = fxMul(v[2], cosv, data_020b4914);
        c = fxMul(v[3], sinv, data_020b4914);
        d = fxMul(v[3], cosv, data_020b4914);
        func_02092800(&a, 4);
        func_02092800(&b, 4);
        func_02092800(&c, 4);
        func_02092800(&d, 4);
        matrix[0] = b;
        matrix[1] = c * -h / w;
        matrix[2] = 0;
        matrix[3] = a * w / h;
        matrix[4] = d;
        matrix[5] = 0;
        matrix[6] = 0;
        matrix[7] = 0;
        matrix[8] = 0;
        matrix[9] = (-a - b + v[2]) * w * 8 - fxMul(v[2], v[0], data_020b4914 - 4) * w;
        matrix[10] = (c - d + v[3] + (2 << data_020b4914)) * h * 8 + fxMul(v[3], v[1], data_020b4914 - 4) * h;
        matrix[11] = 0;
        func_02092800(matrix, 0x30);
        func_0208e338(matrix);
    }
    REG_MTX_MODE = 2;
    {
        Texture *texture = 0;
        u32 texaddr = 0;
        u32 paladdr = 0;
        int format;
        int texgen;

        if (o->resource && e->texture >= 0) {
            texture = &resource->textures[e->texture];
            if (texture) {
                format = texture->format;
                texaddr = texture->address;
            }
        } else if (e->texture >= 0) {
            texture = &o->textures[e->texture];
            if (texture) {
                int i;
                for (i = 0; i < 8; i++) {
                    if (e->texture == o->textureCache[i].index) {
                        texture = &o->textureCache[i].texture;
                        break;
                    }
                }
                format = texture->format;
                texaddr = texture->address;
            }
        }
        if (o->resource && e->palette >= 0) {
            Palette *pal = &resource->palettes[e->palette];
            if (pal) paladdr = pal->address;
        } else if (e->palette >= 0) {
            int index = e->palette;
            Palette *pal = &o->palettes[index];
            if (pal) {
                for (i = 0; i < 8; i++) {
                    if (index == o->paletteCache[i].index) {
                        pal = &o->paletteCache[i].palette;
                        break;
                    }
                }
                paladdr = pal->address;
            }
        }
        if (o->textureMode && o->textureTracks) {
            FrameTime *time = &o->textureTimes[idx];
            if (time->active && o->textureMode == 1) {
                FrameTrack *track = o->textureTracks->items[idx];
                if (track && track->active) {
                    int ti = track->textures[time->index];
                    int pi;
                    if (o->resource && ti >= 0) {
                        texture = &resource->textures[ti];
                        texaddr = texture->address;
                    } else {
                        texaddr = o->textures[ti].address;
                    }
                    pi = track->palettes[time->index];
                    if (o->resource && pi >= 0) paladdr = resource->palettes[pi].address;
                    else paladdr = o->palettes[pi].address;
                }
            }
        }
        if (o->overrides && o->overrides[idx]) texgen = 3;
        else texgen = 1;
        func_0200ce40(o, texture, e, texgen, texaddr);
        func_0200cf48(paladdr, format);
    }
    return 1;
}
