extern unsigned int Card_GetType(int);
extern int Card_GetMaxCounters(int);
extern char data_ov002_022d008c[];
extern char data_ov002_022cf08c[];
extern int Ov002_SlotHasEffect(int,int,int);
extern int func_ov002_021b9d20(int,int);
extern int Ov002_GetSlotCardId(int,int);
extern int Ov002_CountActiveCardsOf(int,int,int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_CountFaceUpSlotMatches(int,int);
extern int Ov002_CountSlotMatches(int,int);
extern int Ov002_CountMonsters(int);
extern int Ov002_CountMonstersByFaceAndPosition(int,unsigned short,unsigned short);
extern int Ov002_CountMonstersByFace(int,int);
extern int Ov002_CountFreeMonsterZones(int);
extern int func_ov002_021bd37c(int,int);
extern int Ov002_IsFieldSpell(int);
extern int Ov002_CountInHandByType(int,int);
extern int Ov002_CountInHand(int,int);
extern int Ov002_CountListableCards(int,int,int);
extern int Ov002_CanStillEnterBattlePhase(int);
extern int func_ov002_0227b7cc(int);
extern int func_ov002_0227d310(int);
extern int func_ov002_02280c08(int,int,int,int,int);
extern int func_ov002_02281884(int player, int id);
extern int func_ov002_02281964(int);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
int func_ov002_0227b8c8(int player, int id, int flag, int other) {
    int temp;
    int i;
    if (*(int *)(data_ov002_022d008c + 0xcf8) == 3) {
        if (Ov002_SlotHasEffect(player, 11, 0x1669) != 0) return 1;
    }
    if (Ov002_CountActiveCards(0x135d) > 0) flag = 1;
    switch (id) {
    case 0xfe0:
        if (flag != 0 && Ov002_CountFreeMonsterZones(player) >= 2 && Ov002_CountSlotMatches(player, 0x12c5) != 0) return 0;
        break;
    case 0x119a:
    case 0x128a:
    case 0x128e:
    case 0x1293:
    case 0x1334:
    case 0x1341:
    case 0x14c6:
    case 0x1617:
    case 0x170c:
    case 0x1918:
    case 0x19c6:
        if (other == 0 && flag == 0) return 0;
        break;
    case 0xfb6:
    case 0x101e:
    case 0x11a6:
    case 0x139c:
    case 0x13ad:
    case 0x144d:
    case 0x148c:
    case 0x14cb:
    case 0x156b:
    case 0x158b:
    case 0x15da:
    case 0x172e:
    case 0x1807:
    case 0x180b:
    case 0x180c:
    case 0x183a:
    case 0x1868:
    case 0x19bc:
    case 0x1a1e:
    case 0x1a80:
        if (flag == 0) return 0;
        break;
    case 0x1ae0:
    case 0x1ae2:
    case 0x1ae3:
    case 0x1ae4:
    case 0x1ae5:
    case 0x1ae6:
    case 0x1ae7:
        if (flag == 0 && *(int *)(data_ov002_022cf08c + (player & 1) * 0x868) >= 3000) return 0;
        break;
    case 0x1aae:
    case 0x1aaf:
    case 0x1ab0:
        if (other == 0 && flag == 0 && Ov002_CountListableCards(player, id, 0) != 0) return 0;
        break;
    case 0x1ab1:
        if (Ov002_CountListableCards(player, id, 0) != 0) return 0;
        break;
    case 0x12bb:
        if (flag == 0 && Ov002_CountMonstersByFace(1 - player, 1) != 0) return 0;
        break;
    case 0x1694:
        if (flag == 0) { temp = Ov002_CountMonsters(0); return temp + Ov002_CountMonsters(1) > 0; }
        break;
    case 0x1281:
    case 0x1284:
        if (Ov002_CountMonsters(1 - player) != 0) return 0;
        break;
    case 0x12a8:
    case 0x13cd:
    case 0x1706:
    case 0x1709:
        if (flag == 0 && Ov002_IsFieldSpell(0x10f4) != 0) return 0;
        break;
    case 0x13a7:
        if (*(int *)(data_ov002_022cf08c + (player & 1) * 0x868) > 2000) return 0;
        break;
    case 0x14d7:
        if (Ov002_CountInHandByType(player, 1) > 1) return 0;
        break;
    case 0x147a:
        if (Ov002_CountFaceUpCardsOf(player, 0x146f) == 0) return 1;
        break;
    case 0x118a:
        if (func_ov002_02281884(player, 0x142a) != 0) return 0;
        break;
    case 0x14ac:
        if (other == 0 && Ov002_CountMonsters(1 - player) != 0) return 0;
        break;
    case 0x1612:
        for (i = 0; i < 10; i++) { temp = Card_GetMaxCounters(Ov002_GetSlotCardId(player, i)); if (temp != 0 && func_ov002_021b9d20(player, i) < temp) return 0; }
        break;
    case 0x161c:
        if (flag == 0 && func_ov002_02281964(player) != 0) return 0;
        break;
    case 0x1399:
        if (flag == 0) { temp = Ov002_CountMonsters(player); if (temp >= Ov002_CountMonsters(1 - player)) return 0; }
        break;
    case 0x1744:
    case 0x1755:
    case 0x1756:
    case 0x1863:
        if (flag == 0) { temp = Ov002_CountFaceUpMonstersOfType(player, Card_GetType(id)); if (temp >= Ov002_CountMonsters(1 - player)) return 0; }
        break;
    case 0x17dd:
        if (flag == 0 && Ov002_CountInHand(player, 0xff8) != 0) return 0;
        break;
    case 0x1836:
        if (flag == 0 && *(int *)(data_ov002_022cf08c + (player & 1) * 0x868) >= 4000) return 0;
        break;
    case 0x1523:
        if (flag == 0) { temp = func_ov002_02280c08(player, 1 - player, -1, 1, 0); if (temp <= 1100 || temp >= 1900) return 0; }
        break;
    case 0x189a:
        if (flag == 0 && Ov002_CountInHand(player, 0xfa7) != 0) return 0;
        break;
    case 0x1821:
        if (flag == 0 && Ov002_CountInHand(player, 0x1820) != 0) return 0;
        break;
    case 0x185d:
        if (flag == 0 && Ov002_CountMonsters(player) != 0) return 0;
        break;
    case 0x18b6:
        if (flag == 0 && Ov002_CountMonstersByFaceAndPosition(player, 0, 1) != 0) return 0;
        break;
    case 0x16bc:
        if (flag == 0 && func_ov002_021bd37c(player, 3) != 0) return 1;
        break;
    case 0x17de:
        if (flag == 0 && func_ov002_02281884(player, 0x12dc) != 0) return 0;
        break;
    case 0x1813:
    case 0x1815:
    case 0x195a:
        return 1;
        break;
    case 0x129a:
    case 0x1439:
    case 0x1621:
    case 0x1639:
    case 0x1743:
    case 0x1829:
    case 0x18c3:
    case 0x1a07:
        return 0;
        break;
    case 0x191c:
        if (Ov002_CountFaceUpMonstersOfType(player, 7) != 0) return 0; if (Ov002_CountActiveCardsOf(player, 0x1357, -1) != 0 && func_ov002_02281884(player, 0x198e) != 0) return 0;
        break;
    case 0x182d:
        if (Ov002_CountActiveCards(0x140e) != 0 || Ov002_CountActiveCards(0x17a6) != 0) return 0;
        break;
    case 0x1914:
        if (flag == 0) { if (Ov002_CountFaceUpSlotMatches(0, 0x1784) == 0 && Ov002_CountFaceUpSlotMatches(1, 0x1784) == 0) return 1; return 0; }
        break;
    case 0x16bf:
        if (flag != 0) return 0;
        break;
    }
    if (Ov002_CanStillEnterBattlePhase(player) != 0 && func_ov002_02281884(player, 0x142a) != 0 && func_ov002_0227d310(id) != 0) return 0;
    if (flag == 0 && func_ov002_0227b7cc(id) != 0) return 1;
    return -1;
}
