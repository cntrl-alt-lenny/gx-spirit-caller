typedef struct {
    int w0;
    int w4;
    int w8;
    int wc;
    char pad10[4];
    int w14;
    int w18;
    char pad1c[0x68 - 0x1c];
    int w68;
    int w6c;
} State;

extern State gCardText;
extern void func_0202cc38(int a);
extern void CardText_SetVisible(int a);
extern int Link_GetKind(void);

void CardText_Init(int a, int b) {
    gCardText.w68 = a;
    gCardText.w6c = b;
    func_0202cc38(0);
    CardText_SetVisible(0);
    gCardText.w4 = -1;
    gCardText.w18 = 0;
    gCardText.w14 = 0;
    gCardText.wc = Link_GetKind() != 0 ? 0xf0 : 0x100;
}
