#include "uxmotion.h"
#include <errno.h>
#include <stdlib.h>

static int number(const wchar_t *s)
{
    wchar_t *end;
    errno = 0;
    long n = wcstol(s, &end, 10);
    return errno || end == s || *end || n < 0 ? -1 : (int)n;
}

/* Keep any existing export intact if reading the theme or writing fails. */
static HRESULT save_json(const wchar_t *path, HRESULT (*write_json)(FILE *))
{
    size_t capacity = wcslen(path) + 32;
    wchar_t *tmp = calloc(capacity, sizeof(*tmp));
    if (!tmp) return E_OUTOFMEMORY;
    swprintf_s(tmp, capacity, L"%ls.%lu.tmp", path, GetCurrentProcessId());
    FILE *file;
    HRESULT hr;
    if (_wfopen_s(&file, tmp, L"wbx")) {
        _wperror(tmp);
        hr = STG_E_CANTSAVE;
    } else {
        hr = write_json(file);
        if (fclose(file)) hr = STG_E_WRITEFAULT;
        if (SUCCEEDED(hr) && !MoveFileExW(tmp, path, MOVEFILE_REPLACE_EXISTING))
            hr = HRESULT_FROM_WIN32(GetLastError());
        if (FAILED(hr)) DeleteFileW(tmp);
    }
    free(tmp);
    return hr;
}

int wmain(int argc, wchar_t **argv)
{
    DWORD ms;
    HRESULT hr;
    if (argc == 6 && !wcscmp(argv[1], L"--transition")) {
        hr = ux_transition(argv[2], number(argv[3]), number(argv[4]), number(argv[5]), &ms);
        if (SUCCEEDED(hr)) {
            printf("{\"durationMs\": %lu}\n", ms);
            return 0;
        }
    } else if ((argc == 2 || argc == 3) && !wcscmp(argv[1], L"--transitions")) {
        hr = save_json(argc == 3 ? argv[2] : L"transitions.json", ux_export_transitions_json);
        if (SUCCEEDED(hr)) return 0;
    } else if (argc <= 2 && (argc == 1 || wcsncmp(argv[1], L"--", 2))) {
        const wchar_t *path = argc == 2 ? argv[1] : L"animations.json";
        hr = save_json(path, ux_export_json);
        if (argc == 1 && SUCCEEDED(hr))
            hr = save_json(L"transitions.json", ux_export_transitions_json);
        if (SUCCEEDED(hr)) return 0;
    } else {
        fprintf(stderr, "uxdump [output.json]\nuxdump --transitions [output.json]\nuxdump --transition CLASS PART FROM TO\n");
        return 2;
    }
    fprintf(stderr, "UxThemeMotion failed: 0x%08lX\n", (DWORD)hr);
    return 1;
}
