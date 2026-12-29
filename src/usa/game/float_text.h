#ifndef GAME_FLOAT_TEXT_H_
#define GAME_FLOAT_TEXT_H_

typedef struct { char text[9]; } String9;
typedef struct { char text[5]; } String5;

extern const String5 gNanString;
extern const String9 gStrtoldInfinity;

#endif
