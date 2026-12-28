#include "../game/ov000_story.h"

/* The field of view is entry 215 of the sines and cosines, about 19 degrees; gSinCosTable_From192 is entry
 * 192 of the same table. */
extern const short gSinCosTable_From192[][2];

void Ov000_InitCamera(int unk140_4, int unk140_9) {
    Camera *camera;

    if (!gOv000_Camera) {
        gOv000_Camera = &gOv000_DefaultCamera;
    }
    camera = gOv000_Camera;
    Fill32(0, camera, 4);           /* four bytes only, not the whole camera */

    camera->fovySin = gSinCosTable_From192[215 - 192][0];
    camera->fovyCos = gSinCosTable_From192[215 - 192][1];
    camera->aspect = 0x1555;        /* 4/3 */
    camera->nearClip = FX(1);
    camera->farClip = FX(512);
    camera->unk14 = 0;
    camera->unk18 = -FX(191);
    camera->unk20 = 0;
    camera->unk1c = FX(255);
    camera->view.target.x = 0;
    camera->view.target.y = 0;
    camera->view.target.z = 0;
    Ov000_SetCameraAngles(0, 0, 0);
    camera->distance = 0;
    camera->view.position.x = 0;
    camera->view.position.y = FX(10);
    camera->view.position.z = FX(10);
    camera->mode = CAMERA_AROUND_TARGET;
    camera->unk140_4 = unk140_4;
    camera->unk140_9 = unk140_9;
    Ov000_StepCameraMove();
    Ov000_ApplyCameraAngles(camera);
}
