#ifndef GAME_OBJECT_TRACKS_H_
#define GAME_OBJECT_TRACKS_H_

#include "../game/object3d.h"

typedef struct {
    signed int on : 1, forward : 1, backward : 1, stepForward : 1, stepBackward : 1,
        loop : 1, done : 1, rest : 25;
} TrackFlags;

typedef struct {
    signed int on : 1, forward : 1, backward : 1, stepForward : 1, stepBackward : 1,
        loop : 1, frame : 16, done : 1, rest : 9;
} MatrixFlags;

typedef struct {
    signed int index : 10, frame : 10, rest : 12;
} ColourPosition;

typedef struct {
    TrackFlags flags;
    ColourPosition values[COLOUR_CURVES];
} ColourState;

typedef struct {
    short tick, index;
} MatrixPosition;

typedef struct {
    MatrixFlags flags;
    MatrixPosition values[MATRIX_CURVES];
} MatrixState;

typedef struct {
    signed int index : 10, previous : 10, tick : 10, rest : 2;
} TrackPosition;

typedef struct {
    signed int on : 1, forward : 1, backward : 1, stepForward : 1, stepBackward : 1,
        loop : 1, done : 1, rest : 25;
    TrackPosition pos;
} FrameState;

#endif /* GAME_OBJECT_TRACKS_H_ */
