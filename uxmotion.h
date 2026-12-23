#pragma once
/* UxThemeMotion: include directly, or define UXMOTION_USE_STATIC and link uxmotion.lib. */
#include <windows.h>
#include <uxtheme.h>
#include <vsanimation.h>
#include <stdio.h>

#if defined(_MSC_VER)
#pragma comment(lib, "uxtheme.lib")
#endif

#if defined(UXMOTION_USE_STATIC) || defined(UXMOTION_BUILD_STATIC)
#define UXMOTION_API extern
#else
#define UXMOTION_API static inline
#endif

#ifndef UXMOTION_USE_STATIC
#include <vssym32.h>
#include <locale.h>
#include <math.h>
#endif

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
UXMOTION_API HRESULT ux_transform(HTHEME animations, int story, int target, DWORD index, UXTransform *out);
UXMOTION_API HRESULT ux_curve(HTHEME timing, int id, TA_CUBIC_BEZIER *out);
UXMOTION_API HRESULT ux_transition(LPCWSTR class_name, int part, int from, int to, DWORD *ms);
UXMOTION_API HRESULT ux_export_transitions_json(FILE *stream);
UXMOTION_API HRESULT ux_export_json(FILE *stream);

#ifndef UXMOTION_USE_STATIC
typedef struct {
    int story, target;
    const char *name;
} uxm_Entry;

#define UXMOTION_ENTRY(s,t) { TAS_##s, TA_##s##_##t, "TA_" #s "_" #t }
static const uxm_Entry uxm_entries[] = {
    UXMOTION_ENTRY(EXPAND, AFFECTED),
    UXMOTION_ENTRY(EXPAND, REVEALED),
    UXMOTION_ENTRY(COLLAPSE, HIDDEN),
    UXMOTION_ENTRY(COLLAPSE, AFFECTED),
    UXMOTION_ENTRY(REPOSITION, TARGET),
    UXMOTION_ENTRY(FADEIN, SHOWN),
    UXMOTION_ENTRY(FADEOUT, HIDDEN),
    UXMOTION_ENTRY(ADDTOGRID, ADDED),
    UXMOTION_ENTRY(ADDTOGRID, AFFECTED),
    UXMOTION_ENTRY(ADDTOGRID, ROWOUT),
    UXMOTION_ENTRY(ADDTOGRID, ROWIN),
    UXMOTION_ENTRY(DELETEFROMGRID, DELETED),
    UXMOTION_ENTRY(DELETEFROMGRID, REMAINING),
    UXMOTION_ENTRY(DELETEFROMGRID, ROWOUT),
    UXMOTION_ENTRY(DELETEFROMGRID, ROWIN),
    UXMOTION_ENTRY(ADDTOLIST, ADDED),
    UXMOTION_ENTRY(ADDTOLIST, AFFECTED),
    UXMOTION_ENTRY(DELETEFROMLIST, DELETED),
    UXMOTION_ENTRY(DELETEFROMLIST, REMAINING),
    UXMOTION_ENTRY(ADDTOSEARCHGRID, ADDED),
    UXMOTION_ENTRY(ADDTOSEARCHGRID, AFFECTED),
    UXMOTION_ENTRY(ADDTOSEARCHGRID, ROWOUT),
    UXMOTION_ENTRY(ADDTOSEARCHGRID, ROWIN),
    UXMOTION_ENTRY(DELETEFROMSEARCHGRID, DELETED),
    UXMOTION_ENTRY(DELETEFROMSEARCHGRID, REMAINING),
    UXMOTION_ENTRY(DELETEFROMSEARCHGRID, ROWOUT),
    UXMOTION_ENTRY(DELETEFROMSEARCHGRID, ROWIN),
    UXMOTION_ENTRY(ADDTOSEARCHLIST, ADDED),
    UXMOTION_ENTRY(ADDTOSEARCHLIST, AFFECTED),
    UXMOTION_ENTRY(DELETEFROMSEARCHLIST, DELETED),
    UXMOTION_ENTRY(DELETEFROMSEARCHLIST, REMAINING),
    UXMOTION_ENTRY(SHOWEDGEUI, TARGET),
    UXMOTION_ENTRY(HIDEEDGEUI, TARGET),
    UXMOTION_ENTRY(SHOWPANEL, TARGET),
    UXMOTION_ENTRY(HIDEPANEL, TARGET),
    UXMOTION_ENTRY(SHOWPOPUP, TARGET),
    UXMOTION_ENTRY(HIDEPOPUP, TARGET),
    UXMOTION_ENTRY(POINTERDOWN, TARGET),
    UXMOTION_ENTRY(POINTERUP, TARGET),
    UXMOTION_ENTRY(DRAGSOURCESTART, DRAGSOURCE),
    UXMOTION_ENTRY(DRAGSOURCESTART, AFFECTED),
    UXMOTION_ENTRY(DRAGSOURCEEND, DRAGSOURCE),
    UXMOTION_ENTRY(DRAGSOURCEEND, AFFECTED),
    UXMOTION_ENTRY(TRANSITIONCONTENT, INCOMING),
    UXMOTION_ENTRY(TRANSITIONCONTENT, OUTGOING),
    UXMOTION_ENTRY(REVEAL, BACKGROUND),
    UXMOTION_ENTRY(REVEAL, CONTENT),
    UXMOTION_ENTRY(REVEAL, OUTLINE),
    UXMOTION_ENTRY(REVEAL, TAPPED),
    UXMOTION_ENTRY(HIDE, BACKGROUND),
    UXMOTION_ENTRY(HIDE, CONTENT),
    UXMOTION_ENTRY(HIDE, OUTLINE),
    UXMOTION_ENTRY(HIDE, TAPPED),
    UXMOTION_ENTRY(DRAGBETWEENENTER, AFFECTED),
    UXMOTION_ENTRY(DRAGBETWEENLEAVE, AFFECTED),
    UXMOTION_ENTRY(SWIPESELECT, SELECTED),
    UXMOTION_ENTRY(SWIPESELECT, SELECTION),
    UXMOTION_ENTRY(SWIPEDESELECT, DESELECTED),
    UXMOTION_ENTRY(SWIPEDESELECT, SELECTION),
    UXMOTION_ENTRY(SWIPEREVEAL, TARGET),
    UXMOTION_ENTRY(ENTERPAGE, TARGET),
    UXMOTION_ENTRY(TRANSITIONPAGE, INCOMING),
    UXMOTION_ENTRY(TRANSITIONPAGE, OUTGOING),
    UXMOTION_ENTRY(CROSSFADE, INCOMING),
    UXMOTION_ENTRY(CROSSFADE, OUTGOING),
    UXMOTION_ENTRY(PEEK, TARGET),
    UXMOTION_ENTRY(UPDATEBADGE, INCOMING),
    UXMOTION_ENTRY(UPDATEBADGE, OUTGOING),
};
#undef UXMOTION_ENTRY

static const char *const uxm_curves[] = {
    NULL, "LINEAR", "EASEIN", "EASEOUT", "FASTIN", "EXPONENTIAL", "FASTINFORTYSEVENPERCENT"
};

UXMOTION_API HRESULT ux_transition(LPCWSTR cls, int part, int from, int to, DWORD *ms)
{
    if (!cls || !ms || part < 0 || from < 0 || to < 0) return E_INVALIDARG;
    HTHEME h = OpenThemeData(NULL, cls);
    if (!h) return E_HANDLE;
    HRESULT hr = GetThemeTransitionDuration(h, part, from, to, TMT_TRANSITIONDURATIONS, ms);
    CloseThemeData(h);
    return hr;
}

UXMOTION_API HRESULT ux_curve(HTHEME h, int id, TA_CUBIC_BEZIER *out)
{
    if (!out || !h) return E_INVALIDARG;
    DWORD size = 0;
    HRESULT hr = GetThemeTimingFunction(h, id, &out->header, sizeof(*out), &size);
    if (FAILED(hr)) return hr;
    if (size < sizeof(*out) || out->header.eTimingFunctionType != TTFT_CUBIC_BEZIER)
        return E_NOTIMPL;
    return S_OK;
}

UXMOTION_API HRESULT ux_transform(HTHEME h, int s, int t, DWORD i, UXTransform *out)
{
    if (!out || !h) return E_INVALIDARG;
    DWORD size = 0;
    HRESULT hr = GetThemeAnimationTransform(h, s, t, i, &out->header, sizeof(*out), &size);
    if (FAILED(hr)) return hr;
    if (size < sizeof(out->header)) return E_UNEXPECTED;
    switch (out->header.eTransformType) {
    case TATT_TRANSLATE_2D:
    case TATT_SCALE_2D: return size >= sizeof(out->xy) ? S_OK : E_UNEXPECTED;
    case TATT_OPACITY: return size >= sizeof(out->opacity) ? S_OK : E_UNEXPECTED;
    case TATT_CLIP: return size >= sizeof(out->clip) ? S_OK : E_UNEXPECTED;
    default: return E_NOTIMPL;
    }
}

static inline HRESULT uxm_property(HTHEME h, uxm_Entry e, TA_PROPERTY key, void *value)
{
    DWORD size = 0;
    HRESULT hr = GetThemeAnimationProperty(h, e.story, e.target, key, value, 4, &size);
    if (FAILED(hr)) return hr;
    return size == 4 ? S_OK : E_UNEXPECTED;
}

typedef struct {
    FILE *file;
    _locale_t locale;
} uxm_Writer;

static inline void uxm_real(uxm_Writer w, float value)
{
    if (isfinite(value)) _fprintf_l(w.file, "%.9g", w.locale, (double)value);
    else fputs("null", w.file);
}

