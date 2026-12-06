# Chapter 1 City Graybox: Opening Street, Impact Corridor, Transit Rescue

## Purpose
AOWChapterOneCityGraybox is the first connected, editor-placeable spatial blockout for The Day Earth Fell. It uses Unreal Engine's built-in /Engine/BasicShapes/Cube mesh, so the spaces have visible, collidable geometry before production environment art exists.

## Placement and orientation
1. Compile the EndOfWorld module in Unreal Engine 5.4.
2. Create a temporary test level and place one AOWChapterOneCityGraybox actor.
3. Keep actor rotation at zero. Local +X is the intended forward travel direction; place PlayerStart near the negative-X end.
4. Keep LayoutScale=1 initially. Generated cube pieces block collision.
5. Use the C1_ arrow markers as transform references for PlayerStart, encounter spawn points, objective triggers and rescue actors. GetMarkerTransform is Blueprint-callable/pure.

## Connected spaces
| Space | Approximate X span | Layout intent |
|---|---:|---|
| Opening street | -12,000 to -4,000 cm | Contemporary city street, sidewalks, building massing, parked-car cover and first-contact approach |
| First impact corridor | -4,000 to +4,000 cm | Impact core, damaged building masses, rubble, fallen sign, wrecked bus, overhead debris and left/right routes |
| Transit rescue | +4,000 to +12,800 cm | Station plaza, entrance/canopy, descending stairs, lower platform, track bed, train-car sightline blocker, cover and two rescue pockets |

The regions connect along one street axis. Geometry is deliberately simple and must be iterated for player scale, navigation width, cover height and traversal before art production.

## Marker names

Opening street:
- C1_Player_OpeningStreet
- C1_Street_FirstContact
- C1_Street_ExitToImpact
- C1_Street_EnemyApproach_Left
- C1_Street_EnemyApproach_Right

Impact corridor:
- C1_Impact_Corridor_Entry
- C1_Impact_Zone_Center
- C1_Impact_LeftSafeRoute
- C1_Impact_RightHighRoute
- C1_Impact_Corridor_Exit
- C1_Impact_EnemyDrop

Transit rescue:
- C1_Transit_Rescue_Entrance
- C1_Transit_Stair_Descent
- C1_Transit_Rescue_Zone_A
- C1_Transit_Rescue_Zone_B
- C1_Transit_Train_Cover
- C1_Transit_Enemy_Entry
- C1_Transit_Exit

## Graybox acceptance checklist
- [ ] Compile with UnrealBuildTool and Unreal Header Tool in UE 5.4.
- [ ] Place actor in editor; verify construction regeneration does not duplicate components.
- [ ] Verify cube meshes render and block player/enemy collision.
- [ ] Add PlayerStart at C1_Player_OpeningStreet and traverse the whole route.
- [ ] Verify stair slopes/step alternatives and lower-platform access.
- [ ] Build NavMesh and inspect both impact bypasses and transit platform paths.
- [ ] Test cover entry/exit, peek, dodge, melee and firing around the blockout.
- [ ] Place civilian/rescue actors at both rescue markers; connect the rescue objective and mission flow.
- [ ] Test enemy spawn markers and encounter sightlines.
- [ ] Tune geometry with actual third-person camera and squad spacing.
- [ ] Replace placeholder cubes with modular city/station meshes after the route is playable.

## Explicit limitations
This actor generates graybox geometry and named transform markers only. It does not create a .umap, place itself in a level, add a PlayerStart, configure World Settings/GameMode, build NavMesh, create civilians, run rescue interactions, spawn enemies, simulate impact VFX/destruction, or connect mission-flow stages automatically. Train and vehicles are simple blockout masses. No UE 5.4 compile, editor launch or playtest has yet been performed.


## Integrated editor map generation

`Tools/Editor/Create-ChapterOneGrayboxMap.py` generates `/Game/Maps/ChapterOneGraybox` in Unreal Editor 5.4. It places `AOWChapterOneCityGraybox` at the origin, `AOWChapterOneCombatArena` beyond the transit exit, Mike's PlayerStart at the opening street, two lights and a broad NavMesh bounds volume. Run `Tools/Build/Build-UE54.ps1 -CreateChapterOneGrayboxMap` after the Editor target compiles. The generator validates required actor labels before saving. It does not configure mission flow or spawn combat/rescue actors; build navmesh and author those systems in the editor.


The integrated Chapter 1 generator also adds a collision-enabled combat-arena floor aligned to the city street surface; it validates this floor actor before saving.
