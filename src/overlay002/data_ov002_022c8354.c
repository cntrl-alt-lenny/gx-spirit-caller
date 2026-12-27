/* data_ov002_022c8354: the last five steps of Ov002_RunEndPhase, called one after the other.
 * Each gets the player and returns 0 while it is not done. */
typedef int DuelStep();

extern DuelStep Ov002_EndPhaseCrushCardVirus;
extern DuelStep Ov002_EndPhaseDeckDevastationVirus;
extern DuelStep Ov002_EndPhasePikerusSecondSight;
extern DuelStep Ov002_EndPhaseFinalCountdown;
extern DuelStep Ov002_EndPhaseCard5181;

DuelStep *const data_ov002_022c8354[5] = {
    Ov002_EndPhaseCrushCardVirus,
    Ov002_EndPhaseDeckDevastationVirus,
    Ov002_EndPhasePikerusSecondSight,
    Ov002_EndPhaseFinalCountdown,
    Ov002_EndPhaseCard5181,
};