static inline void uxm_vector(uxm_Writer w, const float *v, int count)
{
    fputc('[', w.file);
    for (int i = 0; i < count; ++i) {
        if (i) fputs(", ", w.file);
        uxm_real(w, v[i]);
    }
    fputc(']', w.file);
}

static inline int uxm_write_curve(uxm_Writer w, HTHEME h, int id)
{
    TA_CUBIC_BEZIER b;
    if (FAILED(ux_curve(h, id, &b))) {
        fputs("null", w.file);
        return 0;
    }
    float points[] = { b.rX0, b.rY0, b.rX1, b.rY1 };
    uxm_vector(w, points, 4);
    return 1;
}

static inline void uxm_write_transform(uxm_Writer w, HTHEME timing, const UXTransform *v)
{
    static const char *const types[] = {"translate2d", "scale2d", "opacity", "clip"};
    FILE *f = w.file;
    TA_TRANSFORM a = v->header;
    fprintf(f, "        {\n          \"type\": \"%s\", \"flags\": %u,\n"
               "          \"startMs\": %lu, \"durationMs\": %lu,\n"
               "          \"timingId\": %lu, \"cubicBezier\": ",
            types[a.eTransformType], (unsigned)a.eFlags, a.dwStartTime,
            a.dwDurationTime, a.dwTimingFunctionId);
    uxm_write_curve(w, timing, (int)a.dwTimingFunctionId);
    fprintf(f, ",\n          \"userSuppliesTarget\": %s, \"target\": ",
            a.eFlags & TATF_TARGETVALUES_USER ? "true" : "false");
    int initial = a.eFlags & TATF_HASINITIALVALUES;
    const char *key = ", \"initial\": ";
    if (a.eTransformType == TATT_OPACITY) {
        uxm_real(w, v->opacity.rOpacity);
        if (initial) {
            fputs(key, f);
            uxm_real(w, v->opacity.rInitialOpacity);
        }
    } else if (a.eTransformType == TATT_CLIP) {
        TA_TRANSFORM_CLIP c = v->clip;
        float end[] = { c.rLeft, c.rTop, c.rRight, c.rBottom };
        uxm_vector(w, end, 4);
        if (initial) {
            float start[] = { c.rInitialLeft, c.rInitialTop, c.rInitialRight, c.rInitialBottom };
            fputs(key, f);
            uxm_vector(w, start, 4);
        }
    } else {
        TA_TRANSFORM_2D p = v->xy;
        float end[] = { p.rX, p.rY };
        uxm_vector(w, end, 2);
        if (initial) {
            float start[] = { p.rInitialX, p.rInitialY };
            fputs(key, f);
            uxm_vector(w, start, 2);
        }
        if (a.eFlags & TATF_HASORIGINVALUES) {
            float origin[] = { p.rOriginX, p.rOriginY };
            fputs(", \"origin\": ", f);
            uxm_vector(w, origin, 2);
        }
    }
    fputs("\n        }", f);
}

static inline int uxm_write_entry(uxm_Writer w, HTHEME h, HTHEME timing, uxm_Entry e)
{
    FILE *f = w.file;
    DWORD count, flags, delay, cap;
    LONG z;
    float factor;
    fprintf(f, "    {\n      \"storyboardId\": %d, \"targetId\": %d, \"name\": \"%s\",\n",
            e.story, e.target, e.name);
    HRESULT hr = uxm_property(h, e, TAP_TRANSFORMCOUNT, &count);
    if (FAILED(hr)) {
        fprintf(f, "      \"error\": \"0x%08lX\"\n    }", (DWORD)hr);
        return 0;
    }
    if (SUCCEEDED(uxm_property(h, e, TAP_FLAGS, &flags)))
        fprintf(f, "      \"flags\": %lu,\n", flags);
    if (SUCCEEDED(uxm_property(h, e, TAP_ZORDER, &z)))
        fprintf(f, "      \"zOrder\": %ld,\n", z);
    if (SUCCEEDED(uxm_property(h, e, TAP_STAGGERDELAY, &delay)))
        fprintf(f, "      \"staggerDelayMs\": %lu,\n", delay);
    if (SUCCEEDED(uxm_property(h, e, TAP_STAGGERDELAYCAP, &cap)))
        fprintf(f, "      \"staggerDelayCapMs\": %lu,\n", cap);
    if (SUCCEEDED(uxm_property(h, e, TAP_STAGGERDELAYFACTOR, &factor))) {
        fputs("      \"staggerDelayFactor\": ", f);
        uxm_real(w, factor);
        fputs(",\n", f);
    }
    fputs("      \"transforms\": [", f);
    int read = 0;
    for (DWORD i = 0; i < count; ++i) {
        UXTransform v;
        ZeroMemory(&v, sizeof(v));
        fputs(i ? ",\n" : "\n", f);
        hr = ux_transform(h, e.story, e.target, i, &v);
        if (FAILED(hr)) fprintf(f, "        {\"error\": \"0x%08lX\"}", (DWORD)hr);
        else {
            uxm_write_transform(w, timing, &v);
            read++;
        }
    }
    fputs("\n      ]\n    }", f);
    return read;
}

static inline int uxm_write_timing_catalog(FILE *file, HTHEME timing)
{
    uxm_Writer w = { file, _create_locale(LC_NUMERIC, "C") };
    int count = 0;
    fputc('[', file);
    /* IDs are sparse. The 16-bit scan range is a discovery limit, not an API limit. */
    for (int id = 1; timing && w.locale && id <= 65535; ++id) {
        TA_CUBIC_BEZIER b;
        if (ux_curve(timing, id, &b) != S_OK) continue;
        fprintf(file, "%s\n    {\"id\": %d, \"name\": ", count ? "," : "", id);
        if (id <= TATF_FASTINFORTYSEVENPERCENT) fprintf(file, "\"%s\"", uxm_curves[id]);
        else fputs("null", file);
        fputs(", \"cubicBezier\": ", file);
        float points[] = { b.rX0, b.rY0, b.rX1, b.rY1 };
        uxm_vector(w, points, 4);
        fputc('}', file);
        count++;
    }
    if (w.locale) _free_locale(w.locale);
    fputs("\n  ]", file);
    return count;
}

UXMOTION_API HRESULT ux_export_json(FILE *f)
{
    if (!f) return E_INVALIDARG;
    HTHEME h = OpenThemeData(NULL, VSCLASS_ANIMATIONS);
    HTHEME timing = OpenThemeData(NULL, VSCLASS_TIMINGFUNCTION);
    uxm_Writer w = { f, _create_locale(LC_NUMERIC, "C") };
    HRESULT hr = E_HANDLE;
    if (!w.locale) hr = E_OUTOFMEMORY;
    else if (h && timing) {
        int points = 0, transforms = 0;
        fputs("{\n  \"timingFunctions\": ", f);
        points = uxm_write_timing_catalog(f, timing);
        fputs(",\n  \"animations\": [\n", f);
        for (size_t i = 0; i < ARRAYSIZE(uxm_entries); ++i) {
            if (i) fputs(",\n", f);
            transforms += uxm_write_entry(w, h, timing, uxm_entries[i]);
        }
        fputs("\n  ]\n}\n", f);
        hr = points && transforms ? S_OK : HRESULT_FROM_WIN32(ERROR_NO_DATA);
        if (ferror(f)) hr = STG_E_WRITEFAULT;
    }
    if (h) CloseThemeData(h);
    if (timing) CloseThemeData(timing);
    if (w.locale) _free_locale(w.locale);
    return hr;
}

