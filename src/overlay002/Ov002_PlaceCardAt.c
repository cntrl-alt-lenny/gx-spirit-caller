struct Rec { unsigned int id : 13; unsigned int flag13 : 1; unsigned int mid : 8; unsigned int hi : 8; };

extern void func_ov002_021b229c(struct Rec *p);
extern void func_ov002_021b27a4(int v);
extern void Ov002_InitMonsterSlot(int a0, int kind, struct Rec *p, int hi, int lo);
extern void Ov002_InitSpellOrTrapSlot(int a0, int kind, struct Rec *p, int lo);
extern void Ov002_PutOnTopOfDeck(int a0, struct Rec *p);
extern void Ov002_PutOnBottomOfDeck(int a0, struct Rec *p);
extern void Ov002_AddToExtraDeck(int a0, struct Rec *p);
extern void Ov002_AddToGrave(struct Rec *p);
extern void Ov002_AddToRemoved(struct Rec *p, int v);
extern int Ov002_AddToHand(int a0, struct Rec *p);

void Ov002_PlaceCardAt(int arg0, int kind, int v, struct Rec *p) {
    switch (kind) {
    case 12:
        Ov002_AddToExtraDeck(arg0, p);
        break;
    case 13:
        if (v != 0)
            Ov002_PutOnBottomOfDeck(arg0, p);
        else
            Ov002_PutOnTopOfDeck(arg0, p);
        break;
    case 14:
        Ov002_AddToGrave(p);
        break;
    case 15:
        Ov002_AddToRemoved(p, v);
        break;
    case 11:
        Ov002_AddToHand(arg0, p);
        break;
    case 16:
        break;
    default:
        if (kind < 5)
            Ov002_InitMonsterSlot(arg0, kind, p, ((unsigned short)v >> 8) & 0xff, v & 0xff);
        else
            Ov002_InitSpellOrTrapSlot(arg0, kind, p, v & 0xff);
        break;
    }
    if (kind != 11 && kind != 12 && kind != 13)
        return;
    func_ov002_021b229c(p);
    func_ov002_021b27a4(p->hi * 2 + p->flag13);
}
