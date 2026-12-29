#ifndef GAME_SCRIPT_MOTION_H_
#define GAME_SCRIPT_MOTION_H_

typedef struct ScriptMotionCommand {
    unsigned int durationAndMode, xy, z;
} ScriptMotionCommand;

extern ScriptMotionCommand **Script_GetMotionData(int index, int *startFrame);

#endif /* GAME_SCRIPT_MOTION_H_ */
