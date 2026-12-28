/* Does nothing: Snd_SelectCaptureEffect takes its address. The name is the address, so each region has its
 * own file. */
void Snd_SkipCaptureEffect(short *left, short *right, unsigned int size, void *state) {
}
