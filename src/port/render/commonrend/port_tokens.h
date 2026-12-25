#ifndef C2_RENDER_PORT_TOKENS_H
#define C2_RENDER_PORT_TOKENS_H

/* BRender tokens that the hardware drivers of the port use and the BRender of 1998 does not have. The numbers are ours:
 * well above the original ones (brender/br_types.h, up to 462) and the few that BrTokenCreate() hands out after those
 * while the game runs. Not too far above, because each token template keeps a table from its lowest to its highest
 * token (templateMakeMap). */
#define BRT_ALL                            ((br_token)1024)
#define BRT_AMBIENT                        ((br_token)1025)
#define BRT_BLEND_PREMULTIPLIED            ((br_token)1026)
#define BRT_COLOUR_KEY_B                   ((br_token)1027)
#define BRT_DEPTH_BIAS_F                   ((br_token)1028)
#define BRT_DEPTH_BIAS_X                   ((br_token)1029)
#define BRT_DIVERT_T                       ((br_token)1030)
#define BRT_FACE_GROUP_COUNT_U32           ((br_token)1031)
#define BRT_FOG_B                          ((br_token)1032)
#define BRT_FORCE_BACK_B                   ((br_token)1033)
#define BRT_HITHER_Z_F                     ((br_token)1034)
#define BRT_HITHER_Z_X                     ((br_token)1035)
#define BRT_MSAA_SAMPLES_I32               ((br_token)1036)
#define BRT_OPENGL_CALLBACKS_P             ((br_token)1037)
#define BRT_OPENGL_FRAGMENT_SHADER_STR     ((br_token)1038)
#define BRT_OPENGL_PROFILE_CORE            ((br_token)1039)
#define BRT_OPENGL_PROFILE_T               ((br_token)1040)
#define BRT_OPENGL_RENDERER_CSTR           ((br_token)1041)
#define BRT_OPENGL_VENDOR_CSTR             ((br_token)1042)
#define BRT_OPENGL_VERSION_CSTR            ((br_token)1043)
#define BRT_OPENGL_VERSION_MAJOR_U8        ((br_token)1044)
#define BRT_OPENGL_VERSION_MINOR_U8        ((br_token)1045)
#define BRT_OPENGL_VERTEX_SHADER_STR       ((br_token)1046)
#define BRT_PRELIGHTING_B                  ((br_token)1047)
#define BRT_SDL3GPU_CALLBACKS_P            ((br_token)1048)
#define BRT_SDL3GPU_DEBUG_MODE             ((br_token)1049)
#define BRT_STORED_ONLY_B                  ((br_token)1050)
#define BRT_TRIANGLES_DRAWN_COUNT_U32      ((br_token)1051)
#define BRT_TRIANGLES_RENDERED_COUNT_U32   ((br_token)1052)
#define BRT_VERTICES_RENDERED_COUNT_U32    ((br_token)1053)
#define BRT_WINDOW_MONITOR_I32             ((br_token)1054)
#define BRT_YON_Z_F                        ((br_token)1055)
#define BRT_YON_Z_X                        ((br_token)1056)

#endif
