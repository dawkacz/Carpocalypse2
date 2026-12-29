#ifndef C2_OVERRIDES_H
#define C2_OVERRIDES_H

/* The complete list of original functions that this project wraps, replaces or adds to. It is the only place where the game in
 * src/original meets our changes in src/mods and the port's replacements in src/port. The exact build does not include it.
 *
 * tests/overrides_tests.py checks the entries. One for a wrapped or replaced function has two lines:
 *
 *     #define C2_FN_<name> C2_BY_MODS(<name>)
 *     <return type> C2_HOOK_... C2_BY_MODS(<name>)(<parameters>);
 *
 * The first is what C2_FN(<name>) on the original definition stands for (c2_fn.h). The second lets the compiler check
 * that definition and the change's call to `<name>__original` against the same declaration.
 *
 * One for a point inside a function (C2_SEAM(<name>)) names the function of ours that runs there, and declares it:
 *
 *     #define C2_SEAM_<name> C2_IN_MODS(<function>(<arguments>))
 *     void C2_HOOK_... <function>(<parameters>);
 *
 * The arguments are variables that the function with the point can see.
 *
 * The developer tools use C2_BY_DEVTOOLS and C2_IN_DEVTOOLS. What the port replaces uses C2_BY_PORT and C2_IN_PORT, or
 * C2_BY_SDL3 when only its SDL3 platform does. */

#include "carpocalypse2_types.h"

/* The name of an original function that a mod wraps or replaces. Without the mods (the classic build) it keeps its
 * own name, and nothing is left of the change. */
#ifdef C2_MODS
#define C2_BY_MODS(name) name##__original
#else
#define C2_BY_MODS(name) name
#endif

/* A call into a mod from the middle of an original function: nothing without the mods. */
#ifdef C2_MODS
#define C2_IN_MODS(call) call
#else
#define C2_IN_MODS(call) ((void)0)
#endif

/* The same for the developer tools (mods/devtools). They come with the mods, but the classic build can have them on their
 * own (CARPOCALYPSE2_DEVTOOLS), so that a drive in it can be compared with one in the enhanced build. */
#ifdef C2_DEVTOOLS
#define C2_BY_DEVTOOLS(name) name##__original
#define C2_IN_DEVTOOLS(call) call
#else
#define C2_BY_DEVTOOLS(name) name
#define C2_IN_DEVTOOLS(call) ((void)0)
#endif

/* The same for what the port replaces because the original cannot work on today's machines: also part of the classic
 * build. */
#define C2_BY_PORT(name) name##__original
#define C2_IN_PORT(call) call

/* The same for what only src/port/sdl3 replaces. A build for the original platform (CARPOCALYPSE2_PLATFORM=WIN32, on
 * 32-bit Windows) has src/original/win32 in its place, and keeps the original. */
#ifdef CARPOCALYPSE2_PLATFORM_WIN32
#define C2_BY_SDL3(name) name
#else
#define C2_BY_SDL3(name) name##__original
#endif

/* controls.c, 0x00443e80: the test-drive autopilot replaces the controls that were just read
 * (mods/devtools/testdrive.c). */
#define C2_FN_PollCarControls C2_BY_DEVTOOLS(PollCarControls)
void C2_HOOK_FASTCALL C2_BY_DEVTOOLS(PollCarControls)(tU32 pTime_difference);

/* port/sdl3/sdl3.c, the game's clock and the end of a picture; pedestrn.c, in PedScanForObjects (0x004cef80), the seed of
 * a pedestrian's random numbers; drmem.c, 0x0044ca40, just after those of the game are seeded: with C2_FRAME_TIME a run
 * repeats exactly (mods/devtools/fixed_clock.c). */
