/* nnsys/snd_arc_info.h: NitroSystem: entries of the sound archive.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NNSYS_SND_ARC_INFO_H_
#define NNSYS_SND_ARC_INFO_H_

#ifdef __cplusplus
extern "C" {
#endif

/* The archive in use. */
void *NNS_SndArcGetCurrent(void);
void *NNS_SndArcGetSeqInfo(int sequence);
void *NNS_SndArcGetBankInfo(int bank);
void *NNS_SndArcGetWaveArcInfo(int waveArchive);

#ifdef __cplusplus
}
#endif

#endif
