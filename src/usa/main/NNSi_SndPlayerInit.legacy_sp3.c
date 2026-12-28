#include <nnsys/fnd.h>

typedef struct {
    int f_0;
    int f_4;
    unsigned short h_8;
    unsigned short h_a;
} state_4cl_t;

typedef struct {
    char pad0[0x2c];
    unsigned char f_2c;
    char pad1[0xf];
    unsigned char f_3c;
    char pad2[7];
} Entry;

typedef struct {
    state_4cl_t list0;
    state_4cl_t list1;
    int f_18;
    int f_1c;
    unsigned char f_20;
    char pad[3];
} Group;

extern state_4cl_t gSndSeqPlayerPriorityList;
extern state_4cl_t gSndFreeSeqPlayers;
extern Entry gSndSeqPlayers[];
extern Group gNNSi_SndPlayers[];

void NNSi_SndPlayerInit(void) {
    int i;
    Entry *p;
    Group *g;

    NNS_FndInitList(&gSndSeqPlayerPriorityList, 0x14);
    NNS_FndInitList(&gSndFreeSeqPlayers, 0x14);
    p = gSndSeqPlayers;
    for (i = 0; i < 0x10; i++, p++) {
        p->f_2c = 0;
        p->f_3c = i;
        NNS_FndAppendListObject((char *)&gSndFreeSeqPlayers, (char *)p);
    }
    g = gNNSi_SndPlayers;
    for (i = 0; i < 0x20; i++, g++) {
        NNS_FndInitList(&g->list0, 0xc);
        NNS_FndInitList(&g->list1, 0);
        g->f_20 = 0x7f;
        g->f_18 = 1;
        g->f_1c = 0;
    }
}