#define C2_SEAM_ClockRead C2_IN_DEVTOOLS(FixedClock_Read(&now))
void C2_HOOK_FASTCALL FixedClock_Read(tU32* pTime);
#define C2_SEAM_PictureShown C2_IN_DEVTOOLS(FixedClock_PictureShown())
void C2_HOOK_FASTCALL FixedClock_PictureShown(void);
#define C2_SEAM_PedestrianSeed C2_IN_DEVTOOLS(FixedClock_PedestrianSeed(&seed, pPed))
void C2_HOOK_FASTCALL FixedClock_PedestrianSeed(tU32* pSeed, const tPedestrian* pPed);
#define C2_SEAM_SmashSeed C2_IN_DEVTOOLS(FixedClock_SeedFromClock(&seed))
#define C2_SEAM_GibletSeed C2_IN_DEVTOOLS(FixedClock_SeedFromClock((tU32*)&seed))
void C2_HOOK_FASTCALL FixedClock_SeedFromClock(tU32* pSeed);
#define C2_FN_CreateStainlessClasses C2_BY_DEVTOOLS(CreateStainlessClasses)
void C2_HOOK_FASTCALL C2_BY_DEVTOOLS(CreateStainlessClasses)(void);

/* BRender's prepmesh.c, 0x00520840, 0x005208e0 and 0x005209f0: the order of a model's faces and vertices, also for runs that
 * repeat (mods/devtools/steady_order.c). */
#define C2_FN_FacesCompare C2_BY_DEVTOOLS(FacesCompare)
int C2_HOOK_CDECL C2_BY_DEVTOOLS(FacesCompare)(const void* p1, const void* p2);
#define C2_FN_TVCompare_MXYZUVN C2_BY_DEVTOOLS(TVCompare_MXYZUVN)
int C2_HOOK_CDECL C2_BY_DEVTOOLS(TVCompare_MXYZUVN)(const void* p1, const void* p2);
#define C2_FN_TVCompare_MVN C2_BY_DEVTOOLS(TVCompare_MVN)
int C2_HOOK_CDECL C2_BY_DEVTOOLS(TVCompare_MVN)(const void* p1, const void* p2);

/* cutscene.c, 0x0043f330, and mainmenu.c, 0x00494540: the films and the main menu, which C2_RACE skips when the game
 * starts. loading.c, 0x0048d0e0: which file a race loads (mods/devtools/race_start.c). */
#define C2_FN_DoOpeningAnimation C2_BY_DEVTOOLS(DoOpeningAnimation)
void C2_HOOK_FASTCALL C2_BY_DEVTOOLS(DoOpeningAnimation)(void);
#define C2_FN_DoMainScreen C2_BY_DEVTOOLS(DoMainScreen)
void C2_HOOK_FASTCALL C2_BY_DEVTOOLS(DoMainScreen)(void);
#define C2_FN_FillInRaceInfo C2_BY_DEVTOOLS(FillInRaceInfo)
void C2_HOOK_FASTCALL C2_BY_DEVTOOLS(FillInRaceInfo)(tRace_info* pThe_race);

/* physics.c, 0x004ba6b0: the collision overlay starts a new list of contacts (mods/devtools/collision_debug.c). */
#define C2_FN_DoCollisions C2_BY_DEVTOOLS(DoCollisions)
void C2_HOOK_FASTCALL C2_BY_DEVTOOLS(DoCollisions)(tPhysics_object** pObject_list, tWorld_callbacks* pWorld_callbacks);

/* graphics.c, 0x004e4e40: a picture of the race, with less on it when the device has a second screen for the map and the
 * numbers (port/sdl3/second_screen_hud.c). */
#define C2_FN_RenderAFrame C2_BY_SDL3(RenderAFrame)
void C2_HOOK_FASTCALL C2_BY_SDL3(RenderAFrame)(int pDepth_mask_on);

/* interface.c, 0x0046d8e0: whether a menu is open, for a second screen (port/sdl3/second_screen_hud.c). */
#define C2_FN_FrontEndProcessMenus C2_BY_SDL3(FrontEndProcessMenus)
int C2_HOOK_FASTCALL C2_BY_SDL3(FrontEndProcessMenus)(tFrontendMenuType pFrontendType);

