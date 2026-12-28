typedef unsigned long long u64;
typedef struct {
    u64 state;
    u64 multiplier;
    u64 increment;
} RandomState;

extern RandomState gRandom;
extern int Duelist_PickCardOfKind(int duelist, int kind);

int Duelist_PickCard(int duelist) {
    int roll;
    int kind = 2;

    gRandom.state = gRandom.multiplier * gRandom.state + gRandom.increment;
    roll = (int)(((u64)(unsigned int)(gRandom.state >> 32) * 101) >> 32);
    if (roll < 5) {
        kind = 0;
    } else if (roll < 30) {
        kind = 1;
    }
    return Duelist_PickCardOfKind(duelist, kind);
}
