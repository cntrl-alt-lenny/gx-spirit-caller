/* Plane mask and display on bit in the main and sub display control registers. */
#ifndef GAME_DISPLAY_CONTROL_H_
#define GAME_DISPLAY_CONTROL_H_

typedef struct {
    unsigned : 8;
    unsigned planes : 5;
    unsigned : 3;
    unsigned isOn : 1;
    unsigned : 15;
} DisplayControl;

#endif
