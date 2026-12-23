#include <uxmotion.h>

int export_animations(void)
{
    FILE *file;
    if (fopen_s(&file, "header-animations.json", "wb")) return 1;
    HRESULT hr = ux_export_json(file);
    return fclose(file) != 0 || FAILED(hr);
}
