#include "timing_json.h"
#include <vssym32.h>
#include <locale.h>
#include <math.h>

typedef struct {
    int story, target;
    const char *name;
} Entry;

#define ENTRY(s,t) { TAS_##s, TA_##s##_##t, "TA_" #s "_" #t }
static const Entry entries[] = {
    ENTRY(EXPAND, AFFECTED),
    ENTRY(EXPAND, REVEALED),
    ENTRY(COLLAPSE, HIDDEN),
    ENTRY(COLLAPSE, AFFECTED),
    ENTRY(REPOSITION, TARGET),
    ENTRY(FADEIN, SHOWN),
    ENTRY(FADEOUT, HIDDEN),
    ENTRY(ADDTOGRID, ADDED),
    ENTRY(ADDTOGRID, AFFECTED),
    ENTRY(ADDTOGRID, ROWOUT),
    ENTRY(ADDTOGRID, ROWIN),
    ENTRY(DELETEFROMGRID, DELETED),
    ENTRY(DELETEFROMGRID, REMAINING),
    ENTRY(DELETEFROMGRID, ROWOUT),
    ENTRY(DELETEFROMGRID, ROWIN),
    ENTRY(ADDTOLIST, ADDED),
    ENTRY(ADDTOLIST, AFFECTED),
    ENTRY(DELETEFROMLIST, DELETED),
    ENTRY(DELETEFROMLIST, REMAINING),
    ENTRY(ADDTOSEARCHGRID, ADDED),
    ENTRY(ADDTOSEARCHGRID, AFFECTED),
    ENTRY(ADDTOSEARCHGRID, ROWOUT),
    ENTRY(ADDTOSEARCHGRID, ROWIN),
    ENTRY(DELETEFROMSEARCHGRID, DELETED),
    ENTRY(DELETEFROMSEARCHGRID, REMAINING),
    ENTRY(DELETEFROMSEARCHGRID, ROWOUT),
    ENTRY(DELETEFROMSEARCHGRID, ROWIN),
    ENTRY(ADDTOSEARCHLIST, ADDED),
    ENTRY(ADDTOSEARCHLIST, AFFECTED),
    ENTRY(DELETEFROMSEARCHLIST, DELETED),
    ENTRY(DELETEFROMSEARCHLIST, REMAINING),
    ENTRY(SHOWEDGEUI, TARGET),
    ENTRY(HIDEEDGEUI, TARGET),
    ENTRY(SHOWPANEL, TARGET),
    ENTRY(HIDEPANEL, TARGET),
    ENTRY(SHOWPOPUP, TARGET),
    ENTRY(HIDEPOPUP, TARGET),
    ENTRY(POINTERDOWN, TARGET),
    ENTRY(POINTERUP, TARGET),
    ENTRY(DRAGSOURCESTART, DRAGSOURCE),
    ENTRY(DRAGSOURCESTART, AFFECTED),
    ENTRY(DRAGSOURCEEND, DRAGSOURCE),
    ENTRY(DRAGSOURCEEND, AFFECTED),
    ENTRY(TRANSITIONCONTENT, INCOMING),
    ENTRY(TRANSITIONCONTENT, OUTGOING),
    ENTRY(REVEAL, BACKGROUND),
    ENTRY(REVEAL, CONTENT),
    ENTRY(REVEAL, OUTLINE),
    ENTRY(REVEAL, TAPPED),
    ENTRY(HIDE, BACKGROUND),
    ENTRY(HIDE, CONTENT),
    ENTRY(HIDE, OUTLINE),
    ENTRY(HIDE, TAPPED),
    ENTRY(DRAGBETWEENENTER, AFFECTED),
    ENTRY(DRAGBETWEENLEAVE, AFFECTED),
    ENTRY(SWIPESELECT, SELECTED),
    ENTRY(SWIPESELECT, SELECTION),
    ENTRY(SWIPEDESELECT, DESELECTED),
    ENTRY(SWIPEDESELECT, SELECTION),
    ENTRY(SWIPEREVEAL, TARGET),
    ENTRY(ENTERPAGE, TARGET),
    ENTRY(TRANSITIONPAGE, INCOMING),
    ENTRY(TRANSITIONPAGE, OUTGOING),
    ENTRY(CROSSFADE, INCOMING),
    ENTRY(CROSSFADE, OUTGOING),
    ENTRY(PEEK, TARGET),
    ENTRY(UPDATEBADGE, INCOMING),
    ENTRY(UPDATEBADGE, OUTGOING),
};

