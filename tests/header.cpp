#include <vector>
#include <uxmotion.h>
#include <uxmotion.h>

extern "C" int export_animations(void);

int main()
{
    if (export_animations()) return 1;
    FILE *file;
    if (fopen_s(&file, "header-transitions.json", "wb")) return 1;
    HRESULT hr = ux_export_transitions_json(file);
    return fclose(file) != 0 || FAILED(hr);
}