#define UXMOTION_CLASS(name, base) { name, L##name, uxm_parts_##base, ARRAYSIZE(uxm_parts_##base) }
/* UXMOTION_CATALOG_BEGIN */
/* Generated by catalog.ps1. IDs are one-based array positions. */
#define UXMOTION_SDK_STATES 20
typedef struct { const char *name; const char *states[UXMOTION_SDK_STATES]; } uxm_Part;
static const uxm_Part uxm_parts_AEROWIZARD[] = {
    { "AW_TITLEBAR", { "AW_S_TITLEBAR_ACTIVE", "AW_S_TITLEBAR_INACTIVE" } },
    { "AW_HEADERAREA", { "AW_S_HEADERAREA_NOMARGIN" } },
    { "AW_CONTENTAREA", { "AW_S_CONTENTAREA_NOMARGIN" } },
    { "AW_COMMANDAREA", { NULL } },
    { "AW_BUTTON", { NULL } },
};
static const uxm_Part uxm_parts_BUTTON[] = {
    { "BP_PUSHBUTTON", { "PBS_NORMAL", "PBS_HOT", "PBS_PRESSED", "PBS_DISABLED", "PBS_DEFAULTED", "PBS_DEFAULTED_ANIMATING" } },
    { "BP_RADIOBUTTON", { "RBS_UNCHECKEDNORMAL", "RBS_UNCHECKEDHOT", "RBS_UNCHECKEDPRESSED", "RBS_UNCHECKEDDISABLED", "RBS_CHECKEDNORMAL", "RBS_CHECKEDHOT", "RBS_CHECKEDPRESSED", "RBS_CHECKEDDISABLED" } },
    { "BP_CHECKBOX", { "CBS_UNCHECKEDNORMAL", "CBS_UNCHECKEDHOT", "CBS_UNCHECKEDPRESSED", "CBS_UNCHECKEDDISABLED", "CBS_CHECKEDNORMAL", "CBS_CHECKEDHOT", "CBS_CHECKEDPRESSED", "CBS_CHECKEDDISABLED", "CBS_MIXEDNORMAL", "CBS_MIXEDHOT", "CBS_MIXEDPRESSED", "CBS_MIXEDDISABLED", "CBS_IMPLICITNORMAL", "CBS_IMPLICITHOT", "CBS_IMPLICITPRESSED", "CBS_IMPLICITDISABLED", "CBS_EXCLUDEDNORMAL", "CBS_EXCLUDEDHOT", "CBS_EXCLUDEDPRESSED", "CBS_EXCLUDEDDISABLED" } },
    { "BP_GROUPBOX", { "GBS_NORMAL", "GBS_DISABLED" } },
    { "BP_USERBUTTON", { NULL } },
    { "BP_COMMANDLINK", { "CMDLS_NORMAL", "CMDLS_HOT", "CMDLS_PRESSED", "CMDLS_DISABLED", "CMDLS_DEFAULTED", "CMDLS_DEFAULTED_ANIMATING" } },
    { "BP_COMMANDLINKGLYPH", { "CMDLGS_NORMAL", "CMDLGS_HOT", "CMDLGS_PRESSED", "CMDLGS_DISABLED", "CMDLGS_DEFAULTED" } },
    { "BP_RADIOBUTTON_HCDISABLED", { "RBS_UNCHECKEDNORMAL", "RBS_UNCHECKEDHOT", "RBS_UNCHECKEDPRESSED", "RBS_UNCHECKEDDISABLED", "RBS_CHECKEDNORMAL", "RBS_CHECKEDHOT", "RBS_CHECKEDPRESSED", "RBS_CHECKEDDISABLED" } },
    { "BP_CHECKBOX_HCDISABLED", { "CBS_UNCHECKEDNORMAL", "CBS_UNCHECKEDHOT", "CBS_UNCHECKEDPRESSED", "CBS_UNCHECKEDDISABLED", "CBS_CHECKEDNORMAL", "CBS_CHECKEDHOT", "CBS_CHECKEDPRESSED", "CBS_CHECKEDDISABLED", "CBS_MIXEDNORMAL", "CBS_MIXEDHOT", "CBS_MIXEDPRESSED", "CBS_MIXEDDISABLED", "CBS_IMPLICITNORMAL", "CBS_IMPLICITHOT", "CBS_IMPLICITPRESSED", "CBS_IMPLICITDISABLED", "CBS_EXCLUDEDNORMAL", "CBS_EXCLUDEDHOT", "CBS_EXCLUDEDPRESSED", "CBS_EXCLUDEDDISABLED" } },
    { "BP_GROUPBOX_HCDISABLED", { "GBS_NORMAL", "GBS_DISABLED" } },
    { "BP_PUSHBUTTONDROPDOWN", { "PBDDS_NORMAL", "PBDDS_DISABLED" } },
};
static const uxm_Part uxm_parts_COMBOBOX[] = {
    { "CP_DROPDOWNBUTTON", { "CBXS_NORMAL", "CBXS_HOT", "CBXS_PRESSED", "CBXS_DISABLED" } },
    { "CP_BACKGROUND", { "CBXS_NORMAL", "CBXS_HOT", "CBXS_PRESSED", "CBXS_DISABLED" } },
    { "CP_TRANSPARENTBACKGROUND", { "CBTBS_NORMAL", "CBTBS_HOT", "CBTBS_DISABLED", "CBTBS_FOCUSED" } },
    { "CP_BORDER", { "CBB_NORMAL", "CBB_HOT", "CBB_FOCUSED", "CBB_DISABLED" } },
    { "CP_READONLY", { "CBRO_NORMAL", "CBRO_HOT", "CBRO_PRESSED", "CBRO_DISABLED" } },
    { "CP_DROPDOWNBUTTONRIGHT", { "CBXSR_NORMAL", "CBXSR_HOT", "CBXSR_PRESSED", "CBXSR_DISABLED" } },
    { "CP_DROPDOWNBUTTONLEFT", { "CBXSL_NORMAL", "CBXSL_HOT", "CBXSL_PRESSED", "CBXSL_DISABLED" } },
    { "CP_CUEBANNER", { "CBCB_NORMAL", "CBCB_HOT", "CBCB_PRESSED", "CBCB_DISABLED" } },
    { "CP_DROPDOWNITEM", { "CBDI_NORMAL", "CBDI_HIGHLIGHTED" } },
};
static const uxm_Part uxm_parts_COMMUNICATIONS[] = {
    { "CSST_TAB", { "CSTB_NORMAL", "CSTB_HOT", "CSTB_SELECTED" } },
};
static const uxm_Part uxm_parts_CONTROLPANEL[] = {
    { "CPANEL_NAVIGATIONPANE", { NULL } },
    { "CPANEL_CONTENTPANE", { NULL } },
    { "CPANEL_NAVIGATIONPANELABEL", { NULL } },
    { "CPANEL_CONTENTPANELABEL", { NULL } },
    { "CPANEL_TITLE", { NULL } },
    { "CPANEL_BODYTEXT", { NULL } },
    { "CPANEL_HELPLINK", { "CPHL_NORMAL", "CPHL_HOT", "CPHL_PRESSED", "CPHL_DISABLED" } },
    { "CPANEL_TASKLINK", { "CPTL_NORMAL", "CPTL_HOT", "CPTL_PRESSED", "CPTL_DISABLED", "CPTL_PAGE" } },
    { "CPANEL_GROUPTEXT", { NULL } },
    { "CPANEL_CONTENTLINK", { "CPCL_NORMAL", "CPCL_HOT", "CPCL_PRESSED", "CPCL_DISABLED" } },
    { "CPANEL_SECTIONTITLELINK", { "CPSTL_NORMAL", "CPSTL_HOT" } },
    { "CPANEL_LARGECOMMANDAREA", { NULL } },
    { "CPANEL_SMALLCOMMANDAREA", { NULL } },
    { "CPANEL_BUTTON", { NULL } },
    { "CPANEL_MESSAGETEXT", { NULL } },
    { "CPANEL_NAVIGATIONPANELINE", { NULL } },
    { "CPANEL_CONTENTPANELINE", { NULL } },
    { "CPANEL_BANNERAREA", { NULL } },
    { "CPANEL_BODYTITLE", { NULL } },
};
static const uxm_Part uxm_parts_DATEPICKER[] = {
    { "DP_DATETEXT", { "DPDT_NORMAL", "DPDT_DISABLED", "DPDT_SELECTED" } },
    { "DP_DATEBORDER", { "DPDB_NORMAL", "DPDB_HOT", "DPDB_FOCUSED", "DPDB_DISABLED" } },
    { "DP_SHOWCALENDARBUTTONRIGHT", { "DPSCBR_NORMAL", "DPSCBR_HOT", "DPSCBR_PRESSED", "DPSCBR_DISABLED" } },
};
static const uxm_Part uxm_parts_DRAGDROP[] = {
    { "DD_COPY", { "DDCOPY_HIGHLIGHT", "DDCOPY_NOHIGHLIGHT" } },
    { "DD_MOVE", { "DDMOVE_HIGHLIGHT", "DDMOVE_NOHIGHLIGHT" } },
    { "DD_UPDATEMETADATA", { "DDUPDATEMETADATA_HIGHLIGHT", "DDUPDATEMETADATA_NOHIGHLIGHT" } },
    { "DD_CREATELINK", { "DDCREATELINK_HIGHLIGHT", "DDCREATELINK_NOHIGHLIGHT" } },
    { "DD_WARNING", { "DDWARNING_HIGHLIGHT", "DDWARNING_NOHIGHLIGHT" } },
    { "DD_NONE", { "DDNONE_HIGHLIGHT", "DDNONE_NOHIGHLIGHT" } },
    { "DD_IMAGEBG", { NULL } },
    { "DD_TEXTBG", { NULL } },
};
static const uxm_Part uxm_parts_EDIT[] = {
    { "EP_EDITTEXT", { "ETS_NORMAL", "ETS_HOT", "ETS_SELECTED", "ETS_DISABLED", "ETS_FOCUSED", "ETS_READONLY", "ETS_ASSIST", "ETS_CUEBANNER" } },
    { "EP_CARET", { NULL } },
    { "EP_BACKGROUND", { "EBS_NORMAL", "EBS_HOT", "EBS_DISABLED", "EBS_FOCUSED", "EBS_READONLY", "EBS_ASSIST" } },
    { "EP_PASSWORD", { NULL } },
    { "EP_BACKGROUNDWITHBORDER", { "EBWBS_NORMAL", "EBWBS_HOT", "EBWBS_DISABLED", "EBWBS_FOCUSED" } },
    { "EP_EDITBORDER_NOSCROLL", { "EPSN_NORMAL", "EPSN_HOT", "EPSN_FOCUSED", "EPSN_DISABLED" } },
    { "EP_EDITBORDER_HSCROLL", { "EPSH_NORMAL", "EPSH_HOT", "EPSH_FOCUSED", "EPSH_DISABLED" } },
    { "EP_EDITBORDER_VSCROLL", { "EPSV_NORMAL", "EPSV_HOT", "EPSV_FOCUSED", "EPSV_DISABLED" } },
    { "EP_EDITBORDER_HVSCROLL", { "EPSHV_NORMAL", "EPSHV_HOT", "EPSHV_FOCUSED", "EPSHV_DISABLED" } },
};
static const uxm_Part uxm_parts_EXPLORERBAR[] = {
    { "EBP_HEADERBACKGROUND", { NULL } },
    { "EBP_HEADERCLOSE", { "EBHC_NORMAL", "EBHC_HOT", "EBHC_PRESSED" } },
    { "EBP_HEADERPIN", { "EBHP_NORMAL", "EBHP_HOT", "EBHP_PRESSED", "EBHP_SELECTEDNORMAL", "EBHP_SELECTEDHOT", "EBHP_SELECTEDPRESSED" } },
    { "EBP_IEBARMENU", { "EBM_NORMAL", "EBM_HOT", "EBM_PRESSED" } },
    { "EBP_NORMALGROUPBACKGROUND", { NULL } },
    { "EBP_NORMALGROUPCOLLAPSE", { "EBNGC_NORMAL", "EBNGC_HOT", "EBNGC_PRESSED" } },
    { "EBP_NORMALGROUPEXPAND", { "EBNGE_NORMAL", "EBNGE_HOT", "EBNGE_PRESSED" } },
    { "EBP_NORMALGROUPHEAD", { NULL } },
    { "EBP_SPECIALGROUPBACKGROUND", { NULL } },
    { "EBP_SPECIALGROUPCOLLAPSE", { "EBSGC_NORMAL", "EBSGC_HOT", "EBSGC_PRESSED" } },
    { "EBP_SPECIALGROUPEXPAND", { "EBSGE_NORMAL", "EBSGE_HOT", "EBSGE_PRESSED" } },
    { "EBP_SPECIALGROUPHEAD", { NULL } },
};
static const uxm_Part uxm_parts_FLYOUT[] = {
    { "FLYOUT_HEADER", { NULL } },
    { "FLYOUT_BODY", { "FBS_NORMAL", "FBS_EMPHASIZED" } },
    { "FLYOUT_LABEL", { "FLS_NORMAL", "FLS_SELECTED", "FLS_EMPHASIZED", "FLS_DISABLED" } },
    { "FLYOUT_LINK", { "FLYOUTLINK_NORMAL", "FLYOUTLINK_HOVER" } },
    { "FLYOUT_DIVIDER", { NULL } },
    { "FLYOUT_WINDOW", { NULL } },
    { "FLYOUT_LINKAREA", { NULL } },
    { "FLYOUT_LINKHEADER", { "FLH_NORMAL", "FLH_HOVER" } },
};
static const uxm_Part uxm_parts_HEADER[] = {
    { "HP_HEADERITEM", { "HIS_NORMAL", "HIS_HOT", "HIS_PRESSED", "HIS_SORTEDNORMAL", "HIS_SORTEDHOT", "HIS_SORTEDPRESSED", "HIS_ICONNORMAL", "HIS_ICONHOT", "HIS_ICONPRESSED", "HIS_ICONSORTEDNORMAL", "HIS_ICONSORTEDHOT", "HIS_ICONSORTEDPRESSED" } },
    { "HP_HEADERITEMLEFT", { "HILS_NORMAL", "HILS_HOT", "HILS_PRESSED" } },
    { "HP_HEADERITEMRIGHT", { "HIRS_NORMAL", "HIRS_HOT", "HIRS_PRESSED" } },
    { "HP_HEADERSORTARROW", { "HSAS_SORTEDUP", "HSAS_SORTEDDOWN" } },
    { "HP_HEADERDROPDOWN", { "HDDS_NORMAL", "HDDS_SOFTHOT", "HDDS_HOT" } },
    { "HP_HEADERDROPDOWNFILTER", { "HDDFS_NORMAL", "HDDFS_SOFTHOT", "HDDFS_HOT" } },
    { "HP_HEADEROVERFLOW", { "HOFS_NORMAL", "HOFS_HOT" } },
};
static const uxm_Part uxm_parts_LISTBOX[] = {
    { "LBCP_BORDER_HSCROLL", { "LBPSH_NORMAL", "LBPSH_FOCUSED", "LBPSH_HOT", "LBPSH_DISABLED" } },
    { "LBCP_BORDER_HVSCROLL", { "LBPSHV_NORMAL", "LBPSHV_FOCUSED", "LBPSHV_HOT", "LBPSHV_DISABLED" } },
    { "LBCP_BORDER_NOSCROLL", { "LBPSN_NORMAL", "LBPSN_FOCUSED", "LBPSN_HOT", "LBPSN_DISABLED" } },
    { "LBCP_BORDER_VSCROLL", { "LBPSV_NORMAL", "LBPSV_FOCUSED", "LBPSV_HOT", "LBPSV_DISABLED" } },
    { "LBCP_ITEM", { "LBPSI_HOT", "LBPSI_HOTSELECTED", "LBPSI_SELECTED", "LBPSI_SELECTEDNOTFOCUS" } },
};
static const uxm_Part uxm_parts_LISTVIEW[] = {
    { "LVP_LISTITEM", { "LISS_NORMAL", "LISS_HOT", "LISS_SELECTED", "LISS_DISABLED", "LISS_SELECTEDNOTFOCUS", "LISS_HOTSELECTED" } },
    { "LVP_LISTGROUP", { NULL } },
    { "LVP_LISTDETAIL", { NULL } },
    { "LVP_LISTSORTEDDETAIL", { NULL } },
    { "LVP_EMPTYTEXT", { NULL } },
    { "LVP_GROUPHEADER", { "LVGH_OPEN", "LVGH_OPENHOT", "LVGH_OPENSELECTED", "LVGH_OPENSELECTEDHOT", "LVGH_OPENSELECTEDNOTFOCUSED", "LVGH_OPENSELECTEDNOTFOCUSEDHOT", "LVGH_OPENMIXEDSELECTION", "LVGH_OPENMIXEDSELECTIONHOT", "LVGH_CLOSE", "LVGH_CLOSEHOT", "LVGH_CLOSESELECTED", "LVGH_CLOSESELECTEDHOT", "LVGH_CLOSESELECTEDNOTFOCUSED", "LVGH_CLOSESELECTEDNOTFOCUSEDHOT", "LVGH_CLOSEMIXEDSELECTION", "LVGH_CLOSEMIXEDSELECTIONHOT" } },
    { "LVP_GROUPHEADERLINE", { "LVGHL_OPEN", "LVGHL_OPENHOT", "LVGHL_OPENSELECTED", "LVGHL_OPENSELECTEDHOT", "LVGHL_OPENSELECTEDNOTFOCUSED", "LVGHL_OPENSELECTEDNOTFOCUSEDHOT", "LVGHL_OPENMIXEDSELECTION", "LVGHL_OPENMIXEDSELECTIONHOT", "LVGHL_CLOSE", "LVGHL_CLOSEHOT", "LVGHL_CLOSESELECTED", "LVGHL_CLOSESELECTEDHOT", "LVGHL_CLOSESELECTEDNOTFOCUSED", "LVGHL_CLOSESELECTEDNOTFOCUSEDHOT", "LVGHL_CLOSEMIXEDSELECTION", "LVGHL_CLOSEMIXEDSELECTIONHOT" } },
    { "LVP_EXPANDBUTTON", { "LVEB_NORMAL", "LVEB_HOVER", "LVEB_PUSHED" } },
    { "LVP_COLLAPSEBUTTON", { "LVCB_NORMAL", "LVCB_HOVER", "LVCB_PUSHED" } },
    { "LVP_COLUMNDETAIL", { NULL } },
};
static const uxm_Part uxm_parts_MENU[] = {
    { "MENU_MENUITEM_TMSCHEMA", { NULL } },
    { "MENU_MENUDROPDOWN_TMSCHEMA", { NULL } },
    { "MENU_MENUBARITEM_TMSCHEMA", { NULL } },
    { "MENU_MENUBARDROPDOWN_TMSCHEMA", { NULL } },
    { "MENU_CHEVRON_TMSCHEMA", { NULL } },
    { "MENU_SEPARATOR_TMSCHEMA", { NULL } },
    { "MENU_BARBACKGROUND", { "MB_ACTIVE", "MB_INACTIVE" } },
    { "MENU_BARITEM", { "MBI_NORMAL", "MBI_HOT", "MBI_PUSHED", "MBI_DISABLED", "MBI_DISABLEDHOT", "MBI_DISABLEDPUSHED" } },
    { "MENU_POPUPBACKGROUND", { NULL } },
    { "MENU_POPUPBORDERS", { NULL } },
    { "MENU_POPUPCHECK", { "MC_CHECKMARKNORMAL", "MC_CHECKMARKDISABLED", "MC_BULLETNORMAL", "MC_BULLETDISABLED" } },
    { "MENU_POPUPCHECKBACKGROUND", { "MCB_DISABLED", "MCB_NORMAL", "MCB_BITMAP" } },
    { "MENU_POPUPGUTTER", { NULL } },
    { "MENU_POPUPITEM", { "MPI_NORMAL", "MPI_HOT", "MPI_DISABLED", "MPI_DISABLEDHOT" } },
    { "MENU_POPUPSEPARATOR", { NULL } },
    { "MENU_POPUPSUBMENU", { "MSM_NORMAL", "MSM_DISABLED" } },
    { "MENU_SYSTEMCLOSE", { "MSYSC_NORMAL", "MSYSC_DISABLED" } },
    { "MENU_SYSTEMMAXIMIZE", { "MSYSMX_NORMAL", "MSYSMX_DISABLED" } },
    { "MENU_SYSTEMMINIMIZE", { "MSYSMN_NORMAL", "MSYSMN_DISABLED" } },
    { "MENU_SYSTEMRESTORE", { "MSYSR_NORMAL", "MSYSR_DISABLED" } },
    { "MENU_POPUPSUBMENUHCHOT", { "MSMHC_HOT" } },
    { "MENU_SYSTEMCLOSEHCHOT", { "MSYSCHC_HOT" } },
    { "MENU_SYSTEMMAXIMIZEHCHOT", { "MSYSMXHC_HOT" } },
    { "MENU_SYSTEMMINIMIZEHCHOT", { "MSYSMNHC_HOT" } },
    { "MENU_SYSTEMRESTOREHCHOT", { "MSYSRHC_HOT" } },
    { "MENU_POPUPITEMKBFOCUS", { "MPIKBFOCUS_NORMAL" } },
    { "MENU_POPUPITEMFOCUSABLE", { "MPIF_NORMAL", "MPIF_HOT", "MPIF_DISABLED", "MPIF_DISABLEDHOT" } },
};
static const uxm_Part uxm_parts_NAVIGATION[] = {
    { "NAV_BACKBUTTON", { "NAV_BB_NORMAL", "NAV_BB_HOT", "NAV_BB_PRESSED", "NAV_BB_DISABLED" } },
    { "NAV_FORWARDBUTTON", { "NAV_FB_NORMAL", "NAV_FB_HOT", "NAV_FB_PRESSED", "NAV_FB_DISABLED" } },
    { "NAV_MENUBUTTON", { "NAV_MB_NORMAL", "NAV_MB_HOT", "NAV_MB_PRESSED", "NAV_MB_DISABLED" } },
};
static const uxm_Part uxm_parts_PROGRESS[] = {
    { "PP_BAR", { NULL } },
    { "PP_BARVERT", { NULL } },
    { "PP_CHUNK", { NULL } },
    { "PP_CHUNKVERT", { NULL } },
    { "PP_FILL", { "PBFS_NORMAL", "PBFS_ERROR", "PBFS_PAUSED", "PBFS_PARTIAL" } },
    { "PP_FILLVERT", { "PBFVS_NORMAL", "PBFVS_ERROR", "PBFVS_PAUSED", "PBFVS_PARTIAL" } },
    { "PP_PULSEOVERLAY", { NULL } },
    { "PP_MOVEOVERLAY", { NULL } },
    { "PP_PULSEOVERLAYVERT", { NULL } },
    { "PP_MOVEOVERLAYVERT", { NULL } },
    { "PP_TRANSPARENTBAR", { "PBBS_NORMAL", "PBBS_PARTIAL" } },
    { "PP_TRANSPARENTBARVERT", { "PBBVS_NORMAL", "PBBVS_PARTIAL" } },
};
static const uxm_Part uxm_parts_REBAR[] = {
    { "RP_GRIPPER", { NULL } },
    { "RP_GRIPPERVERT", { NULL } },
    { "RP_BAND", { NULL } },
    { "RP_CHEVRON", { "CHEVS_NORMAL", "CHEVS_HOT", "CHEVS_PRESSED" } },
    { "RP_CHEVRONVERT", { "CHEVSV_NORMAL", "CHEVSV_HOT", "CHEVSV_PRESSED" } },
    { "RP_BACKGROUND", { NULL } },
    { "RP_SPLITTER", { "SPLITS_NORMAL", "SPLITS_HOT", "SPLITS_PRESSED" } },
    { "RP_SPLITTERVERT", { "SPLITSV_NORMAL", "SPLITSV_HOT", "SPLITSV_PRESSED" } },
};
static const uxm_Part uxm_parts_SCROLLBAR[] = {
    { "SBP_ARROWBTN", { "ABS_UPNORMAL", "ABS_UPHOT", "ABS_UPPRESSED", "ABS_UPDISABLED", "ABS_DOWNNORMAL", "ABS_DOWNHOT", "ABS_DOWNPRESSED", "ABS_DOWNDISABLED", "ABS_LEFTNORMAL", "ABS_LEFTHOT", "ABS_LEFTPRESSED", "ABS_LEFTDISABLED", "ABS_RIGHTNORMAL", "ABS_RIGHTHOT", "ABS_RIGHTPRESSED", "ABS_RIGHTDISABLED", "ABS_UPHOVER", "ABS_DOWNHOVER", "ABS_LEFTHOVER", "ABS_RIGHTHOVER" } },
    { "SBP_THUMBBTNHORZ", { "SCRBS_NORMAL", "SCRBS_HOT", "SCRBS_PRESSED", "SCRBS_DISABLED", "SCRBS_HOVER" } },
    { "SBP_THUMBBTNVERT", { "SCRBS_NORMAL", "SCRBS_HOT", "SCRBS_PRESSED", "SCRBS_DISABLED", "SCRBS_HOVER" } },
    { "SBP_LOWERTRACKHORZ", { "SCRBS_NORMAL", "SCRBS_HOT", "SCRBS_PRESSED", "SCRBS_DISABLED", "SCRBS_HOVER" } },
    { "SBP_UPPERTRACKHORZ", { "SCRBS_NORMAL", "SCRBS_HOT", "SCRBS_PRESSED", "SCRBS_DISABLED", "SCRBS_HOVER" } },
    { "SBP_LOWERTRACKVERT", { "SCRBS_NORMAL", "SCRBS_HOT", "SCRBS_PRESSED", "SCRBS_DISABLED", "SCRBS_HOVER" } },
    { "SBP_UPPERTRACKVERT", { "SCRBS_NORMAL", "SCRBS_HOT", "SCRBS_PRESSED", "SCRBS_DISABLED", "SCRBS_HOVER" } },
    { "SBP_GRIPPERHORZ", { "SCRBS_NORMAL", "SCRBS_HOT", "SCRBS_PRESSED", "SCRBS_DISABLED", "SCRBS_HOVER" } },
    { "SBP_GRIPPERVERT", { "SCRBS_NORMAL", "SCRBS_HOT", "SCRBS_PRESSED", "SCRBS_DISABLED", "SCRBS_HOVER" } },
    { "SBP_SIZEBOX", { "SZB_RIGHTALIGN", "SZB_LEFTALIGN", "SZB_TOPRIGHTALIGN", "SZB_TOPLEFTALIGN", "SZB_HALFBOTTOMRIGHTALIGN", "SZB_HALFBOTTOMLEFTALIGN", "SZB_HALFTOPRIGHTALIGN", "SZB_HALFTOPLEFTALIGN" } },
    { "SBP_SIZEBOXBKGND", { "SCRBS_NORMAL", "SCRBS_HOT", "SCRBS_PRESSED", "SCRBS_DISABLED", "SCRBS_HOVER" } },
};
static const uxm_Part uxm_parts_SPIN[] = {
    { "SPNP_UP", { "UPS_NORMAL", "UPS_HOT", "UPS_PRESSED", "UPS_DISABLED" } },
    { "SPNP_DOWN", { "DNS_NORMAL", "DNS_HOT", "DNS_PRESSED", "DNS_DISABLED" } },
    { "SPNP_UPHORZ", { "UPHZS_NORMAL", "UPHZS_HOT", "UPHZS_PRESSED", "UPHZS_DISABLED" } },
    { "SPNP_DOWNHORZ", { "DNHZS_NORMAL", "DNHZS_HOT", "DNHZS_PRESSED", "DNHZS_DISABLED" } },
};
static const uxm_Part uxm_parts_STATUS[] = {
    { "SP_PANE", { NULL } },
    { "SP_GRIPPERPANE", { NULL } },
    { "SP_GRIPPER", { NULL } },
};
static const uxm_Part uxm_parts_TAB[] = {
    { "TABP_TABITEM", { "TIS_NORMAL", "TIS_HOT", "TIS_SELECTED", "TIS_DISABLED", "TIS_FOCUSED" } },
    { "TABP_TABITEMLEFTEDGE", { "TILES_NORMAL", "TILES_HOT", "TILES_SELECTED", "TILES_DISABLED", "TILES_FOCUSED" } },
    { "TABP_TABITEMRIGHTEDGE", { "TIRES_NORMAL", "TIRES_HOT", "TIRES_SELECTED", "TIRES_DISABLED", "TIRES_FOCUSED" } },
    { "TABP_TABITEMBOTHEDGE", { "TIBES_NORMAL", "TIBES_HOT", "TIBES_SELECTED", "TIBES_DISABLED", "TIBES_FOCUSED" } },
    { "TABP_TOPTABITEM", { "TTIS_NORMAL", "TTIS_HOT", "TTIS_SELECTED", "TTIS_DISABLED", "TTIS_FOCUSED" } },
    { "TABP_TOPTABITEMLEFTEDGE", { "TTILES_NORMAL", "TTILES_HOT", "TTILES_SELECTED", "TTILES_DISABLED", "TTILES_FOCUSED" } },
    { "TABP_TOPTABITEMRIGHTEDGE", { "TTIRES_NORMAL", "TTIRES_HOT", "TTIRES_SELECTED", "TTIRES_DISABLED", "TTIRES_FOCUSED" } },
    { "TABP_TOPTABITEMBOTHEDGE", { "TTIBES_NORMAL", "TTIBES_HOT", "TTIBES_SELECTED", "TTIBES_DISABLED", "TTIBES_FOCUSED" } },
    { "TABP_PANE", { NULL } },
    { "TABP_BODY", { NULL } },
    { "TABP_AEROWIZARDBODY", { NULL } },
};
static const uxm_Part uxm_parts_TASKDIALOG[] = {
    { "TDLG_PRIMARYPANEL", { NULL } },
    { "TDLG_MAININSTRUCTIONPANE", { NULL } },
    { "TDLG_MAINICON", { NULL } },
    { "TDLG_CONTENTPANE", { "TDLGCPS_STANDALONE" } },
    { "TDLG_CONTENTICON", { NULL } },
    { "TDLG_EXPANDEDCONTENT", { NULL } },
    { "TDLG_COMMANDLINKPANE", { NULL } },
    { "TDLG_SECONDARYPANEL", { NULL } },
    { "TDLG_CONTROLPANE", { NULL } },
    { "TDLG_BUTTONSECTION", { NULL } },
    { "TDLG_BUTTONWRAPPER", { NULL } },
    { "TDLG_EXPANDOTEXT", { NULL } },
    { "TDLG_EXPANDOBUTTON", { "TDLGEBS_NORMAL", "TDLGEBS_HOVER", "TDLGEBS_PRESSED", "TDLGEBS_EXPANDEDNORMAL", "TDLGEBS_EXPANDEDHOVER", "TDLGEBS_EXPANDEDPRESSED", "TDLGEBS_NORMALDISABLED", "TDLGEBS_EXPANDEDDISABLED" } },
    { "TDLG_VERIFICATIONTEXT", { NULL } },
    { "TDLG_FOOTNOTEPANE", { NULL } },
    { "TDLG_FOOTNOTEAREA", { NULL } },
    { "TDLG_FOOTNOTESEPARATOR", { NULL } },
    { "TDLG_EXPANDEDFOOTERAREA", { NULL } },
    { "TDLG_PROGRESSBAR", { NULL } },
    { "TDLG_IMAGEALIGNMENT", { NULL } },
    { "TDLG_RADIOBUTTONPANE", { NULL } },
};
static const uxm_Part uxm_parts_TEXTSTYLE[] = {
    { "TEXT_MAININSTRUCTION", { NULL } },
    { "TEXT_INSTRUCTION", { NULL } },
    { "TEXT_BODYTITLE", { NULL } },
    { "TEXT_BODYTEXT", { NULL } },
    { "TEXT_SECONDARYTEXT", { NULL } },
    { "TEXT_HYPERLINKTEXT", { "TS_HYPERLINK_NORMAL", "TS_HYPERLINK_HOT", "TS_HYPERLINK_PRESSED", "TS_HYPERLINK_DISABLED" } },
    { "TEXT_EXPANDED", { NULL } },
    { "TEXT_LABEL", { NULL } },
    { "TEXT_CONTROLLABEL", { "TS_CONTROLLABEL_NORMAL", "TS_CONTROLLABEL_DISABLED" } },
};
static const uxm_Part uxm_parts_TOOLBAR[] = {
    { "TP_BUTTON", { "TS_NORMAL", "TS_HOT", "TS_PRESSED", "TS_DISABLED", "TS_CHECKED", "TS_HOTCHECKED", "TS_NEARHOT", "TS_OTHERSIDEHOT" } },
    { "TP_DROPDOWNBUTTON", { "TS_NORMAL", "TS_HOT", "TS_PRESSED", "TS_DISABLED", "TS_CHECKED", "TS_HOTCHECKED", "TS_NEARHOT", "TS_OTHERSIDEHOT" } },
    { "TP_SPLITBUTTON", { "TS_NORMAL", "TS_HOT", "TS_PRESSED", "TS_DISABLED", "TS_CHECKED", "TS_HOTCHECKED", "TS_NEARHOT", "TS_OTHERSIDEHOT" } },
    { "TP_SPLITBUTTONDROPDOWN", { "TS_NORMAL", "TS_HOT", "TS_PRESSED", "TS_DISABLED", "TS_CHECKED", "TS_HOTCHECKED", "TS_NEARHOT", "TS_OTHERSIDEHOT" } },
    { "TP_SEPARATOR", { "TS_NORMAL", "TS_HOT", "TS_PRESSED", "TS_DISABLED", "TS_CHECKED", "TS_HOTCHECKED", "TS_NEARHOT", "TS_OTHERSIDEHOT" } },
    { "TP_SEPARATORVERT", { "TS_NORMAL", "TS_HOT", "TS_PRESSED", "TS_DISABLED", "TS_CHECKED", "TS_HOTCHECKED", "TS_NEARHOT", "TS_OTHERSIDEHOT" } },
    { "TP_DROPDOWNBUTTONGLYPH", { "TS_NORMAL", "TS_HOT", "TS_PRESSED", "TS_DISABLED", "TS_CHECKED", "TS_HOTCHECKED", "TS_NEARHOT", "TS_OTHERSIDEHOT" } },
};
static const uxm_Part uxm_parts_TOOLTIP[] = {
    { "TTP_STANDARD", { "TTSS_NORMAL", "TTSS_LINK" } },
    { "TTP_STANDARDTITLE", { "TTSS_NORMAL", "TTSS_LINK" } },
    { "TTP_BALLOON", { "TTBS_NORMAL", "TTBS_LINK" } },
    { "TTP_BALLOONTITLE", { "TTBS_NORMAL", "TTBS_LINK" } },
    { "TTP_CLOSE", { "TTCS_NORMAL", "TTCS_HOT", "TTCS_PRESSED" } },
    { "TTP_BALLOONSTEM", { "TTBSS_POINTINGUPLEFTWALL", "TTBSS_POINTINGUPCENTERED", "TTBSS_POINTINGUPRIGHTWALL", "TTBSS_POINTINGDOWNRIGHTWALL", "TTBSS_POINTINGDOWNCENTERED", "TTBSS_POINTINGDOWNLEFTWALL" } },
    { "TTP_WRENCH", { "TTWS_NORMAL", "TTWS_HOT", "TTWS_PRESSED" } },
};
static const uxm_Part uxm_parts_TRACKBAR[] = {
    { "TKP_TRACK", { "TRS_NORMAL" } },
    { "TKP_TRACKVERT", { "TRVS_NORMAL" } },
    { "TKP_THUMB", { "TUS_NORMAL", "TUS_HOT", "TUS_PRESSED", "TUS_FOCUSED", "TUS_DISABLED" } },
    { "TKP_THUMBBOTTOM", { "TUBS_NORMAL", "TUBS_HOT", "TUBS_PRESSED", "TUBS_FOCUSED", "TUBS_DISABLED" } },
    { "TKP_THUMBTOP", { "TUTS_NORMAL", "TUTS_HOT", "TUTS_PRESSED", "TUTS_FOCUSED", "TUTS_DISABLED" } },
    { "TKP_THUMBVERT", { "TUVS_NORMAL", "TUVS_HOT", "TUVS_PRESSED", "TUVS_FOCUSED", "TUVS_DISABLED" } },
    { "TKP_THUMBLEFT", { "TUVLS_NORMAL", "TUVLS_HOT", "TUVLS_PRESSED", "TUVLS_FOCUSED", "TUVLS_DISABLED" } },
    { "TKP_THUMBRIGHT", { "TUVRS_NORMAL", "TUVRS_HOT", "TUVRS_PRESSED", "TUVRS_FOCUSED", "TUVRS_DISABLED" } },
    { "TKP_TICS", { "TSS_NORMAL" } },
    { "TKP_TICSVERT", { "TSVS_NORMAL" } },
};
static const uxm_Part uxm_parts_TREEVIEW[] = {
    { "TVP_TREEITEM", { "TREIS_NORMAL", "TREIS_HOT", "TREIS_SELECTED", "TREIS_DISABLED", "TREIS_SELECTEDNOTFOCUS", "TREIS_HOTSELECTED" } },
    { "TVP_GLYPH", { "GLPS_CLOSED", "GLPS_OPENED" } },
    { "TVP_BRANCH", { NULL } },
    { "TVP_HOTGLYPH", { "HGLPS_CLOSED", "HGLPS_OPENED" } },
};
static const uxm_Part uxm_parts_USERTILE[] = {
    { "UTP_STROKEBACKGROUND", { NULL } },
    { "UTP_HOVERBACKGROUND", { "UTS_NORMAL", "UTS_HOT", "UTS_PRESSED" } },
};
static const uxm_Part uxm_parts_TEXTSELECTIONGRIPPER[] = {
    { "TSGP_GRIPPER", { "TSGS_NORMAL", "TSGS_CENTERED" } },
};
static const uxm_Part uxm_parts_WINDOW[] = {
    { "WP_CAPTION", { "CS_ACTIVE", "CS_INACTIVE", "CS_DISABLED" } },
    { "WP_SMALLCAPTION", { "SCS_ACTIVE", "SCS_INACTIVE", "SCS_DISABLED" } },
    { "WP_MINCAPTION", { "MNCS_ACTIVE", "MNCS_INACTIVE", "MNCS_DISABLED" } },
    { "WP_SMALLMINCAPTION", { "MNCS_ACTIVE", "MNCS_INACTIVE", "MNCS_DISABLED" } },
    { "WP_MAXCAPTION", { "MXCS_ACTIVE", "MXCS_INACTIVE", "MXCS_DISABLED" } },
    { "WP_SMALLMAXCAPTION", { "MXCS_ACTIVE", "MXCS_INACTIVE", "MXCS_DISABLED" } },
    { "WP_FRAMELEFT", { "FRL_ACTIVE", "FRL_INACTIVE" } },
    { "WP_FRAMERIGHT", { "FRR_ACTIVE", "FRR_INACTIVE" } },
    { "WP_FRAMEBOTTOM", { "FRB_ACTIVE", "FRB_INACTIVE" } },
    { "WP_SMALLFRAMELEFT", { "SFRL_ACTIVE", "SFRL_INACTIVE" } },
    { "WP_SMALLFRAMERIGHT", { "SFRR_ACTIVE", "SFRR_INACTIVE" } },
    { "WP_SMALLFRAMEBOTTOM", { "SFRB_ACTIVE", "SFRB_INACTIVE" } },
    { "WP_SYSBUTTON", { "SBS_NORMAL", "SBS_HOT", "SBS_PUSHED", "SBS_DISABLED" } },
    { "WP_MDISYSBUTTON", { "SBS_NORMAL", "SBS_HOT", "SBS_PUSHED", "SBS_DISABLED" } },
    { "WP_MINBUTTON", { "MINBS_NORMAL", "MINBS_HOT", "MINBS_PUSHED", "MINBS_DISABLED" } },
    { "WP_MDIMINBUTTON", { "MDMI_NORMAL", "MDMI_HOT", "MDMI_PUSHED", "MDMI_DISABLED" } },
    { "WP_MAXBUTTON", { "MAXBS_NORMAL", "MAXBS_HOT", "MAXBS_PUSHED", "MAXBS_DISABLED" } },
    { "WP_CLOSEBUTTON", { "CBS_NORMAL", "CBS_HOT", "CBS_PUSHED", "CBS_DISABLED" } },
    { "WP_SMALLCLOSEBUTTON", { "SCBS_NORMAL", "SCBS_HOT", "SCBS_PUSHED", "SCBS_DISABLED" } },
    { "WP_MDICLOSEBUTTON", { "MDCL_NORMAL", "MDCL_HOT", "MDCL_PUSHED", "MDCL_DISABLED" } },
    { "WP_RESTOREBUTTON", { "RBS_NORMAL", "RBS_HOT", "RBS_PUSHED", "RBS_DISABLED" } },
    { "WP_MDIRESTOREBUTTON", { "MDRE_NORMAL", "MDRE_HOT", "MDRE_PUSHED", "MDRE_DISABLED" } },
    { "WP_HELPBUTTON", { "HBS_NORMAL", "HBS_HOT", "HBS_PUSHED", "HBS_DISABLED" } },
    { "WP_MDIHELPBUTTON", { "HBS_NORMAL", "HBS_HOT", "HBS_PUSHED", "HBS_DISABLED" } },
    { "WP_HORZSCROLL", { "HSS_NORMAL", "HSS_HOT", "HSS_PUSHED", "HSS_DISABLED" } },
    { "WP_HORZTHUMB", { "HTS_NORMAL", "HTS_HOT", "HTS_PUSHED", "HTS_DISABLED" } },
    { "WP_VERTSCROLL", { "VSS_NORMAL", "VSS_HOT", "VSS_PUSHED", "VSS_DISABLED" } },
    { "WP_VERTTHUMB", { "VTS_NORMAL", "VTS_HOT", "VTS_PUSHED", "VTS_DISABLED" } },
    { "WP_DIALOG", { NULL } },
    { "WP_CAPTIONSIZINGTEMPLATE", { NULL } },
    { "WP_SMALLCAPTIONSIZINGTEMPLATE", { NULL } },
    { "WP_FRAMELEFTSIZINGTEMPLATE", { NULL } },
    { "WP_SMALLFRAMELEFTSIZINGTEMPLATE", { NULL } },
    { "WP_FRAMERIGHTSIZINGTEMPLATE", { NULL } },
    { "WP_SMALLFRAMERIGHTSIZINGTEMPLATE", { NULL } },
    { "WP_FRAMEBOTTOMSIZINGTEMPLATE", { NULL } },
    { "WP_SMALLFRAMEBOTTOMSIZINGTEMPLATE", { NULL } },
    { "WP_FRAME", { "FS_ACTIVE", "FS_INACTIVE" } },
    { "WP_BORDER", { NULL } },
};
static const uxm_Part uxm_parts_LINK[] = {
    { "LP_HYPERLINK", { "HLS_NORMALTEXT", "HLS_LINKTEXT" } },
};
static const uxm_Part uxm_parts_EMPTYMARKUP[] = {
    { "EMP_MARKUPTEXT", { "EMT_NORMALTEXT", "EMT_LINKTEXT" } },
};
static const uxm_Part uxm_parts_STATIC[] = {
    { "STAT_TEXT", { NULL } },
};
static const uxm_Part uxm_parts_PAGE[] = {
    { "PGRP_UP", { "UPS_NORMAL", "UPS_HOT", "UPS_PRESSED", "UPS_DISABLED" } },
    { "PGRP_DOWN", { "DNS_NORMAL", "DNS_HOT", "DNS_PRESSED", "DNS_DISABLED" } },
    { "PGRP_UPHORZ", { "UPHZS_NORMAL", "UPHZS_HOT", "UPHZS_PRESSED", "UPHZS_DISABLED" } },
    { "PGRP_DOWNHORZ", { "DNHZS_NORMAL", "DNHZS_HOT", "DNHZS_PRESSED", "DNHZS_DISABLED" } },
};
static const uxm_Part uxm_parts_MONTHCAL[] = {
    { "MC_BACKGROUND", { NULL } },
    { "MC_BORDERS", { NULL } },
    { "MC_GRIDBACKGROUND", { NULL } },
    { "MC_COLHEADERSPLITTER", { NULL } },
    { "MC_GRIDCELLBACKGROUND", { "MCGCB_SELECTED", "MCGCB_HOT", "MCGCB_SELECTEDHOT", "MCGCB_SELECTEDNOTFOCUSED", "MCGCB_TODAY", "MCGCB_TODAYSELECTED" } },
    { "MC_GRIDCELL", { "MCGC_HOT", "MCGC_HASSTATE", "MCGC_HASSTATEHOT", "MCGC_TODAY", "MCGC_TODAYSELECTED", "MCGC_SELECTED", "MCGC_SELECTEDHOT" } },
    { "MC_GRIDCELLUPPER", { "MCGCU_HOT", "MCGCU_HASSTATE", "MCGCU_HASSTATEHOT", "MCGCU_SELECTED", "MCGCU_SELECTEDHOT" } },
    { "MC_TRAILINGGRIDCELL", { "MCTGC_HOT", "MCTGC_HASSTATE", "MCTGC_HASSTATEHOT", "MCTGC_TODAY", "MCTGC_TODAYSELECTED", "MCTGC_SELECTED", "MCTGC_SELECTEDHOT" } },
    { "MC_TRAILINGGRIDCELLUPPER", { "MCTGCU_HOT", "MCTGCU_HASSTATE", "MCTGCU_HASSTATEHOT", "MCTGCU_SELECTED", "MCTGCU_SELECTEDHOT" } },
    { "MC_NAVNEXT", { "MCNN_NORMAL", "MCNN_HOT", "MCNN_PRESSED", "MCNN_DISABLED" } },
    { "MC_NAVPREV", { "MCNP_NORMAL", "MCNP_HOT", "MCNP_PRESSED", "MCNP_DISABLED" } },
};
static const uxm_Part uxm_parts_CLOCK[] = {
    { "CLP_TIME", { "CLS_NORMAL", "CLS_HOT", "CLS_PRESSED" } },
};
static const uxm_Part uxm_parts_TRAYNOTIFY[] = {
    { "TNP_BACKGROUND", { NULL } },
    { "TNP_ANIMBACKGROUND", { NULL } },
};
static const uxm_Part uxm_parts_TASKBAR[] = {
    { "TBP_BACKGROUNDBOTTOM", { NULL } },
    { "TBP_BACKGROUNDRIGHT", { NULL } },
    { "TBP_BACKGROUNDTOP", { NULL } },
    { "TBP_BACKGROUNDLEFT", { NULL } },
    { "TBP_SIZINGBARBOTTOM", { NULL } },
    { "TBP_SIZINGBARRIGHT", { NULL } },
    { "TBP_SIZINGBARTOP", { NULL } },
    { "TBP_SIZINGBARLEFT", { NULL } },
};
static const uxm_Part uxm_parts_TASKBAND[] = {
    { "TDP_GROUPCOUNT", { NULL } },
    { "TDP_FLASHBUTTON", { NULL } },
    { "TDP_FLASHBUTTONGROUPMENU", { NULL } },
};
static const uxm_Part uxm_parts_STARTPANEL[] = {
    { "SPP_USERPANE", { NULL } },
    { "SPP_MOREPROGRAMS", { NULL } },
    { "SPP_MOREPROGRAMSARROW", { "SPS_NORMAL", "SPS_HOT", "SPS_PRESSED" } },
    { "SPP_PROGLIST", { NULL } },
    { "SPP_PROGLISTSEPARATOR", { NULL } },
    { "SPP_PLACESLIST", { NULL } },
    { "SPP_PLACESLISTSEPARATOR", { NULL } },
    { "SPP_LOGOFF", { NULL } },
    { "SPP_LOGOFFBUTTONS", { "SPLS_NORMAL", "SPLS_HOT", "SPLS_PRESSED" } },
    { "SPP_USERPICTURE", { NULL } },
    { "SPP_PREVIEW", { NULL } },
    { "SPP_MOREPROGRAMSTAB", { "SPMPT_NORMAL", "SPMPT_HOT", "SPMPT_SELECTED", "SPMPT_DISABLED", "SPMPT_FOCUSED" } },
    { "SPP_NSCHOST", { NULL } },
    { "SPP_SOFTWAREEXPLORER", { "SPSE_NORMAL", "SPSE_HOT", "SPSE_SELECTED", "SPSE_DISABLED", "SPSE_FOCUSED" } },
    { "SPP_OPENBOX", { "SPOB_NORMAL", "SPOB_HOT", "SPOB_SELECTED", "SPOB_DISABLED", "SPOB_FOCUSED" } },
    { "SPP_SEARCHVIEW", { NULL } },
    { "SPP_MOREPROGRAMSARROWBACK", { "SPSB_NORMAL", "SPSB_HOT", "SPSB_PRESSED" } },
    { "SPP_TOPMATCH", { NULL } },
    { "SPP_LOGOFFSPLITBUTTONDROPDOWN", { NULL } },
};
static const uxm_Part uxm_parts_MENUBAND[] = {
    { "MDP_NEWAPPBUTTON", { "MDS_NORMAL", "MDS_HOT", "MDS_PRESSED", "MDS_DISABLED", "MDS_CHECKED", "MDS_HOTCHECKED" } },
    { "MDP_SEPERATOR", { NULL } },
};
static const struct { const char *name; LPCWSTR wide; const uxm_Part *parts; size_t count; } uxm_classes[] = {
    UXMOTION_CLASS("AEROWIZARDSTYLE", AEROWIZARD),
    UXMOTION_CLASS("AEROWIZARD", AEROWIZARD),
    UXMOTION_CLASS("BUTTONSTYLE", BUTTON),
    UXMOTION_CLASS("BUTTON", BUTTON),
    UXMOTION_CLASS("COMBOBOXSTYLE", COMBOBOX),
    UXMOTION_CLASS("COMBOBOX", COMBOBOX),
    UXMOTION_CLASS("COMMUNICATIONSSTYLE", COMMUNICATIONS),
    UXMOTION_CLASS("COMMUNICATIONS", COMMUNICATIONS),
    UXMOTION_CLASS("CONTROLPANELSTYLE", CONTROLPANEL),
    UXMOTION_CLASS("CONTROLPANEL", CONTROLPANEL),
    UXMOTION_CLASS("DATEPICKERSTYLE", DATEPICKER),
    UXMOTION_CLASS("DATEPICKER", DATEPICKER),
    UXMOTION_CLASS("DRAGDROPSTYLE", DRAGDROP),
    UXMOTION_CLASS("DRAGDROP", DRAGDROP),
    UXMOTION_CLASS("EDITSTYLE", EDIT),
    UXMOTION_CLASS("EDIT", EDIT),
    UXMOTION_CLASS("EXPLORERBARSTYLE", EXPLORERBAR),
    UXMOTION_CLASS("EXPLORERBAR", EXPLORERBAR),
    UXMOTION_CLASS("FLYOUTSTYLE", FLYOUT),
    UXMOTION_CLASS("FLYOUT", FLYOUT),
    UXMOTION_CLASS("HEADERSTYLE", HEADER),
    UXMOTION_CLASS("HEADER", HEADER),
    UXMOTION_CLASS("LISTBOXSTYLE", LISTBOX),
    UXMOTION_CLASS("LISTBOX", LISTBOX),
    UXMOTION_CLASS("LISTVIEWSTYLE", LISTVIEW),
    UXMOTION_CLASS("LISTVIEW", LISTVIEW),
    UXMOTION_CLASS("MENUSTYLE", MENU),
    UXMOTION_CLASS("MENU", MENU),
    UXMOTION_CLASS("NAVIGATION", NAVIGATION),
    UXMOTION_CLASS("PROGRESSSTYLE", PROGRESS),
    UXMOTION_CLASS("PROGRESS", PROGRESS),
    UXMOTION_CLASS("REBARSTYLE", REBAR),
    UXMOTION_CLASS("REBAR", REBAR),
    UXMOTION_CLASS("SCROLLBARSTYLE", SCROLLBAR),
    UXMOTION_CLASS("SCROLLBAR", SCROLLBAR),
    UXMOTION_CLASS("SPINSTYLE", SPIN),
    UXMOTION_CLASS("SPIN", SPIN),
    UXMOTION_CLASS("STATUSSTYLE", STATUS),
    UXMOTION_CLASS("STATUS", STATUS),
    UXMOTION_CLASS("TABSTYLE", TAB),
    UXMOTION_CLASS("TAB", TAB),
    UXMOTION_CLASS("TASKDIALOGSTYLE", TASKDIALOG),
    UXMOTION_CLASS("TASKDIALOG", TASKDIALOG),
    UXMOTION_CLASS("TEXTSTYLE", TEXTSTYLE),
    UXMOTION_CLASS("TOOLBARSTYLE", TOOLBAR),
    UXMOTION_CLASS("TOOLBAR", TOOLBAR),
    UXMOTION_CLASS("TOOLTIPSTYLE", TOOLTIP),
    UXMOTION_CLASS("TOOLTIP", TOOLTIP),
    UXMOTION_CLASS("TRACKBARSTYLE", TRACKBAR),
    UXMOTION_CLASS("TRACKBAR", TRACKBAR),
    UXMOTION_CLASS("TREEVIEWSTYLE", TREEVIEW),
    UXMOTION_CLASS("TREEVIEW", TREEVIEW),
    UXMOTION_CLASS("USERTILE", USERTILE),
    UXMOTION_CLASS("TEXTSELECTIONGRIPPER", TEXTSELECTIONGRIPPER),
    UXMOTION_CLASS("WINDOWSTYLE", WINDOW),
    UXMOTION_CLASS("WINDOW", WINDOW),
    UXMOTION_CLASS("LINK", LINK),
    UXMOTION_CLASS("EMPTYMARKUP", EMPTYMARKUP),
    UXMOTION_CLASS("STATIC", STATIC),
    UXMOTION_CLASS("PAGE", PAGE),
    UXMOTION_CLASS("MONTHCAL", MONTHCAL),
    UXMOTION_CLASS("CLOCK", CLOCK),
    UXMOTION_CLASS("TRAYNOTIFY", TRAYNOTIFY),
    UXMOTION_CLASS("TASKBAR", TASKBAR),
    UXMOTION_CLASS("TASKBAND", TASKBAND),
    UXMOTION_CLASS("STARTPANEL", STARTPANEL),
    UXMOTION_CLASS("MENUBAND", MENUBAND),
    UXMOTION_CLASS("Explorer::ListView", LISTVIEW),
    UXMOTION_CLASS("Explorer::TreeView", TREEVIEW),
    UXMOTION_CLASS("Explorer::Header", HEADER),
};
/* UXMOTION_CATALOG_END */
#undef UXMOTION_CLASS