/* graphics.c, 0x004e5680: each view of the race. The view ahead fills a wide window, and it and the mirror reach
 * further (mods/attach.c). */
#define C2_FN_DoARenderPass C2_BY_MODS(DoARenderPass)
void C2_HOOK_FASTCALL C2_BY_MODS(DoARenderPass)(br_matrix34* pMat34, br_actor* pCamera, br_pixelmap* pColour, br_pixelmap* pDepth, float pYon_factor, int pShadows, int pEffects, int pEffects_extra);

/* depth.c, 0x00445cb0: the sky follows the wider view. tintedpoly.c, 0x004d8290: so do screen-wide tints
 * (mods/widescreen/widescreen.c). */
#define C2_FN_DepthEffectSky C2_BY_MODS(DepthEffectSky)
void C2_HOOK_FASTCALL C2_BY_MODS(DepthEffectSky)(br_pixelmap* pRender_buffer, br_pixelmap* pDepth_buffer, br_actor* pCamera, br_matrix34* pCamera_to_world);
#define C2_FN_RenderTintedPolys C2_BY_MODS(RenderTintedPolys)
void C2_HOOK_FASTCALL C2_BY_MODS(RenderTintedPolys)(void);

/* graphics.c, 0x004e74d0: the flat shadows of cars, which give way to the sun's. brucetrk.c, in RenderTrack
 * (0x0040d7c0), once it has the range of track columns in view: more columns, for what is out of view but casts a
 * shadow into it (mods/sun_shadows/sun_shadows.c). */
#define C2_FN_RenderShadows C2_BY_MODS(RenderShadows)
void C2_HOOK_FASTCALL C2_BY_MODS(RenderShadows)(br_actor* pWorld, tTrack_spec* pTrack_spec, br_actor* pCamera, br_matrix34* pCamera_to_world_transform);
#define C2_SEAM_RenderTrackColumns C2_IN_MODS(SunShadows_WidenColumns(&min_x, &max_x, &min_z, &max_z, scale, pCamera_to_world, pTrack_spec))
void C2_HOOK_FASTCALL SunShadows_WidenColumns(tU8* pMin_x, tU8* pMax_x, tU8* pMin_z, tU8* pMax_z, float pReach, br_matrix34* pCamera_to_world, tTrack_spec* pTrack_spec);

/* font.c, 0x00464cf0 and 0x004643f0: the letters of the game's fonts are drawn smoothed
 * (mods/smooth_fonts/smooth_fonts.c). */
#define C2_FN_CreatePolyMaterial C2_BY_MODS(CreatePolyMaterial)
br_material* C2_HOOK_FASTCALL C2_BY_MODS(CreatePolyMaterial)(int pTexture_id);
#define C2_FN_CreatePolyFont C2_BY_MODS(CreatePolyFont)
void C2_HOOK_FASTCALL C2_BY_MODS(CreatePolyFont)(const char* pName, int pSize, int pIndex);

/* font.c, the quad of one letter (part of 0x004643f0): only as large as the letter (port/fonts/glyph_quads.c). */
#define C2_FN_CreateFontCharacterModel C2_BY_PORT(CreateFontCharacterModel)
br_model* C2_HOOK_FASTCALL C2_BY_PORT(CreateFontCharacterModel)(int pIndex, int pAscii, int pWidth, int pHeight, const char* pName);

/* world3.c, a part of LoadTrack (0x0050646e): the edges between the faces of a track model, with less work
 * (port/speed/track_edges.c). */
#define C2_FN_MungeTrackModel C2_BY_PORT(MungeTrackModel)
void C2_HOOK_FASTCALL C2_BY_PORT(MungeTrackModel)(br_model* pModel);

