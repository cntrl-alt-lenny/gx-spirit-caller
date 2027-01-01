# Batch factory-0101-last-data

1 January 2027. Written and integrated by Claude Opus 5.6 as Brain. The pull request names the reviewers and
gives the result of the full three-version gate.

| Initialised data in C | EUR | USA | JPN |
|---|---:|---:|---:|
| before | 99.2% | 98.7% | 98.7% |
| now | 99.6% | 99.6% | 99.6% |

- **New in C in all three versions:** `gFunctionInfos` (65 functions of the C and runtime libraries),
  `gOv000_DuelPlaces`, `gOv000_BlackBackground`, `gOv002_CursorDownAreas`, `gOv011_IslandPositions`,
  `gDuelEffectsMesh14TexCoords`, and the last 17 of the 206 lines of `gOv021_RollLines`.
- `gGsKeyNames` was a listing in EUR and is C now.
- **In USA and JPN, where only EUR had it in C:** `gSinCosTable_From2500`, the tables of the back button in
  overlay 0, `gOv018_SpriteFiles`, and `gOv011_GoalPoints` with `gOv011_PlaceList`, whose file is one again.
- Five labels got a size in `symbols.txt`, because unknown words follow their object.

## Left out in each version

No file covers these 536 bytes:

- The map tables of overlay 11 from `gOv011_AreaRoutes` on, and six words before `gOv011_PlacePictures`.
- `gFsDigestHmacKey`, the bytes of a key.
- Padding before `.bss`, and 21 words that no code is known to read.

Another 1,440 bytes, `libs/dtcm/dtcm_data.s`, are still a listing.
