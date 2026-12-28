#include "../game/script_player.h"

typedef struct { int x,y,z; } Vec;
#include "../game/object3d.h"
typedef struct { unsigned short b0:1,b1:1,b2:1,b3:1,b4:1,b5:1,b6:1,b7:1,b8:1,b9:1,b10:1,b11:1,hi:4; } Flags;
typedef struct Obj02025880 {
    char pad00[0xa4];
    Object3d *p;
    int a8;
    Vec pos;
    unsigned int rx : 12, prx : 20;
    unsigned int ry : 12, pry : 20;
    unsigned int rz : 12, prz : 20;
    Vec scale;
    int alpha;
    int d4, d8;
    Vec delta;
    int e8;
    char padec[0x70];
    unsigned int stamp;
    short old, mode, id, index, p168;
    Flags flags;
} Obj02025880;
typedef struct {char pad[0x2c]; short base,limit,fixed,p32,counter;} Global;
extern Global gScriptModelPool;
extern Script *Script_GetCurrent(void);
struct ScriptModel;                 /* game/script_objects.h: the same model */
extern int Script_IsModelBusy(struct ScriptModel *model);
extern int Object3d_AdjustPaletteBrightness(Object3d *o,int index,int amount);
extern unsigned int Script_GetFrame(void);
int Script_ApplyModelTransform(Obj02025880 *o) {
 int x=o->pos.x+o->delta.x;
 int z=o->pos.z+o->delta.z;
 int y=o->pos.y+o->delta.y;
 Global *g;
 int id;
 int alpha;
 int index;
 unsigned int stamp;
 int v;
 { Object3d *p=o->p; p->x=x; p->y=y; p->z=z; }
 { unsigned short rx=o->rx<<4, ry=o->ry<<4, rz=o->rz<<4;
 { Object3d *p=o->p; p->rotationX=rx; p->rotationY=ry; p->rotationZ=rz; } }
 o->p->scaleX=o->scale.x; o->p->scaleY=o->scale.y; o->p->scaleZ=o->scale.z;
 g=&gScriptModelPool;
 id=0;
 o->p->billboard=o->flags.b3;
 { switch(o->mode) {
 case 0: break;
 case 1: id=g->base+g->counter; g->counter++; if(g->counter>=g->limit) g->counter=0; break;
 case 2: id=g->fixed+o->id; break;
 }
 } o->p->polygonId=id;
 o->p->autoPolygonId=o->mode==0;
 alpha=o->alpha>>4;
 if(!o->flags.b1) alpha=0;
 if(o->flags.b8) {
 index=o->index;
 if(index<0) { if(Script_IsModelBusy((struct ScriptModel *)o)) alpha=0; }
 else { if(Script_IsModelBusy(Script_FindObject(Script_GetCurrent(),3,index))) alpha=0; }
 }
 if(alpha!=31) {o->p->alpha=alpha; o->p->scaleAlpha=1;}
 else o->p->scaleAlpha=0;
 stamp=Script_GetFrame();
 v=o->e8>>4;
 if(v!=o->old) {Object3d_AdjustPaletteBrightness(o->p,0,v); o->old=v;}
 o->stamp=stamp;
 if(o->flags.b5) {o->p->ownColours[0]=0x7fff; o->p->ownDiffuse=1;}
 else o->p->ownDiffuse=0;
 o->p->useAmbientInLists=o->flags.b6;
 o->p->unk60_8=o->flags.b7 || o->flags.b4;
 o->p->useNodeMask=o->flags.b9;
 o->p->lightMask=o->flags.hi;
 o->p->useLightMask=1;
 o->p->view=o->flags.b4?1:0;
 return 1;
}