/* car.c, 0x00416340: the physics also start in a race whose first picture takes long (port/speed/race_start.c). */
#define C2_FN_ApplyPhysicsToCars C2_BY_PORT(ApplyPhysicsToCars)
void C2_HOOK_FASTCALL C2_BY_PORT(ApplyPhysicsToCars)(tU32 pLast_tick_time, tU32 pFrame_period);

/* port/sdl3/sdl3_hwrend.c, when a hardware renderer has opened: it can draw a view across a wide window
 * (mods/widescreen/widescreen.c). */
#define C2_SEAM_HardwareScreenOpened C2_IN_MODS(Widescreen_ScreenOpened(PDSetWidescreenWorld))
void C2_HOOK_FASTCALL Widescreen_ScreenOpened(float (C2_HOOK_FASTCALL* pSet_wide_view)(int pOn));

/* graphics.c, in DoARenderPass (0x004e5680): the collision overlay. Its lines are the last thing in the scene, its text
 * goes on top of the finished scene. */
#define C2_SEAM_RenderPassScene C2_IN_DEVTOOLS(CollisionDebug_Draw())
void C2_HOOK_FASTCALL CollisionDebug_Draw(void);
#define C2_SEAM_RenderPassText C2_IN_DEVTOOLS(CollisionDebug_DrawText())
void C2_HOOK_FASTCALL CollisionDebug_DrawText(void);

/* The log of what gets smashed (mods/devtools/object_log.c): crush.c, in FUN_004ee290 (0x004ee290), a hit on a part of a
 * model; smashing.c, in FlushSmashQueue (0x004ecfb0), a part that went to another level, and in
 * CreateSmashedGlassFragments (0x004ec370), what glass is made from. */
#define C2_SEAM_SmashInput C2_IN_DEVTOOLS(ObjectLog_SmashInput(pSmashable, pActor, pArg8, lower_level))
void C2_HOOK_FASTCALL ObjectLog_SmashInput(const tCar_crush_smashable_part* pSmashable, const br_actor* pActor, float pImpulse, int pLevel);
#define C2_SEAM_SmashApplied C2_IN_DEVTOOLS(ObjectLog_SmashApplied(queued_smash, smashable, actor, level))
void C2_HOOK_FASTCALL ObjectLog_SmashApplied(const tQueued_smash* pSmash, const tCar_crush_smashable_part* pSmashable, const br_actor* pActor, int pOld_level);
#define C2_SEAM_GlassFragments C2_IN_DEVTOOLS(ObjectLog_GlassFragments(pSource_actor, pFace_count, pVertex_count, pSource_vertices))
void C2_HOOK_FASTCALL ObjectLog_GlassFragments(const br_actor* pActor, int pFace_count, int pVertex_count, const tU16* pIndices);

/* explosions.c, 0x004eaaf0: once per race frame, the fire and car lights and the roof test of the eye adaptation
 * (mods/attach.c). */
#define C2_FN_MungeExplosions C2_BY_MODS(MungeExplosions)
void C2_HOOK_FASTCALL C2_BY_MODS(MungeExplosions)(void);

/* explosions.c, in Explode (0x004ead00), before a new sprite goes into the action replay: which light it casts. */
#define C2_SEAM_ExplosionSprite C2_IN_MODS(Lights_MarkExplosion(slot, pExplosion_animation))
void C2_HOOK_FASTCALL Lights_MarkExplosion(tExplosion* pSlot, const tExplosion_animation* pAnimation);

/* port/sdl3/sdl3_hwrend.c: before the OpenGL renderer opens, how sharp it keeps textures at a low angle
 * (mods/texture_filtering/texture_filtering.c). */
#define C2_SEAM_GlRendererOpens C2_IN_MODS(TextureFiltering_GlRendererOpens(&gAnisotropy_level))
void C2_HOOK_FASTCALL TextureFiltering_GlRendererOpens(int* pLevel);

