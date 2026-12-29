#ifndef GAME_ADPCM_STATE_H_
#define GAME_ADPCM_STATE_H_

/* A block starts with the sample and step index. The decoder uses the fourth
 * byte for the channel number when saving the state between reads. */
typedef struct {
    short sample;
    unsigned char index;
    unsigned char channel;
} AdpcmState;

#endif /* GAME_ADPCM_STATE_H_ */