static const char *const curves[] = {
    NULL, "LINEAR", "EASEIN", "EASEOUT", "FASTIN", "EXPONENTIAL", "FASTINFORTYSEVENPERCENT"
};

HRESULT ux_transition(LPCWSTR cls, int part, int from, int to, DWORD *ms)
{
    if (!cls || !ms || part < 0 || from < 0 || to < 0) return E_INVALIDARG;
    HTHEME h = OpenThemeData(NULL, cls);
    if (!h) return E_HANDLE;
    HRESULT hr = GetThemeTransitionDuration(h, part, from, to, TMT_TRANSITIONDURATIONS, ms);
    CloseThemeData(h);
    return hr;
}

HRESULT ux_curve(HTHEME h, int id, TA_CUBIC_BEZIER *out)
{
    if (!out || !h) return E_INVALIDARG;
    DWORD size = 0;
    HRESULT hr = GetThemeTimingFunction(h, id, &out->header, sizeof(*out), &size);
    if (FAILED(hr)) return hr;
    if (size < sizeof(*out) || out->header.eTimingFunctionType != TTFT_CUBIC_BEZIER)
        return E_NOTIMPL;
    return S_OK;
}

HRESULT ux_transform(HTHEME h, int s, int t, DWORD i, UXTransform *out)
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

static HRESULT property(HTHEME h, Entry e, TA_PROPERTY key, void *value)
{
    DWORD size = 0;
    HRESULT hr = GetThemeAnimationProperty(h, e.story, e.target, key, value, 4, &size);
    if (FAILED(hr)) return hr;
    return size == 4 ? S_OK : E_UNEXPECTED;
}

typedef struct {
    FILE *file;
    _locale_t locale;
} Writer;

static void real(Writer w, float value)
{
    if (isfinite(value)) _fprintf_l(w.file, "%.9g", w.locale, (double)value);
    else fputs("null", w.file);
}

static void vector(Writer w, const float *v, int count)
{
    fputc('[', w.file);
    for (int i = 0; i < count; ++i) {
        if (i) fputs(", ", w.file);
        real(w, v[i]);
    }
    fputc(']', w.file);
}

static int write_curve(Writer w, HTHEME h, int id)
{
    TA_CUBIC_BEZIER b;
    if (FAILED(ux_curve(h, id, &b))) {
        fputs("null", w.file);
        return 0;
    }
    float points[] = { b.rX0, b.rY0, b.rX1, b.rY1 };
    vector(w, points, 4);
    return 1;
}

static void write_transform(Writer w, HTHEME timing, const UXTransform *v)
{
    static const char *const types[] = {"translate2d", "scale2d", "opacity", "clip"};
    FILE *f = w.file;
    TA_TRANSFORM a = v->header;
    fprintf(f, "        {\n          \"type\": \"%s\", \"flags\": %u,\n"
               "          \"startMs\": %lu, \"durationMs\": %lu,\n"
               "          \"timingId\": %lu, \"cubicBezier\": ",
            types[a.eTransformType], (unsigned)a.eFlags, a.dwStartTime,
            a.dwDurationTime, a.dwTimingFunctionId);
    write_curve(w, timing, (int)a.dwTimingFunctionId);
    fprintf(f, ",\n          \"userSuppliesTarget\": %s, \"target\": ",
            a.eFlags & TATF_TARGETVALUES_USER ? "true" : "false");
    int initial = a.eFlags & TATF_HASINITIALVALUES;
    const char *key = ", \"initial\": ";
    if (a.eTransformType == TATT_OPACITY) {
        real(w, v->opacity.rOpacity);
        if (initial) {
            fputs(key, f);
            real(w, v->opacity.rInitialOpacity);
        }
    } else if (a.eTransformType == TATT_CLIP) {
        TA_TRANSFORM_CLIP c = v->clip;
        float end[] = { c.rLeft, c.rTop, c.rRight, c.rBottom };
        vector(w, end, 4);
        if (initial) {
            float start[] = { c.rInitialLeft, c.rInitialTop, c.rInitialRight, c.rInitialBottom };
            fputs(key, f);
            vector(w, start, 4);
        }
    } else {
        TA_TRANSFORM_2D p = v->xy;
        float end[] = { p.rX, p.rY };
        vector(w, end, 2);
        if (initial) {
            float start[] = { p.rInitialX, p.rInitialY };
            fputs(key, f);
            vector(w, start, 2);
        }
        if (a.eFlags & TATF_HASORIGINVALUES) {
            float origin[] = { p.rOriginX, p.rOriginY };
            fputs(", \"origin\": ", f);
            vector(w, origin, 2);
        }
    }
    fputs("\n        }", f);
}

