/* One language of the game over screen. */
#ifndef GAME_OV022_MESSAGE_H_
#define GAME_OV022_MESSAGE_H_

/* The letters of the message, from left to right. */
#define MESSAGE_LETTERS 13          /* "FIN DEL JUEGO", the longest */
#define SPACE -1

typedef struct {
    short letters[MESSAGE_LETTERS]; /* cells of game_over01, or SPACE */
    short length;
} Message;

/* The second label starts at the length of the first message. */
typedef struct {
    short firstLength;
    Message others[5];
} MessageTail;

#endif
