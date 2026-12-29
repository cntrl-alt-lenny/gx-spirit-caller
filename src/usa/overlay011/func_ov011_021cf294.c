extern int StoryEvent_PreviewScript(char *a);
extern char *Story_PrepareScript(void);
extern char *SysWork_GetStoryEvent(void);
extern void Ov000_StartScript(int a);
extern unsigned int SysWork_GetTime(void);
extern int Ov011_GetSpotField(int a0, int a1, int a2);
extern char gOv011_Script[];
typedef struct {
    char pad[0x2a4];
    unsigned int unused0 : 5;
    unsigned int a : 4;
    unsigned int unused1 : 4;
    unsigned int b : 4;
    unsigned int unused2 : 15;
} State;
extern State gOv011_MapScene;
int Ov011_StartStoryAndGetSpotField(void) {
    unsigned int value;
    StoryEvent_PreviewScript(gOv011_Script);
    Story_PrepareScript();
    Ov000_StartScript(*(int *)SysWork_GetStoryEvent());
    value = SysWork_GetTime();
    return Ov011_GetSpotField(gOv011_MapScene.a, gOv011_MapScene.b, value);
}
