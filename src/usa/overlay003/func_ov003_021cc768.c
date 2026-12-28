typedef struct { int pad[3]; int count, choice; } State;
typedef struct { int pad[17]; int choice; } Global;
typedef struct { unsigned short x,y; unsigned char w,h; } Rect;
extern Global gOv003_SceneState;
extern int gDuelPlayerControls[];
extern char gSharedState[];
extern unsigned short gKeys[];
extern Rect gOv003_Buttons[];
extern void *Touch_IsHeldRaw(void);
extern int Link_GetKind(void);
extern int Link_IsHost(void);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int,int,int,int);
extern int Ov003_IsTouchInRect(int,void *);
extern int Ov003_IsReleaseInRect(int,void *);
int Ov003_ChooseHand(int arg) {
    Global *g = &gOv003_SceneState;
    State *s = (State *)arg;
    int i;
    if (gDuelPlayerControls[*(int *)(gSharedState+0xc3c)] == 1) {
        g->choice = !Link_IsHost();
        s->choice = g->choice;
        return 1;
    }
    if (Link_GetKind() == 2) {
        s->count++;
        if (s->count >= 600) { g->choice=s->choice; return 1; }
    }
    if (gKeys[0x29]) {
        if (gKeys[0x2b] & 0x10) {
            s->choice++;
            if (s->choice > 2) s->choice=0;
            Sound_PlayEffect(56,-1,0,1);
        } else if (gKeys[0x2b] & 0x20) {
            s->choice--;
            if (s->choice < 0) s->choice=2;
            Sound_PlayEffect(56,-1,0,1);
        } else if (gKeys[0x2a] & 1) {
            g->choice=s->choice; return 1;
        }
    } else if (Touch_IsHeldRaw()) {
        for (i=0; i<3; i++) {
            if (Ov003_IsTouchInRect(arg,&gOv003_Buttons[i]) && s->choice != i) {
                s->choice=i;
                Sound_PlayEffect(56,-1,0,1);
                return 0;
            }
        }
        return 0;
    } else {
        int j; Rect *rect; for (j=0,rect=gOv003_Buttons; j<3; j++,rect++) { if (Ov003_IsReleaseInRect(arg,rect)) {
                g->choice=s->choice;
                Sound_PlayEffect(58,-1,0,1);
                return 1;
            }
        }
    }
    return 0;
}


