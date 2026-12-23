#pragma once
#include <windows.h>
#include <uxtheme.h>
#include <vsanimation.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef union {
    TA_TRANSFORM header;
    TA_TRANSFORM_2D xy;
    TA_TRANSFORM_OPACITY opacity;
    TA_TRANSFORM_CLIP clip;
} UXTransform;

/* Caller owns both theme handles and the output stream. */
HRESULT ux_transform(HTHEME animations, int story, int target, DWORD index, UXTransform *out);
HRESULT ux_curve(HTHEME timing, int id, TA_CUBIC_BEZIER *out);
HRESULT ux_transition(LPCWSTR class_name, int part, int from, int to, DWORD *ms);
HRESULT ux_export_transitions_json(FILE *stream);
HRESULT ux_export_json(FILE *stream);

#ifdef __cplusplus
}
#endif
