/* Ov002_CanActivateVolcanicEruption -- two global guards then guarded call */

typedef struct Entity {
    unsigned short field0;
    unsigned short a : 1;
    unsigned short b : 5;
    unsigned short c : 6;
    unsigned short   : 4;
} Entity;

extern int data_ov002_022d016c[];
extern int Ov002_CountFaceUpSlotMatches(int self, int x);

int Ov002_CanActivateVolcanicEruption(Entity *p)
{
    if (data_ov002_022d016c[0xcec / 4] != (int)p->a)
        return 0;
    if (data_ov002_022d016c[0xcf8 / 4] != 5)
        return 0;
    return Ov002_CountFaceUpSlotMatches(p->a, 0x1aa7) > 0 ? 1 : 0;
}
