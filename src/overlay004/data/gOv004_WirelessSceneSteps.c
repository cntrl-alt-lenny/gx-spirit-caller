/* The steps of the wireless scene, called one after the other: init, first screen, update,
 * finish; 0 ends the list. As addresses: the baseline names these functions. */
typedef void *Ov004StepFn;

Ov004StepFn gOv004_WirelessSceneSteps[5] = {
    (Ov004StepFn)0x021cab44,
    (Ov004StepFn)0x021caedc,
    (Ov004StepFn)0x021cb060,
    (Ov004StepFn)0x021cb290,
    0,
};
