/* Look up the duelist using the first halfword of the 12-byte deck record. */

extern unsigned short data_020b51e0[];
extern int Duelist_GetForPerson(unsigned int x);

int Deck_GetDuelist(int i) {
    return Duelist_GetForPerson(*(unsigned short *)((char *)data_020b51e0 + i * 12));
}
