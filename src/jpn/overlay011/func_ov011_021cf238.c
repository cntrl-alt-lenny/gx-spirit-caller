extern char *SysWork_GetStoryEvent(void);
typedef struct {
    unsigned int pad[5];
    unsigned int a : 8;
    unsigned int unused14 : 24;
    unsigned int pad18;
    unsigned int unused1c : 8;
    unsigned int c : 8;
    unsigned int b : 5;
    unsigned int unused21 : 11;
} State;
void Ov011_SetDuel(int a, int b, int c) {
    ((State *)SysWork_GetStoryEvent())->a = a;
    ((State *)SysWork_GetStoryEvent())->b = b;
    ((State *)SysWork_GetStoryEvent())->c = c;
}
