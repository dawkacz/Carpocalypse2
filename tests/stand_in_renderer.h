#ifndef C2_TESTS_STAND_IN_RENDERER_H
#define C2_TESTS_STAND_IN_RENDERER_H

/* A stand-in for the BRender renderer, for tests that run the game's own drawing functions without a window: it draws
 * nothing and tells the test what the game does. It is enough for scenes without any model in them. A suite that uses it
 * links BRender::DDI, because it goes into BRender's own state (v1db). */

#include "core/v1db/dbsetup.h"

#include <brender/brender.h>

#include <string.h>

static br_error C2_HOOK_CDECL IgnorePart(br_renderer* pRenderer, br_token pPart, br_int_32 pIndex, br_token pToken, uintptr_t pValue) {
    (void)pRenderer, (void)pPart, (void)pIndex, (void)pToken, (void)pValue;
    return 0;
}

static br_error C2_HOOK_CDECL IgnoreParts(br_renderer* pRenderer, br_token pPart, br_int_32 pIndex, br_token_value* pValues, br_int_32* pCount) {
    (void)pRenderer, (void)pPart, (void)pIndex, (void)pValues, (void)pCount;
    return 0;
}

/* No material gets a stored state. */
static br_error C2_HOOK_CDECL StoreNothing(br_renderer* pRenderer, br_renderer_state_stored** pStored, br_uint_32 pMask, br_token_value* pValues) {
    (void)pRenderer, (void)pStored, (void)pMask, (void)pValues;
    return 0;
}

/* Every query reads as zeros. */
static br_error C2_HOOK_CDECL QueryZeros(br_renderer* pRenderer, br_token pPart, br_int_32 pIndex, br_uint_32* pExtra, br_uint_32* pBuffer, br_size_t pSize, br_token pToken) {
    (void)pRenderer, (void)pPart, (void)pIndex, (void)pExtra, (void)pToken;
    memset(pBuffer, 0, pSize);
    return 0;
}

static br_error C2_HOOK_CDECL IgnoreInvert(br_renderer* pRenderer) {
    (void)pRenderer;
    return 0;
}

static br_error C2_HOOK_CDECL IgnoreNumber(br_renderer* pRenderer, br_uint_32 pNumber) {
    (void)pRenderer, (void)pNumber;
    return 0;
}

static br_error C2_HOOK_CDECL IgnoreMatrix(br_renderer* pRenderer, br_matrix34_f* pMatrix) {
    (void)pRenderer, (void)pMatrix;
    return 0;
}

static br_error C2_HOOK_CDECL IgnoreFlush(br_renderer* pRenderer, br_boolean pWait) {
    (void)pRenderer, (void)pWait;
    return 0;
}

static void C2_HOOK_CDECL IgnoreScene(br_renderer* pRenderer) {
    (void)pRenderer;
}

/* Puts the stand-in renderer in place. pScene_begin runs at the start of every scene, pModel_matrix for every actor with
 * a matrix of its own, with that matrix. Either can be NULL. */
static void UseStandInRenderer(void (C2_HOOK_CDECL* pScene_begin)(br_renderer*), br_error (C2_HOOK_CDECL* pModel_matrix)(br_renderer*, br_matrix34_f*)) {
    static br_renderer_dispatch dispatch;
    static br_renderer renderer;
    static br_order_table order_table;
    static int buckets;

    dispatch._partSet = IgnorePart;
    dispatch._partSetMany = IgnoreParts;
    dispatch._partQueryBuffer = QueryZeros;
    dispatch._modelInvert = IgnoreInvert;
    dispatch._modelMulF = pModel_matrix != NULL ? pModel_matrix : IgnoreMatrix;
    dispatch._modelPopPushMulF = IgnoreMatrix;
    dispatch._statePush = IgnoreNumber;
    dispatch._statePop = IgnoreNumber;
    dispatch._stateDefault = IgnoreNumber;
    dispatch._stateStoredNew = StoreNothing;
    dispatch._flush = IgnoreFlush;
    dispatch._sceneBegin = pScene_begin != NULL ? pScene_begin : IgnoreScene;
    renderer.dispatch = &dispatch;
    v1db.renderer = &renderer;
    v1db.format_buckets = (void*)&buckets;
    v1db.default_order_table = &order_table;
}

#endif
