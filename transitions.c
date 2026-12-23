#include "timing_json.h"
#include <vssym32.h>

#define CLASS(name, base) { name, L##name, parts_##base, ARRAYSIZE(parts_##base) }
#include "catalog.inc"

static int write_part(FILE *f, HTHEME theme, int id, const Part *part)
{
    int n = 0, found = 0;
    DWORD values[SDK_STATES][SDK_STATES];
    BOOL valid[SDK_STATES][SDK_STATES] = {0};

    /* Also query unnamed states. Some parts share state sets across classes. */
    for (int i = 0; i < SDK_STATES; ++i) {
        if (part->states[i] && n <= i) n = i + 1;
        for (int j = 0; theme && j < SDK_STATES; ++j) {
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
        if (i < SDK_STATES && part->states[i]) fprintf(f, "\"%s\"", part->states[i]);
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

HRESULT ux_export_transitions_json(FILE *f)
{
    if (!f) return E_INVALIDARG;
    int total = 0;
    HTHEME timing = OpenThemeData(NULL, VSCLASS_TIMINGFUNCTION);
    fputs("{\n  \"transitionTimingMap\": null,\n  \"timingFunctions\": ", f);
    ux_write_timing_catalog(f, timing);
    if (timing) CloseThemeData(timing);
    fprintf(f, ",\n  \"firstStateId\": 1, \"maxStateIdQueried\": %d,\n"
               "  \"rows\": \"from\", \"columns\": \"to\",\n  \"controls\": [\n", SDK_STATES);
    for (size_t k = 0; k < ARRAYSIZE(classes); ++k) {
        HTHEME h = OpenThemeData(NULL, classes[k].wide);
        if (k) fputs(",\n", f);
        fprintf(f, "    {\n      \"class\": \"%s\", \"opened\": %s,\n      \"parts\": [\n",
                classes[k].name, h ? "true" : "false");
        for (size_t p = 0; p < classes[k].count; ++p) {
            if (p) fputs(",\n", f);
            total += write_part(f, h, (int)p + 1, &classes[k].parts[p]);
        }
        if (h) CloseThemeData(h);
        fputs("\n      ]\n    }", f);
    }
    fprintf(f, "\n  ],\n  \"durationCount\": %d\n}\n", total);
    if (ferror(f)) return STG_E_WRITEFAULT;
    return total ? S_OK : HRESULT_FROM_WIN32(ERROR_NO_DATA);
}