/* port/sdl3/sdl3_hwrend.c: before the SDL3 GPU renderer opens, mods say what they ask of it (mods/attach.c), and after
 * each frame it shows, how much roof is over the camera (mods/eye_adaptation/eye_adaptation.c). */
struct tGpu_options;
#define C2_SEAM_GpuRendererOpens C2_IN_MODS(Mods_GpuRendererOpens(&g_gpu_options))
void C2_HOOK_FASTCALL Mods_GpuRendererOpens(struct tGpu_options* pOptions);
#define C2_SEAM_GpuFrameShown C2_IN_MODS(EyeAdaptation_FrameShown(&g_gpu_options))
void C2_HOOK_FASTCALL EyeAdaptation_FrameShown(struct tGpu_options* pOptions);

/* The mods' part of the SDL3 GPU renderer (mods/gpu_effects.c): shadows, ambient occlusion, eye adaptation, grading. In
 * port/render/sdl3gpurend/video.c: once the shaders are there and before the device goes, the same for what is as large as the
 * picture, the start of a pass on the frame, the moment when solid draws that were kept have to be drawn, and the end of a
 * frame. In port/render/commonrend/renderer.c: a scene starts and ends, and a model is out of view. In
 * port/render/commonrend/modelrender.c: what the shaders have to know about a draw, and whether it is kept for later. */
struct _VIDEO;
struct br_renderer;
struct br_device_pixelmap;
struct shader_data_model;
struct sdl3_draw;
struct sdl3_groupinfo;
#define C2_SEAM_GpuEffectsOpen C2_IN_MODS(GpuEffects_Open(hVideo, &opened))
void C2_HOOK_FASTCALL GpuEffects_Open(struct _VIDEO* hVideo, int* pOpened);
#define C2_SEAM_GpuEffectsClose C2_IN_MODS(GpuEffects_Close(hVideo))
void C2_HOOK_FASTCALL GpuEffects_Close(struct _VIDEO* hVideo);
#define C2_SEAM_GpuTargetsOpened C2_IN_MODS(GpuEffects_OpenTargets(hVideo))
void C2_HOOK_FASTCALL GpuEffects_OpenTargets(struct _VIDEO* hVideo);
#define C2_SEAM_GpuTargetsClose C2_IN_MODS(GpuEffects_CloseTargets(hVideo))
void C2_HOOK_FASTCALL GpuEffects_CloseTargets(struct _VIDEO* hVideo);
#define C2_SEAM_GpuPassBegins C2_IN_MODS(GpuEffects_PassBegins(hVideo))
void C2_HOOK_FASTCALL GpuEffects_PassBegins(struct _VIDEO* hVideo);
#define C2_SEAM_GpuSolidDraws C2_IN_MODS(GpuEffects_DrawKept(hVideo))
void C2_HOOK_FASTCALL GpuEffects_DrawKept(struct _VIDEO* hVideo);
#define C2_SEAM_GpuFrameEnds C2_IN_MODS(GpuEffects_FrameEnds())
void C2_HOOK_FASTCALL GpuEffects_FrameEnds(void);
#define C2_SEAM_GpuSceneBegins C2_IN_MODS(GpuEffects_SceneBegins(hVideo, self, colour_target))
void C2_HOOK_FASTCALL GpuEffects_SceneBegins(struct _VIDEO* hVideo, struct br_renderer* pRenderer, struct br_device_pixelmap* pTarget);
#define C2_SEAM_GpuSceneEnds C2_IN_MODS(GpuEffects_SceneEnds())
void C2_HOOK_FASTCALL GpuEffects_SceneEnds(void);
#define C2_SEAM_GpuOutOfView C2_IN_MODS(GpuEffects_OutOfView(self, bounds, r))
void C2_HOOK_FASTCALL GpuEffects_OutOfView(struct br_renderer* pRenderer, const br_bounds3_f* pBounds, br_token* pAnswer);
#define C2_SEAM_GpuModelData C2_IN_MODS(GpuEffects_ModelData(&model, blending_on, depth_off))
void C2_HOOK_FASTCALL GpuEffects_ModelData(struct shader_data_model* pModel, int pBlended, int pDepth_off);
#define C2_SEAM_GpuDraw C2_IN_MODS(GpuEffects_KeepDraw(&draw, &model, groupinfo, blending_on, depth_off, &queued))
void C2_HOOK_FASTCALL GpuEffects_KeepDraw(const struct sdl3_draw* pDraw, const struct shader_data_model* pModel, const struct sdl3_groupinfo* pGroup, int pBlended, int pDepth_off, int* pKept);

