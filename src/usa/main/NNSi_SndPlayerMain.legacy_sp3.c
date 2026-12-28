#include <nnsys/fnd.h>
#include <nnsys/snd.h>
#include "../game/library_objects.h"

extern void ShutdownPlayer(SndSeqPlayer *player);
extern void ForceStopSeq(SndSeqPlayer *player);
extern int NNSi_SndFaderIsFinished(SndFader *fader);
extern void NNSi_SndFaderUpdate(SndFader *fader);
extern void SND_SetPlayerVolume(int player, int volume);
extern void SND_StartPreparedSeq(int player);
extern int SND_IsFinishedCommandTag(unsigned int tag);
extern int SND_GetPlayerStatus(void);
extern FndList gSndSeqPlayerPriorityList;
extern const short gSndVolumeTenthDb[128]; /* tenths of a decibel for a volume of 0 to 127 */

/* Once a frame: frees the players whose sequence ended, fades and sends the volumes, and starts
 * the prepared sequences. */
void NNSi_SndPlayerMain(void) {
    int playing = SND_GetPlayerStatus();
    SndSeqPlayer *player = NNS_FndGetNextListObject(&gSndSeqPlayerPriorityList, 0);
    SndSeqPlayer *next;
    int faded, extra, initial, group, decibel; /* this order is needed for the match */
    int groupVolume, initialVolume, volume;
    int fadeVolume; /* 8 fraction bits */
    SndPlayerGroup *playerGroup;

    if (player == 0) {
        return;
    }
    do {
        next = NNS_FndGetNextListObject(&gSndSeqPlayerPriorityList, player);
        if (player->started == 0) {
            if (SND_IsFinishedCommandTag(player->commandTag) != 0) {
                player->started = 1;
            }
        }
        if (player->started != 0 && (playing & (1 << player->playerNo)) == 0) {
            ShutdownPlayer(player);
        } else {
            NNSi_SndFaderUpdate(&player->fader);
            playerGroup = player->group;
            volume = player->volume;
            initialVolume = player->initialVolume;
            groupVolume = playerGroup->volume;
            extra = gSndVolumeTenthDb[volume];
            initial = gSndVolumeTenthDb[initialVolume];
            group = gSndVolumeTenthDb[groupVolume];
            fadeVolume = NNSi_SndFaderGet(&player->fader);
            faded = gSndVolumeTenthDb[fadeVolume >> 8];
            decibel = (group + (initial + extra)) + faded;
            if (decibel < -32768) {
                decibel = -32768;
            } else if (decibel > 32767) {
                decibel = 32767;
            }
            if (decibel != player->decibel) {
                SND_SetPlayerVolume(player->playerNo, decibel);
                player->decibel = decibel;
            }
            if (player->status == SND_SEQPLAYER_FADING_OUT &&
                NNSi_SndFaderIsFinished(&player->fader) != 0) {
                ForceStopSeq(player);
            }
            if (player->startPending != 0) {
                SND_StartPreparedSeq(player->playerNo);
                player->startPending = 0;
            }
        }
        player = next;
    } while (player != 0);
}
