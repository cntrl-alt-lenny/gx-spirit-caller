#ifndef GAME_GEOMETRY_STATE_H_
#define GAME_GEOMETRY_STATE_H_

typedef struct {
    int count;
    int data[0xc0];   /* command words including parameters */
} GeometryBuffer;

extern GeometryBuffer *gG3dGeBuffer;
extern GeometryBuffer gG3dCommandBuffer;    /* the one of the 3D library */
extern volatile int gNNS_G3dGeIsSendingDL;
extern int gNNS_G3dGeSendDLFast;
extern unsigned int gG3dGlobal_LightColors[];
extern unsigned int gG3dGlobal_LightVectors[];

extern void G3d_InstallCommandBuffer(GeometryBuffer *buffer);

#endif /* GAME_GEOMETRY_STATE_H_ */