static inline int uxm_write_part(FILE *f, HTHEME theme, int id, const uxm_Part *part)
{
    int n = 0, found = 0;
    DWORD values[UXMOTION_SDK_STATES][UXMOTION_SDK_STATES];
    BOOL valid[UXMOTION_SDK_STATES][UXMOTION_SDK_STATES] = {0};

    /* Also query unnamed states. Some parts share state sets across uxm_classes. */
    for (int i = 0; i < UXMOTION_SDK_STATES; ++i) {
        if (part->states[i] && n <= i) n = i + 1;
        for (int j = 0; theme && j < UXMOTION_SDK_STATES; ++j) {
            HRESULT hr = GetThemeTransitionDuration(theme, id, i + 1, j + 1,
                                                   TMT_TRANSITIONDURATIONS, &values[i][j]);
            if (hr != S_OK) continue;
            valid[i][j] = TRUE;
            found++;
            if (n <= i) n = i + 1;
            if (n <= j) n = j + 1;
        }
    }
    fprintf(f, "        {\n          \"partId\": %d, \"part\": \"%s\",\n"
               "          \"states\": [", id, part->name);
    for (int i = 0; i < n; ++i) {
        if (i) fputs(", ", f);
        if (i < UXMOTION_SDK_STATES && part->states[i]) fprintf(f, "\"%s\"", part->states[i]);
        else fputs("null", f);
    }
    fputs("],\n          \"durationMs\": ", f);
    if (!found) {
        fputs("null\n        }", f);
        return 0;
    }
    fputc('[', f);
    for (int i = 0; i < n; ++i) {
        fputs(i ? ",\n            [" : "\n            [", f);
        for (int j = 0; j < n; ++j) {
            if (j) fputs(", ", f);
            if (valid[i][j]) fprintf(f, "%lu", values[i][j]);
            else fputs("null", f);
        }
        fputc(']', f);
    }
    fputs("\n          ]\n        }", f);
    return found;
}

