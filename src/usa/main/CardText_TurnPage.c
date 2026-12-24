typedef struct {
    int w0;
    char pad4[0x10];
    int w14;
    int w18;
    char pad1c[8];
    int w24;
} State;

extern State gCardText;
extern void CardText_StartPage(int a);
extern int Sound_PlayEffect(int a, int b, int c, int d);

void CardText_TurnPage(void) {
    if (gCardText.w0 != 0 && gCardText.w24 != 0 && gCardText.w18 != 0) {
        if (gCardText.w14 == 0) {
            CardText_StartPage(1);
            Sound_PlayEffect(0x35, -1, 0, 1);
        }
    }
}
