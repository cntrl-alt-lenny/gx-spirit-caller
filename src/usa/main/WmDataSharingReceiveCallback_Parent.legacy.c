#include <nitro/os_irq.h>

typedef unsigned short u16;
typedef struct State {
    u16 data[4][0x100];
    u16 values[4];
    u16 index;
    char pad80a[0xe];
    u16 mode;
    u16 pad81a;
    u16 status;
} State;

typedef struct Event {
    u16 unknown0;
    u16 type;
    u16 code;
    char pad6[6];
    void *data;
    u16 size;
    u16 bit;
    char pad14[8];
    State *state;
} Event;
extern void WmDataSharingReceiveData(State *, int bit, void *src);
extern void WmDataSharingSendDataSet(State *, int flag);

void WmDataSharingReceiveCallback_Parent(Event *event) {
    State *state = event->state;

    if (state == 0) {
        return;
    }
    if (event->type == 0) {
        switch (event->code) {
        case 21:
            WmDataSharingReceiveData(state, event->bit, event->data);
            WmDataSharingSendDataSet(state, 0);
            break;
        case 7:
            WmDataSharingSendDataSet(state, 0);
            break;
        case 9:
            case 26: {
                u16 bit = event->bit;
                unsigned int mask = 1U << bit;
                int irq = OS_DisableIrq();
                u16 index = state->index;

                mask = ~mask;
                state->data[index][0] &= mask;
                if (state->mode == 1) {
                    index = (index + 1) & 3;
                    state->data[index][0] &= mask;
                }
                OS_RestoreIrq(irq);
                WmDataSharingSendDataSet(state, 0);
                if (state->mode == 1) {
                    WmDataSharingSendDataSet(state, 0);
                }
                break;
            }
        case 25:
            break;
        }
    } else {
        state->status = 5;
    }
}