UXMOTION_API HRESULT ux_export_transitions_json(FILE *f)
{
    if (!f) return E_INVALIDARG;
    int total = 0;
    HTHEME timing = OpenThemeData(NULL, VSCLASS_TIMINGFUNCTION);
    fputs("{\n  \"transitionTimingMap\": null,\n  \"timingFunctions\": ", f);
    uxm_write_timing_catalog(f, timing);
    if (timing) CloseThemeData(timing);
    fprintf(f, ",\n  \"firstStateId\": 1, \"maxStateIdQueried\": %d,\n"
               "  \"rows\": \"from\", \"columns\": \"to\",\n  \"controls\": [\n", UXMOTION_SDK_STATES);
    for (size_t k = 0; k < ARRAYSIZE(uxm_classes); ++k) {
        HTHEME h = OpenThemeData(NULL, uxm_classes[k].wide);
        if (k) fputs(",\n", f);
        fprintf(f, "    {\n      \"class\": \"%s\", \"opened\": %s,\n      \"parts\": [\n",
                uxm_classes[k].name, h ? "true" : "false");
        for (size_t p = 0; p < uxm_classes[k].count; ++p) {
            if (p) fputs(",\n", f);
            total += uxm_write_part(f, h, (int)p + 1, &uxm_classes[k].parts[p]);
        }
        if (h) CloseThemeData(h);
        fputs("\n      ]\n    }", f);
    }
    fprintf(f, "\n  ],\n  \"durationCount\": %d\n}\n", total);
    if (ferror(f)) return STG_E_WRITEFAULT;
    return total ? S_OK : HRESULT_FROM_WIN32(ERROR_NO_DATA);
}
#undef UXMOTION_SDK_STATES
#endif /* !UXMOTION_USE_STATIC */

#undef UXMOTION_API
#ifdef __cplusplus
}
#endif
