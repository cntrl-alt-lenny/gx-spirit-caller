#ifndef GAME_STREAM_COMMAND_H_
#define GAME_STREAM_COMMAND_H_

typedef struct StreamCommand {
    char pad00[8];
    struct SndArcStrmPlayer *player;
} StreamCommand;

#endif /* GAME_STREAM_COMMAND_H_ */
