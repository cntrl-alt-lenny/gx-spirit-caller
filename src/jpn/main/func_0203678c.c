struct S0203624c;
extern void Sound_StopLinkedEntries(struct S0203624c *p, int v);
extern unsigned char gSound[];
struct Header { char pad[0x59]; signed char kind; };
struct Entry { struct Header *head; char pad04[0x30]; unsigned int card; char pad38[0x32]; signed char active; char pad6b[4]; signed char order; char pad70[8]; };
extern struct Entry data_0219b860[];
int func_0203678c(unsigned int card, struct Entry *exclude) {
    int i;
    struct Entry *best;
    int limit;
    int priority;
    struct Entry *entry;
    struct Entry *other;
    int order;
    int type;
    unsigned int word;
    int id;
    type = (card >> 20) & 15;
    if (type != 3 && type != 4) return 0;
    priority = (*(unsigned char **)(gSound + 0x34))[(unsigned short)card * 12] & 0x7f;
    other = 0;
    best = 0;
    entry = data_0219b860;
    limit = 0x8000;
    for (i=0; i<24; i++, entry++) {
        if (entry->active < 0 || entry == exclude) continue;
        word = entry->card;
        if (!(word & 0x1000000)) continue;
        id = (unsigned short)word * 12;
        type = (word >> 20) & 15;
        order = entry->order;
        if (order < 0 || order >= limit) continue;
        if (((*(unsigned char **)(gSound + 0x34))[id] & 0x7f) > priority) continue;
        if ((unsigned int)(type-3) > 1) continue;
        if (entry->head->kind == 1) { limit=order; best=entry; }
        else other=entry;
    }
    if (best == 0) {
        if (other == 0) return 0;
        card=other->card;
        entry=data_0219b860;
        for (i=0; i<24; i++,entry++) {
            if (entry->active >= 0 && entry != exclude && (entry->card & 0x1000000) && entry->card == card)
                Sound_StopLinkedEntries((struct S0203624c *)entry,0);
        }
        return 1;
    }
    Sound_StopLinkedEntries((struct S0203624c *)best,0);
    return 1;
}