/* BRender (core/v1db): what the port's renderers for graphics cards have to know, because they come from a later BRender
 * (port/render/scene/scene.c). render.c, 0x00521c10: a scene starts. modrend.c, 0x00525fc0: the material of the model
 * that comes next. */
#define C2_FN_BrDbSceneRenderBegin C2_BY_PORT(BrDbSceneRenderBegin)
void C2_HOOK_CDECL C2_BY_PORT(BrDbSceneRenderBegin)(br_actor* world, br_actor* camera);
#define C2_FN_renderFaces C2_BY_PORT(renderFaces)
void C2_HOOK_STDCALL C2_BY_PORT(renderFaces)(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen);

/* world.c, 0x00486c00 and 0x00486be0, and packfile.c, 0x004b4780: files are found whatever mix of upper and lower case
 * their names are in (port/files/any_case.c). */
#define C2_FN_IsValidFile C2_BY_PORT(IsValidFile)
int C2_HOOK_FASTCALL C2_BY_PORT(IsValidFile)(const char* path);
#define C2_FN_GetLastModificationTime C2_BY_PORT(GetLastModificationTime)
int C2_HOOK_FASTCALL C2_BY_PORT(GetLastModificationTime)(const char* path);
#define C2_FN_PFfopen C2_BY_PORT(PFfopen)
FILE* C2_HOOK_FASTCALL C2_BY_PORT(PFfopen)(const char* pPath, const char* mode);

/* depth.c, 0x00445620: data without a material for the sky gets one (port/files/sky_material.c). */
#define C2_FN_InitDepthEffects C2_BY_PORT(InitDepthEffects)
void C2_HOOK_FASTCALL C2_BY_PORT(InitDepthEffects)(void);

/* packfile.c, 0x004b45b0: a pack may also be in the folder that it is named after (port/files/pack_in_folder.c). */
#define C2_FN_OpenPackFile C2_BY_PORT(OpenPackFile)
tTWTVFS C2_HOOK_FASTCALL C2_BY_PORT(OpenPackFile)(const char* path);

/* loading1.c, 0x00490f30: the lines of encoded text files are decoded (port/files/encoded_text.c). */
#define C2_FN_GetALineWithNoPossibleService C2_BY_PORT(GetALineWithNoPossibleService)
char* C2_HOOK_FASTCALL C2_BY_PORT(GetALineWithNoPossibleService)(FILE* pF, char* pS);

/* errors.c, 0x0044c580 and 0x0044c590: the game's log is written (port/files/diagnostics.c). */
#define C2_FN_OpenDiagnostics C2_BY_PORT(OpenDiagnostics)
void C2_HOOK_FASTCALL C2_BY_PORT(OpenDiagnostics)(void);
#define C2_FN_dr_dprintf C2_BY_PORT(dr_dprintf)
void C2_HOOK_CDECL C2_BY_PORT(dr_dprintf)(const char* fmt_string, ...);

/* loading1.c, 0x004910d0: the folder with the game's data is not in the registry (port/files/source_location.c). */
#define C2_FN_GetRegisterSourceLocation C2_BY_PORT(GetRegisterSourceLocation)
int C2_BY_PORT(GetRegisterSourceLocation)(char* pSource_location);

