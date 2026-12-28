typedef struct {
    int count;
    int entry[1];
} RelTable;

typedef struct {
    char _pad[0x08];
    int rel[8];
} Hdr;

typedef struct {
    char _pad[0x8c];
    Hdr *h;
} Mgr;

extern Mgr *gSndArcCurrent;

struct SndArcPlayerInfo;
struct SndArcPlayerInfo *NNS_SndArcGetPlayerInfo(int idx) {
    Mgr *g = gSndArcCurrent;
    int o = g->h->rel[4];
    RelTable *t;
    int v;
    void *result;

    if (o == 0) {
        t = 0;
    } else {
        t = (RelTable *)((char *)g->h + o);
    }
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        return 0;
    }
    if ((unsigned int)idx >= (unsigned int)t->count) {
        return 0;
    }
    v = t->entry[idx];
    {
        char *h_reload = (char *)g->h;

        if (v == 0) {
            result = 0;
        } else {
            result = h_reload + v;
        }
    }
    return result;
}
