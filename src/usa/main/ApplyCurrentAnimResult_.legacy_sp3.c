#include "../game/scene2d.h"
#include "../game/library_objects.h"

extern G2dAnimElement *NNS_G2dGetAnimCtrlCurrentElement(AnimationControl *control);
extern void NNSi_G2dSrtcInitControl(G2dSrtControl *srt, int type);
extern void NNSi_G2dSrtcSetSRTScale(G2dSrtControl *srt, int scaleX, int scaleY);
extern void NNSi_G2dSrtcSetSRTRotZ(G2dSrtControl *srt, unsigned short rotZ);
extern void NNSi_G2dSrtcSetTrans(G2dSrtControl *srt, short x, short y);
extern void NNS_G2dSetCellTransferStateRequested(int handle, int src, int size);

/* The members from transform on are the SRT control. */
#define SRT(anim) ((G2dSrtControl *)&(anim)->transform)

static inline int hasTransferState(const CellAnimation *anim) {
    return anim->unk34 != -1 ? 1 : 0; /* unk34: the cell transfer state, -1 for none */
}

/* Takes the cell and the SRT values of the present frame into the cell animation. */
void ApplyCurrentAnimResult_(CellAnimation *anim) {
    G2dAnimElement *element;
    G2dCellBank *bank;
    unsigned int type;

    if (((G2dAnimFrame *)anim->control.frame)->frames == 0) {
        return;
    }
    element = NNS_G2dGetAnimCtrlCurrentElement(&anim->control);
    bank = (G2dCellBank *)anim->cellBank;
    anim->currentCell = NNS_G2dGetCellDataByIdx(bank, element->index);
    type = ((G2dAnimSequence *)anim->control.sequence)->type & 0xff;
    NNSi_G2dSrtcInitControl(SRT(anim), G2D_SRT_ENABLED);
    if (type != G2D_ELEMENT_INDEX) {
        if (type == G2D_ELEMENT_INDEX_T) {
            NNSi_G2dSrtcSetTrans(SRT(anim), element->u.t.x, element->u.t.y);
        } else {
            NNSi_G2dSrtcSetSRTScale(SRT(anim), element->u.srt.scaleX, element->u.srt.scaleY);
            NNSi_G2dSrtcSetSRTRotZ(SRT(anim), element->rotZ);
            NNSi_G2dSrtcSetTrans(SRT(anim), element->u.srt.x, element->u.srt.y);
        }
    }
    switch (bank->transfer != 0) {
    case 0:
        return;
    }
    switch (hasTransferState(anim)) {
    case 0:
        return;
    }
    {
        G2dCellTransfer *transfer = &bank->transfer->cells[element->index];

        NNS_G2dSetCellTransferStateRequested(anim->unk34, transfer->src, transfer->size);
    }
}
