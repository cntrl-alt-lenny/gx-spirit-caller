typedef unsigned int u32;
typedef struct { signed char code, sub; short x,y; } Entry;
typedef struct {
 char pad[0x240];
 u32 mode;
 char pad244[0x14];
 u32 low258:10, slot:8, high258:14;
 char pad25c[0xc];
 u32 low268:13, dir:4, high268:15;
 u32 word26c;
 u32 id:8, high270:24;
 char pad274[0xc];
 u32 flags;
} State;
extern State gOv011_Map;
extern Entry gOv011_GoalPoints[];
extern const signed char gOv011_PlaceList[][2];
extern const unsigned char gOv011_PlaceColours[][114];
extern void Ov011_SetTarget(int a,int b);
extern int Ov011_GetHitMapColour(int x,int y);
extern void Ov011_UpdateRadar(void);
extern void Ov011_UpdateChoice(void);
extern void Ov011_FindPathToPoint(void *xy);
extern void Ov011_StartWalking(void);
extern void Ov011_ScrollToPlayer(void);
extern void Ov011_GetPlaceCentre(int n,int *x,int *y);
extern int Ov011_FindDuelist(int arg0);
extern void Ov011_GetSlotPosition(int slot,int *out_x,int *out_y);
void Ov011_WalkToGoal(int n) {
 State *s=&gOv011_Map;
 int pos[2];
 int x,y;
 if(n>=125) {
  Entry *p=&gOv011_GoalPoints[n-125];
  Ov011_SetTarget(p->x<<12,p->y<<12);
  s->dir=p->sub;
  s->flags |= 0x200;
  s->mode=(s->mode & ~7)|3;
  Ov011_UpdateRadar();
  Ov011_UpdateChoice();
  pos[0]=p->x<<12;
  pos[1]=p->y<<12;
  Ov011_FindPathToPoint(pos);
  Ov011_StartWalking();
  Ov011_ScrollToPlayer();
  return;
 }
 if(n>=102) {
  int i=n-101;
  const signed char *p=gOv011_PlaceList[i-1];
  s->slot=p[1]+15;
  Ov011_GetPlaceCentre(i,&x,&y);
  Ov011_SetTarget(x,y);
  s->id=Ov011_GetHitMapColour(x>>12,y>>12);
  s->dir=gOv011_PlaceColours[p[0]-1][p[1]-1];
 } else {
  s->slot=Ov011_FindDuelist(n);
  Ov011_GetSlotPosition(s->slot,&x,&y);
  Ov011_SetTarget(x,y);
  s->dir=Ov011_GetHitMapColour(x>>12,y>>12);
 }
 s->flags |= 0x200;
 s->mode=(s->mode & ~7)|3;
 Ov011_UpdateRadar();
 s->flags &= ~0x100;
 Ov011_UpdateChoice();
 Ov011_StartWalking();
 Ov011_ScrollToPlayer();
}