static int write_entry(Writer w, HTHEME h, HTHEME timing, Entry e)
{
    FILE *f = w.file;
    DWORD count, flags, delay, cap;
    LONG z;
    float factor;
    fprintf(f, "    {\n      \"storyboardId\": %d, \"targetId\": %d, \"name\": \"%s\",\n",
            e.story, e.target, e.name);
    HRESULT hr = property(h, e, TAP_TRANSFORMCOUNT, &count);
    if (FAILED(hr)) {
        fprintf(f, "      \"error\": \"0x%08lX\"\n    }", (DWORD)hr);
        return 0;
    }
    if (SUCCEEDED(property(h, e, TAP_FLAGS, &flags)))
        fprintf(f, "      \"flags\": %lu,\n", flags);
    if (SUCCEEDED(property(h, e, TAP_ZORDER, &z)))
        fprintf(f, "      \"zOrder\": %ld,\n", z);
    if (SUCCEEDED(property(h, e, TAP_STAGGERDELAY, &delay)))
        fprintf(f, "      \"staggerDelayMs\": %lu,\n", delay);
    if (SUCCEEDED(property(h, e, TAP_STAGGERDELAYCAP, &cap)))
        fprintf(f, "      \"staggerDelayCapMs\": %lu,\n", cap);
    if (SUCCEEDED(property(h, e, TAP_STAGGERDELAYFACTOR, &factor))) {
        fputs("      \"staggerDelayFactor\": ", f);
        real(w, factor);
        fputs(",\n", f);
    }
    fputs("      \"transforms\": [", f);
    int read = 0;
    for (DWORD i = 0; i < count; ++i) {
        UXTransform v = {0};
        fputs(i ? ",\n" : "\n", f);
        hr = ux_transform(h, e.story, e.target, i, &v);
        if (FAILED(hr)) fprintf(f, "        {\"error\": \"0x%08lX\"}", (DWORD)hr);
        else {
            write_transform(w, timing, &v);
            read++;
        }
    }
    fputs("\n      ]\n    }", f);
    return read;
}

int ux_write_timing_catalog(FILE *file, HTHEME timing)
{
    Writer w = { file, _create_locale(LC_NUMERIC, "C") };
    int count = 0;
    fputc('[', file);
    /* IDs are sparse. The 16-bit scan range is a discovery limit, not an API limit. */
    for (int id = 1; timing && w.locale && id <= 65535; ++id) {
        TA_CUBIC_BEZIER b;
        if (ux_curve(timing, id, &b) != S_OK) continue;
        fprintf(file, "%s\n    {\"id\": %d, \"name\": ", count ? "," : "", id);
        if (id <= TATF_FASTINFORTYSEVENPERCENT) fprintf(file, "\"%s\"", curves[id]);
        else fputs("null", file);
        fputs(", \"cubicBezier\": ", file);
        float points[] = { b.rX0, b.rY0, b.rX1, b.rY1 };
        vector(w, points, 4);
        fputc('}', file);
        count++;
    }
    if (w.locale) _free_locale(w.locale);
    fputs("\n  ]", file);
    return count;
}

HRESULT ux_export_json(FILE *f)
{
    if (!f) return E_INVALIDARG;
    HTHEME h = OpenThemeData(NULL, VSCLASS_ANIMATIONS);
    HTHEME timing = OpenThemeData(NULL, VSCLASS_TIMINGFUNCTION);
    Writer w = { f, _create_locale(LC_NUMERIC, "C") };
    HRESULT hr = E_HANDLE;
    if (!w.locale) hr = E_OUTOFMEMORY;
    else if (h && timing) {
        int points = 0, transforms = 0;
        fputs("{\n  \"timingFunctions\": ", f);
        points = ux_write_timing_catalog(f, timing);
        fputs(",\n  \"animations\": [\n", f);
        for (size_t i = 0; i < ARRAYSIZE(entries); ++i) {
            if (i) fputs(",\n", f);
            transforms += write_entry(w, h, timing, entries[i]);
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
