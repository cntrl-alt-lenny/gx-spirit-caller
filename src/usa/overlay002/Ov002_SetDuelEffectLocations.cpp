/* Remember the two cards of the message and work out where each one lies.
 * C++ is inferred: four C forms do not match, because only C++ reads the parameter again when a
 * small structure is assigned. */
struct Card { unsigned short side : 1, kind : 5, index : 8, unused : 2; };

struct Message {
    char unk0[0xc6a];
    Card first, second;
    char unkc6e[0x1e];
    int firstPosition[3], secondPosition[3];
};

extern "C" int Ov002_GetDuelEffectPosition(Message *effects, int player, int area, int index,
        int *out);

extern "C" int Ov002_SetDuelEffectLocations(Message *message, Card first, Card second) {
    message->first = first;
    Ov002_GetDuelEffectPosition(message, first.side, first.kind, first.index, message->firstPosition);
    message->second = second;
    Ov002_GetDuelEffectPosition(message, second.side, second.kind, second.index, message->secondPosition);
    return 1;
}
