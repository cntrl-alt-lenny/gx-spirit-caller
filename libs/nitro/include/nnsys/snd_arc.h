/* nnsys/snd_arc.h: NitroSystem: files of the sound archive.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NNSYS_SND_ARC_H_
#define NNSYS_SND_ARC_H_

#ifdef __cplusplus
extern "C" {
#endif

/* The address is a number, as in the archive; 0 when the file is not in memory. */
void NNS_SndArcSetFileAddress(unsigned int file, unsigned int address);
unsigned int NNS_SndArcGetFileAddress(unsigned int file);

#ifdef __cplusplus
}
#endif

#endif
