#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

typedef struct Node {
    int f0;
    struct Node *next;
    char pad[0x10];
    void *link;
} Node;

typedef struct {
    Node *head;
    void *tail;
} Slot;

typedef struct {
    char pad[0x18];
    Slot slot[1];
} Obj;

typedef struct {
    unsigned int id;
    unsigned short ids[4];
} Group;

typedef struct {
    unsigned int low24 : 24;
    unsigned int hibyte : 8;
} Packed;

extern int LoadSingleWaves(void *a, void *q, int key, int c, int d);
extern int func_02089d88(int file, int param1, int param2);
extern int NNSi_SndArcLoadWaveArc(int waveArchive, unsigned int flags, int a2, int a3, int *out);
extern void SND_AssignWaveArc(Obj *o, int i, Node *t);

int NNSi_SndArcLoadBank(int id, unsigned int flags, int a2, int a3, int *out) {
    Group *group = NNS_SndArcGetBankInfo(id);
    int result;
    int i;
    int child;
    Packed *p;
    int error;

    if (group == 0) {
        return 4;
    }
    if (flags & 2) {
        result = func_02089d88(group->id, a2, a3);
        if (result == 0) {
            return 8;
        }
    } else {
        result = NNS_SndArcGetFileAddress(group->id);
    }
    for (i = 0; i < 4; i++) {
        if (group->ids[i] == 0xffff) {
            continue;
        }
        p = NNS_SndArcGetWaveArcInfo(group->ids[i]);
        if (p == 0) {
            return 5;
        }
        error = NNSi_SndArcLoadWaveArc(group->ids[i], flags, a2, a3, &child);
        if (error != 0) {
            return error;
        }
        if ((p->hibyte & 1) && (flags & 4)) {
            if (LoadSingleWaves((void *)child, (void *)result, i, p->low24, a2) == 0) {
                return 9;
            }
        }
        if (result != 0 && child != 0) {
            SND_AssignWaveArc((Obj *)result, i, (Node *)child);
        }
    }
    if (out != 0) {
        *out = result;
    }
    return 0;
}
