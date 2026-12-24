#include <nitro/mi.h>

extern unsigned int Card_GetId(int id);
/* This caller passes the whole 32-bit card id, as in Deck_MakeRandom. */
extern int Card_GetDeckLimit(int id);
extern int gCardTableLength;
extern unsigned char gOv006_CardLimits[];
extern unsigned char data_ov006_0225bdc1[];

int Ov006_LoadCardLimits(int unused0)
{
    int i;
    unsigned char *p;
    int count;

    Fill32(0, gOv006_CardLimits, 0x5f0);
    i = 1;
    count = gCardTableLength;
    if (i < count) {
        p = data_ov006_0225bdc1;
        do {
            *p++ = Card_GetDeckLimit(Card_GetId(i));
            i++;
        } while (i < count);
    }
    return 1;
}