/* drmem.c, 0x0044c990: giving back no memory does not end the game (port/winapi/memory.c). */
#define C2_FN_DRStdlibFree C2_BY_PORT(DRStdlibFree)
void C2_HOOK_CDECL C2_BY_PORT(DRStdlibFree)(void* mem);

/* network.c, 0x004a5140, 0x0049ef20 and 0x004a5e20: messages begin at a multiple of 4 in the packet that waits for a player
 * (port/network/aligned_messages.c). */
#define C2_FN_NetGetToPlayerContentsSize C2_BY_PORT(NetGetToPlayerContentsSize)
tNet_message_chunk* C2_HOOK_FASTCALL C2_BY_PORT(NetGetToPlayerContentsSize)(tNet_game_player_info* pPlayer, int pContents_size);
#define C2_FN_NetSendMessageToPlayer C2_BY_PORT(NetSendMessageToPlayer)
int C2_HOOK_FASTCALL C2_BY_PORT(NetSendMessageToPlayer)(tNet_game_details* pNet_game, tNet_message* pMessage, tPlayer_ID pPlayer_id);
#define C2_FN_NetGuaranteedSendMessageToPlayer C2_BY_PORT(NetGuaranteedSendMessageToPlayer)
int C2_HOOK_FASTCALL C2_BY_PORT(NetGuaranteedSendMessageToPlayer)(tNet_game_details* pNet_game, tNet_message* pMessage, undefined4 pPlayer, void* pNotifyFail);

/* The sound engine's sample.c, 0x00569865: sounds are played without DirectSound (port/sdl3/sdl3_audio.c). */
#define C2_FN_S3PlaySample C2_BY_SDL3(S3PlaySample)
int C2_HOOK_FASTCALL C2_BY_SDL3(S3PlaySample)(tS3_channel* pChannel, tS3_descriptor* pDescriptor);

/* BRender's v1dbfile.c, in FopRead_PIXELMAP_REF (0x005239f0): a material file that calls its picture ROAD1.PIX finds the one
 * that is loaded as ROAD1 (port/files/map_names.c). */
#define C2_SEAM_MaterialMapName C2_IN_PORT(FindMapWithoutExtension(&pm, name))
void C2_HOOK_FASTCALL FindMapWithoutExtension(br_pixelmap** pMap, const char* pName);

/* movie.c and video.c: Action Replay movies are recorded without QuickTime (port/movie/recorder.c). In order: enabling
 * the record button (0x004e1700), preparing the movie file (0x004e0f20), starting (0x004e0fe0), one frame (0x004e1c70),
 * cleaning up after an error (part of 0x004e1da0), and saving, in MovieStopRecordingIfNecessary (0x004e1a20). */
#define C2_FN_InitQuickTimeStuff C2_BY_PORT(InitQuickTimeStuff)
void C2_HOOK_CDECL C2_BY_PORT(InitQuickTimeStuff)(void);
#define C2_FN_InitMovie C2_BY_PORT(InitMovie)
short C2_HOOK_FASTCALL C2_BY_PORT(InitMovie)(void);
#define C2_FN_CreateMovie C2_BY_PORT(CreateMovie)
int C2_HOOK_FASTCALL C2_BY_PORT(CreateMovie)(void);
#define C2_FN_GenerateOneMovieFrame C2_BY_PORT(GenerateOneMovieFrame)
short C2_HOOK_FASTCALL C2_BY_PORT(GenerateOneMovieFrame)(br_pixelmap* pScreen);
#define C2_FN_FreeOffQTshite C2_BY_PORT(FreeOffQTshite)
void C2_HOOK_FASTCALL C2_BY_PORT(FreeOffQTshite)(void);
#define C2_SEAM_MovieSave C2_IN_PORT(MovieSaveRecording())
void C2_HOOK_FASTCALL MovieSaveRecording(void);

#endif
