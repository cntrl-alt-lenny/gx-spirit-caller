/* Sound_UpdatePlaybackThunk: calls Sound_UpdatePlayback, one step of the sound. */

extern void Sound_UpdatePlayback(void); /* update active sounds and their playback times */

void Sound_UpdatePlaybackThunk(void) {
    Sound_UpdatePlayback();
}
