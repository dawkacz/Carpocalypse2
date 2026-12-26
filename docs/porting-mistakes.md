# Mistakes in the C that players run

1,366 functions of the original have two bodies: the original assembly, which the exact build compiles and reccmp scores, and
the C that every other build compiles. For most of the project's life nothing compared the C with the assembly, so mistakes in
it only showed when somebody noticed them in the game. This is what a systematic comparison found in December 2026, and how
to go on with it. All of these are fixed.

- [How they were found](#how-they-were-found)
- [What is not compared yet](#what-is-not-compared-yet)
- What was wrong: [driving and the camera](#driving-and-the-camera), [crashes, damage and parts](#crashes-damage-and-parts),
  [traffic, opponents and the police](#traffic-opponents-and-the-police), [pedestrians](#pedestrians),
  [replays](#replays), [effects and the world](#effects-and-the-world), [sound](#sound),
  [menus and headups](#menus-and-headups), [network games](#network-games)

## How they were found

- **Scores.** `scripts/score_c.py` compares the code of the two bodies
  ([Scoring the C that players run](source-layout-plan.md#scoring-the-c-that-players-run)). The constants, calls and variables
  that only one body has are the quickest way to a mistake.
- **Side by side.** Each low score was read next to the assembly. A low score alone means little: most come from a
  function that the original compiler put into its caller, or from registers used in another order.
- **Both bodies run.** An emulator ran the assembly and the C of a function on the same made-up memory, and compared the calls,
  the results and what they wrote. It then changed the memory to get through more branches of the original. In 319 functions
  it got through at least 90% of the original's code, in 656 more through at least half. In the other 391, mostly the big ones,
  it saw less than half.
- **Read line by line.** Of those 391, the ones that matter most for how the game plays: `CalcForce`, `ControlOurCar`,
  `CollideCamera2`, `PositionExternalCamera`, `MungePedestrians`, `CBActiveHaltedInternal`, `SetUpCharacterForm`,
  `DoPowerupPeriodics`, `CalcPlayerScores`, `ReceivedMessage`, `LoadTrack`, `ObjectGrooveBastard`, `FunkThoseTronics` and some more.
- **Declarations.** The types that one file declares for a variable or function of another were compared with its definition.
- **Split variables.** One variable of the original was sometimes two in the C, at neighbouring addresses or inside another
  one, so that one half never saw what the other was given.

A test in `tests/` pins most of the fixes. It fails with the C as it was before.

## What is not compared yet

These are big, the emulator saw less than half of them, and nobody has read them line by line next to the assembly. Nothing is
known to be wrong with them:

`Init2DStuff` 0x0047e720, `LoadCar` 0x00488f70, `FUN_004f18d0`, `ProcessShadow` 0x004e7650, `AddFunkotronics` 0x00474ac0,
`GeneralisedPositionExternalCamera` 0x00410c60, `ReadPersonality` 0x00406ab0, `ModelPickBox` 0x0045ff90,
`LoadTextureTryAllLocations` 0x00513a30, `FUN_004c3b60`, `FUN_004bf490`, `FUN_0042f5d0`, `CreateSmashedGlassFragments` 0x004ec370,
`DropActor` 0x005076a0, `CreateTintedPoly` 0x004d70c0, `GenerateDarkenedShadeTable` 0x00514eb0, `CheckOtherRacingKeys` 0x00442f90,
`CreatePolyFont` 0x004643f0, `PlaySmackerFile` 0x0043e770, `LoadPowerups` 0x004d96c0, `InitSound` 0x00455080,
`LoadInOppoPaths` 0x004a9610, `SemiDetachBit` 0x00436d60, `InitOpponents` 0x004add50, `SpawnPedsOnFace` 0x004d2cc0,
`SetUpPanningCamera` 0x004105f0, `ComputeCarImpact` 0x0043ace0, `SmashEnvironment` 0x004f1140, `PowerupCancel` 0x004dff30,
`UpdateFirePoly` 0x004d86e0.

Some functions score low although their C is complete:

- `FUN_004c53b0`, the solver for joints: the assembly has a second path for 10 and more equations that skips zeros. The result is the same.
- `FUN_00429490`, `FUN_00438e50`, `FUN_004c71e0`, `FUN_004c8710`, `FUN_0047bc80`: nothing calls them.
- `DisposeTexturingMaterials` 0x004489d0, `LoadShadeTablesFromListFile` 0x005019c0, `FUN_004f39a0`, `BuildDronePathNodeMesh`
  0x00401aa0, `DoNetScores2` 0x00499a00, `ReceivedMessage` 0x004a0260: the original compiler put other functions into them.

And some are not in the C at all, because only the original's editors use them or the port replaces them: `CreateMovie`,
`MovieStopRecordingIfNecessary`, `ShowDronePaths`, `DoOptions`, `DuplicatePowerupActorModel`, `MurderLastActor`,
`MakeAISimpleEditSectionHere`, `Copy8BitTo16Bit`, and the joystick code for DirectInput.

## Driving and the camera

| Function | What was wrong in the C |
|---|---|
| `CalcForce` 0x00418850 | with a wheel on a movable object, the push down was calculated upside down, its slope was not used, and only its first shape counted |
| | wheels felt for the ground only as far as the shorter of the two suspensions reaches |
| | the steering went back to the middle by another rule, and the car kept turning in when its back slid out |
| | which of the two grips counts came from a value that an earlier wheel had left |
| `ControlOurCar` 0x00414cb0 | the key that rights the car looked at the wrong axle |
| `FlipUpCar` 0x004429b0 | a car that rights itself always went back three saved places, not to the first good one |
| `CheckRecoverCost` 0x00442750 | the price in network games, and which upgrades are sold for it |
| `TestPairOverlap` 0x004293c0 | "is there room for the car" did not look at the parts of a thing |
| `MungeCarGraphics` 0x0041e660 | the bonus for a cunning stunt came after one small jump |
| `MainGameLoop` 0x00492980 | the time bonus after a race counted without its pauses, and the money by frames instead of time |
| `SwingCamera` 0x00411980 | the camera swung round when reversing |
| `CollideCamera2` 0x004122b0 | the camera went through big movable objects, and in a corner it was pushed the wrong way |

## Crashes, damage and parts

| Function | What was wrong in the C |
|---|---|
| `DoCrashEarnings` 0x00440660 | small hits were forgotten, opponents that rammed did not count as attackers, and the last victim got the credit of a crash into scenery |
| `ExpandCrush` 0x004369c0 | damage in replays and from other players had the wrong force |
| `PredicateSpamPanel` 0x00435e10 | panels flew towards the car, and only one came off |
| `TotallySpamTheModel` 0x00431610 | damage from mines |
| `SwapShapesIfPossible` 0x004349c0 | a dented collision shape took over in the wrong cases |
| `TotallyRepairACar` 0x00439510 | left one number of the old damage |
| `PipeInstantUnSmudge` 0x004fc740 | a repaired car kept its dirt |
| `ProcessForcesCallback` 0x0041c1b0 | how loose parts crumple and sound when two of them touch |
| `FUN_004bc190` | the solver for joints took a wrong axis |
| `MakeObjectDoSomething` | an object touched while joined to another woke the wrong one |

## Traffic, opponents and the police

| Function | What was wrong in the C |
|---|---|
| `CalculateDrivingInfo` 0x0044dac0, `MoveThisDronePlane` 0x0044d2a0, `MoveThisDroneCar` 0x0044e540 | never written: traffic stood still |
| `DoDronePerGameFrameStuff` 0x004512f0 | traffic that is "always" on its way (trains, for one) waited for the camera |
| `ProcessThisDrone` 0x00451ca0 | when a vehicle far away is worth moving |
| `LoadPerRaceDroneStuff` 0x0044fda0 | traffic never got the models that crumple |
| `LoadPanGameDroneInfo` 0x0044ed10 | read the list of traffic only when its version was 1 |
| `DoDroneFunkyGroovyThings` 0x00451e70 | wheels turned backwards; front wheels: 1/69 for 1/70 |
| `ProcessThisOpponent` 0x004aa570 | opponents never repaired their cars, and never gave up on what they were after |
| `RebuildActiveCarList` 0x004a7a80 | police cars far away had no shadow and were not in the replay |
| `MungeOpponents` 0x004a9e10 | the police never knew how far from home they were, so they never gave up a chase |

## Pedestrians

| Function | What was wrong in the C |
|---|---|
| `MungePedestrians` 0x004d3740 | people near a dead one or one that runs away were never scared; one that slowed down kept its speed for ever; one that fell out of the world could count twice; the wrong flame went out |
| `CBPassiveCollision` 0x004cdc00 | when pedestrians fall over and cry after a bump |
| `CBActiveHaltedInternal` 0x004d1030 | one that came to rest lay on the wrong face on phones and 64-bit computers, lost some of its flags, and stopped at once after getting up |
| `MakeCharacterPhysicsSetup` 0x004087b0 | they were 40 times as hard to turn, and the lines and balls for their collisions were in the wrong place |
| `ScalePedForm` 0x0040bee0 | their centre of mass stayed when they grew or shrank |
| `SetUpCharacterForm` 0x00404f60 | a missing `break`: bones without a shape became a line |
| `DisposePedPersonality` 0x004077f0 | freed models past the end of a list |
| `NapalmPedestrianNearCar` 0x004ce560 | a list too small for pointers of 64 bits |
| `InitNapalmNolts` 0x004cb630, `MungeNapalm` 0x004ce7d0 | fireballs missed a corner, and hit at once in replays |

## Replays

| Function | What was wrong in the C |
|---|---|
| `ApplySound` 0x004c9370 | every sound with a place in the world came from the left speaker only |
| `PangToCamera` 0x004121b0 | the camera for incidents looked past them |
| `ARScanBuffer` 0x00402e10, `IncidentCam` 0x0040f790 | that camera never ran |
| `FUN_0041deb0`, `FlameAnimate` 0x004fbdd0, `SetPedMove` 0x004cbcd0, `SetCharacterMoveAR` 0x004d1c60 | got numbers as raw bits, so flames were giant |
| `DoSpurt` 0x004d5820 | blood sprayed another way |
| `ReplayShrapnel` | pieces turned the wrong way when rewinding on phones |
| `PipeNonCarObject` 0x004207a0 | recorded moving objects in a session of its own, inside an open one |
| `PipeSingleGrooveStop` 0x004c80b0, `ResetProxRay` 0x004d61f0 | recorded or cleared the wrong field |

## Effects and the world

| Function | What was wrong in the C |
|---|---|
| `FunkThoseTronics` 0x00477230 | a screen that shows a camera's picture made other animated textures of the track skip or repeat; textures that flash did so in the wrong half of the time |
| `RenderSparks` 0x004f7450 | sparks fell ten times too fast |
| `MungeSmokeColumn` 0x004fba40 | smoke of burning cars rose too slowly, and never got denser again |
| `ApplyInitialMovement` 0x004eb180 | blood and debris flew off with the wrong speeds |
| `ActuallySmashCarPart` 0x004ed2b0 | broken glass was scaled instead of mirrored |
| `DoPowerupRespawnSmash` 0x004ecea0 | powerups came back without their sound, explosion and puddle |
| `MungeDelayedSideEffects` 0x004ecc80 | delayed explosions went by the wrong clock, and never ended when one of their objects was loose already |
| `FUN_004edbe0` | looked outside a table to see whether glass is there |
| `SkidSection` 0x004e9f20 | how long a piece of a skid mark can be |
| `UpdateTintedPolys` 0x004d8a20 | one kind of tint never said that it was done |
| `SmoothificatePowerupMaterial` 0x004f6a20 | 0.999 for 0.9999 |
| `StartFlic` 0x00461ad0 | read packed animations with `fread` |
| `FindHighestSpecialActorNumber` 0x00507ea0 | took over the number of the actor before |
| `LoadTrack` 0x00504bf0 | memory for an animated sky |
| `InitRace` 0x00481830 | kept the room of the last race in the depth effects (split variable) |

## Sound

| Function | What was wrong in the C |
|---|---|
| `MungeSoundGenerators` 0x00456ea0 | the sounds of places faded out much too close to them |
| `PissedEffect` 0x004df3b0 | how high the burps sound |
| `PowerupCancel` 0x004dff30 | dropped the mutant tail without its sound |
| `DisposeSoundSources` 0x00455de0 | stopped the driver's sounds instead of the engines |
| `DRS3StopAllOutletSounds` 0x00455990 | never said whether it worked |

## Menus and headups

| Function | What was wrong in the C |
|---|---|
| `Generic_FindNextActiveItem` 0x00471dd0 | going down a menu past a slider |
| `FRONTEND_GenericMenuHandler` 0x0046c0d0 | Esc did not go back to the item that the player left the menu by |
| the same, `FRONTEND_NetworkJoinMenuHandler` 0x00469320, `NetSync_MenuHandler` 0x00473870, `WrecksUpdateFunc` 0x0046eb80, `LoadGameUpdateFunc` 0x00470020 | lists forgot where they were scrolled to |
| `FRONTEND_MainMenuHandler` 0x0046a0e0 | the key for the options selected another item |
| `MainMenuSelectRace` 0x00469ea0 | the description of a race that was just chosen had no numbers in it |
| `FRONTEND_DrawMenu` 0x0046e020 | the selected picture did not light up |
| `EitherMouseButtonDown` 0x004824c0, `GetMousePosition` 0x00483c10 | the height of the mouse was never kept (split variable) |
| `DrawDial` 0x004b1d80 | the dials of the options stopped at the old value |
| `F4Key` 0x004414b0 | F4 opened the edit modes in every network game, without the cheat |
| `CheckRecoveryOfCars` 0x00442500 | the font of the countdown to a recovery |
| `DrawMapBlip` 0x00496270 | no frame round the player's car on the map |
| `DrawSinglePowerupIcon` 0x004daff0 | the icons of powerups were too close together |
| `FUN_004b2800` | the height of a frame was always 0 (split variable) |

## Network games

| Function | What was wrong in the C |
|---|---|
| `NetLeaveGame` 0x0049dc90, `BroadcastStatus` 0x004a4ac0, `NetPlayerStatusChanged` 0x004a57e0 | the other players never heard of a new status, or that someone left |
| `CheckForDisappearees` 0x004a4da0 | players who fell silent stayed in the game |
| `CheckForNeedyEnvironmentRecipients` 0x0049b9a0 | who joined a running race was never told what had been smashed or moved |
| `ResendGuaranteedMessages` 0x004a6080 | sent them to the wrong player, and never gave up; left out the number by which a player confirms a message, so that they acted on it again each time |
| `GetObjectNetworkStuff` 0x0049c0d0 | sent the first number of an orientation in place of the third, and rounded speeds the wrong way, so that parts at rest turned |
| `ReceivedDetachedNonCarData` 0x0043d340 | looked up a lost car part in the wrong list |
| `UpdateCrushPainList` 0x0043ceb0 | a part that came off had other bounds than the host's |
| `CalcPlayerScores` 0x0049abf0, `DeclareWinner` 0x0049a760 | the points for places were lost or read from another variable ([five of them are still unknown](deviations.md#points-for-the-second-to-the-sixth-place)); a player who came back got no money, and kept some powerups and a stunt |
| `DoNetworkHeadups` 0x00499360 | two kinds of game showed each other's text |
| `InitPlayers` 0x0049b720 | kept two numbers from the last game |
| `NetworkJoinMenuOutfunc` 0x00468260 | threw away the chosen game and kept the others |
| `NetworkJoinGoAhead` | the search for games went on after joining one |
| `NetOptions_Ok` 0x00473470 | saved the options for another kind of game |
| `UpdateNetGameTypeScroller` | the kinds of game had the wrong names after scrolling |
| `SortScores` 0x004743c0 | put the lowest score first |
