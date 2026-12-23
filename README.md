# UxThemeMotion

Windows 桌面 C11 单头文件库，也提供可选静态库，读取当前用户主题的动画参数。依赖 Windows SDK 和 UxTheme.lib。需要支持主题动画 API 的 Windows 8 或更新系统及可用的视觉主题。开发和验证环境为 VS 2026、x64、SDK 10.0.28000.0。

## 直接使用单头文件

下载 [uxmotion.h](https://github.com/Sanlorng/UxThemeMotion/releases/download/snapshot/uxmotion.h) 或复制仓库根目录的同名文件。默认以 static inline 实现全部接口，可在多个 C 或 C++ 源文件中直接包含。无需编译本项目、运行目录生成脚本或链接 uxmotion.lib。MSVC 自动链接 Windows SDK 的 UxTheme.lib。

```c
#include "uxmotion.h"

int main(void)
{
    DWORD ms;
    HRESULT hr = ux_transition(L"BUTTON", 1, 1, 2, &ms);
    if (FAILED(hr)) return 1;
    printf("%lu ms\n", ms);
    return 0;
}
```

将示例保存为 example.c，在 Visual Studio 开发者命令提示符中运行 `cl /std:c11 example.c`。CMake 项目可通过 `add_subdirectory(UxThemeMotion)` 和 `target_link_libraries(your_target PRIVATE uxmotion_header_only)` 使用此模式。每个使用导出功能的编译单元可能各自包含一份控件数据表，若需共享可选择静态库。

## 构建命令行工具和静态库

Visual Studio 中直接打开本目录，或在带 CMake 的开发者 PowerShell 中运行

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\uxdump.exe
.\build\Release\uxdump.exe --transition BUTTON 1 1 2
```

仓库不附带 JSON 样本。无参数运行时会根据本机主题在当前目录生成 animations.json 和 transitions.json。成功时替换同名文件。第二条查询向标准输出写入普通按钮从 normal 到 hot 的 durationMs，参数依次为类名、部件 ID、起始状态 ID 和结束状态 ID，取值见 vsstyle.h。退出码 0 表示成功，1 表示读取或写入失败，2 表示命令格式错误。

## 静态库与曲线查询示例

CMake 使用 add_subdirectory(UxThemeMotion) 和 target_link_libraries(your_target PRIVATE uxmotion)。该目标会传递 UXMOTION_USE_STATIC 宏。手工链接时请在包含 uxmotion.h 前定义 UXMOTION_USE_STATIC，加入 uxmotion.lib、UxTheme.lib，并使用与库匹配的 MSVC 运行库。

```c
#include "uxmotion.h"

HRESULT read_fade_in(UXTransform *transform, TA_CUBIC_BEZIER *curve)
{
    HTHEME a = OpenThemeData(NULL, VSCLASS_ANIMATIONS);
    HTHEME t = OpenThemeData(NULL, VSCLASS_TIMINGFUNCTION);
    HRESULT hr = E_HANDLE;
    if (a && t) {
        hr = ux_transform(a, TAS_FADEIN, TA_FADEIN_SHOWN, 0, transform);
        if (SUCCEEDED(hr))
            hr = ux_curve(t, (int)transform->header.dwTimingFunctionId, curve);
    }
    if (a) CloseThemeData(a);
    if (t) CloseThemeData(t);
    return hr;
}
```

ux_export_json(FILE *) 自行打开并关闭主题，输出流由调用方关闭。ux_transition 查询单个状态切换的毫秒数。所有接口返回 HRESULT。变换索引从 0 开始，读取联合体之前请检查 header.eTransformType。

## 如何解读文件

- 两个文件的 timingFunctions 都列出当前主题 TIMINGFUNCTION 类中查询成功的曲线，扫描 ID 1 至 65535。vsanimation.h 只对前 6 个 ID 提供名称，其他名称写为 null。cubicBezier 按 [x0, y0, x1, y1] 排列，可用于 CSS cubic-bezier。单精度值保留 9 位有效数字。
- animations 覆盖 SDK 定义的 36 个故事板、68 个目标组合。列表由 uxmotion.c 中的 entries 定义，不探测私有 ID。时间单位为毫秒。flags 分别对应 TA_PROPERTY_FLAG、TA_TRANSFORM_FLAG。错峰参数在 TAPF_HASSTAGGER 置位时生效。
- transforms 按系统索引排列。target、initial、origin 分别为目标值、初值、原点。后两项仅在对应标志有效时出现。平移和缩放用 [x,y]，透明度用标量，裁剪用 [left,top,right,bottom]。userSuppliesTarget 为 true 时，target 仅记录 API 原值，实际值由应用提供。
- 缺失的可选属性省略，无法读取的曲线和非有限数写为 null，无法读取的目标或变换保留 error 字段和 HRESULT。部分缺失时仍可导出，完全没有曲线或变换时命令失败。系统主题可能随版本和用户设置改变。

## Microsoft Learn

- [GetThemeAnimationProperty](https://learn.microsoft.com/en-us/windows/win32/api/uxtheme/nf-uxtheme-getthemeanimationproperty) 读取属性和变换数量
- [GetThemeAnimationTransform](https://learn.microsoft.com/en-us/windows/win32/api/uxtheme/nf-uxtheme-getthemeanimationtransform) 读取变换
- [GetThemeTimingFunction](https://learn.microsoft.com/en-us/windows/win32/api/uxtheme/nf-uxtheme-getthemetimingfunction) 读取曲线
- [GetThemeTransitionDuration](https://learn.microsoft.com/en-us/windows/win32/api/uxtheme/nf-uxtheme-getthemetransitionduration) 查询控件状态切换时长
- [UxTheme.h](https://learn.microsoft.com/en-us/windows/win32/api/uxtheme/) 还列出 BeginBufferedAnimation、EndBufferedAnimation、BufferedPaintRenderAnimation 和 BufferedPaintStopAllAnimations，负责缓冲动画绘制与控制，本库只做读取。

## 批量导出控件过渡时长

无参数运行 uxdump.exe 会分别生成 animations.json 和 transitions.json。只给一个文件路径时仍只导出动画。单独更新控件过渡时长可运行

```powershell
.\build\Release\uxdump.exe --transitions
.\build\Release\uxdump.exe --transitions .\custom.json
```

C 接口为 ux_export_transitions_json(FILE *stream)。在 controls 中按 class 查找控件，再在 parts 中按 partId 或 part 查找部件。states 按状态 ID 从 1 开始排列。durationMs[fromId - 1][toId - 1] 是从行状态到列状态的毫秒数，两个方向可能不同。例如 BUTTON 的 BP_PUSHBUTTON 从 PBS_NORMAL 到 PBS_PRESSED 对应 durationMs[0][2]。

- 0 表示 API 成功返回零毫秒。null 单元格表示该方向未取得时长。整个矩阵为 null 表示该部件没有成功返回的时长。opened 为 false 表示主题类无法打开。状态名为 null 时可按下标加一取得 ID。
- durationCount 统计所有成功读取的单元格，包含对角线与零值。主题可能为多个部件返回相同的继承值。矩阵表示 API 查询结果，部分状态组合可能不会在实际交互中出现。
- uxmotion.h 内嵌的控件目录来自 Windows SDK 10.0.28000.0 的 vsstyle.h 与 vssym32.h，含 41 个基础类、26 个 STYLE 别名及 3 个 Explorer 子类。每个已打开的部件查询 1 至 20 的全部有序状态对，20 是这份 SDK 中最大的状态枚举值。保留具名状态和成功返回的状态范围。未列入目录的应用自定义和私有主题类不在批量范围内。
- 可用 .\catalog.ps1 -Um 'Windows SDK 的 um 目录路径' 重建目录，然后重新编译。CTest 验证输出可解析、矩阵维度、有效值总数及按钮双向查询。

### 曲线与状态过渡的关系

transitions.json 中的 transitionTimingMap 为 null，表示没有获得从控件状态对到曲线 ID 的映射。timingFunctions 是独立的主题曲线目录，不表示控件一定使用这些曲线。不要用时长、状态 ID 或数组下标推断对应关系。曲线 ID 可能不连续，也可能有多条曲线控制点相同。animations.json 中的变换则按系统返回的 dwTimingFunctionId 引用曲线。

## 下载 Windows x64 构建

在 [GitHub Actions](https://github.com/Sanlorng/UxThemeMotion/actions/workflows/windows.yml) 打开一次成功的运行，下载 Artifacts 下的 UxThemeMotion-windows-x64。解压后包含 uxdump.exe、uxmotion.lib、uxmotion.h 和 README.md。在解压目录运行 `.\uxdump.exe` 即可按当前用户的 Windows 主题生成两个 JSON 文件。

每次推送 main、提交 PR 或手动运行工作流时，CI 会构建 x64 Release。二进制包与主题数据分开上传。导出测试通过后，另一个 UxThemeMotion-theme-* 压缩包提供 animations-<系统标识>.json 和 transitions-<系统标识>.json。系统标识取自运行器的 Windows 产品名、显示版本（如有）及完整版本号（含 UBR 修订号）。托管运行器使用 Windows Server，其主题数据仅代表该环境。导出失败时不上传 JSON。

## Snapshot 预发布

[固定预发布页](https://github.com/Sanlorng/UxThemeMotion/releases/tag/snapshot) 显示提交 SHA、CI 链接、主题数据对应的 Windows 版本和附件 SHA-256。main 最新提交通过构建和测试后，CI 会移动 snapshot 标签并更新同一页面。PR 和其他分支的构建不会修改预发布。

- [独立头文件 uxmotion.h](https://github.com/Sanlorng/UxThemeMotion/releases/download/snapshot/uxmotion.h)
- [Windows x64 工具、静态库和头文件](https://github.com/Sanlorng/UxThemeMotion/releases/download/snapshot/UxThemeMotion-windows-x64.zip)
- [带系统版本的主题 JSON](https://github.com/Sanlorng/UxThemeMotion/releases/download/snapshot/UxThemeMotion-theme.zip)
