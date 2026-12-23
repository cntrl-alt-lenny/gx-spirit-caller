/* Remember the two cards of the message and work out where each one lies.
 * C++ like the original (the file's static constructor is 022ca808 or 022ca834): only there does
 * assigning a small structure read the parameter again. */
struct Card { unsigned short side : 1, kind : 5, index : 8, unused : 2; };

struct Message {
    char unk0[0xc6a];
    Card first, second;
    char unkc6e[0x1e];
    int firstPosition[3], secondPosition[3];
};

extern "C" int func_ov002_022b867c(Message *message, int side, int kind, int index, int *position);

extern "C" int func_ov002_022b8430(Message *message, Card first, Card second) {
    message->first = first;
    func_ov002_022b867c(message, first.side, first.kind, first.index, message->firstPosition);
    message->second = second;
    func_ov002_022b867c(message, second.side, second.kind, second.index, message->secondPosition);
    return 1;
}
