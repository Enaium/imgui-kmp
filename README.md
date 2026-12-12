# imgui-kmp

[![License](https://img.shields.io/github/license/Enaium/imgui-kmp)](https://github.com/Enaium/imgui-kmp/blob/main/LICENSE)
[![GitHub Actions](https://img.shields.io/github/actions/workflow/status/Enaium/imgui-kmp/test.yml?label=test)](https://github.com/Enaium/imgui-kmp/actions/workflows/test.yml)
[![GitHub Repo stars](https://img.shields.io/github/stars/Enaium/imgui-kmp?style=social)](https://github.com/Enaium/imgui-kmp)

Kotlin Multiplatform bindings for [Dear ImGui](https://github.com/ocornut/imgui) and the ecosystem around it: [ImPlot](https://github.com/epezent/implot), [ImPlot3D](https://github.com/brenocq/implot3d), [imgui-node-editor](https://github.com/thedmd/imgui-node-editor), [ImGuiFileDialog](https://github.com/aiekick/ImGuiFileDialog), [ImGuiColorTextEdit](https://github.com/goossens/ImGuiColorTextEdit) (TextEditor + extras + event hooks), [imgui_markdown](https://github.com/enkisoftware/imgui_markdown), the [imgui_club](https://github.com/ocornut/imgui_club) extensions (memory editor, multi-context compositor, threaded rendering) and SDL3 platform/renderer backends.

## Supported Platforms

| Platform       | Targets                                                     | Mechanism                                  |
| -------------- | ----------------------------------------------------------- | ------------------------------------------ |
| **JVM**        | Linux x86_64/aarch64, macOS arm64/x86_64, Windows x86_64     | JNI (per-OS/arch JAR resource, auto-extracted by `NativeLoader`) |
| **Android**    | arm64-v8a, armeabi-v7a, x86, x86_64 (JVM API)                | JNI (`.so` bundled in the AAR's `jniLibs`) |
| **Android native** | arm64-v8a, armeabi-v7a, x86_64, x86 (Kotlin/Native API)  | cinterop (static library, NDK cross-compiled) |
| **iOS**        | arm64, x64, simulatorArm64                                   | Kotlin/Native cinterop (static library)    |
| **macOS**      | arm64, x86_64                                                | Kotlin/Native cinterop (static library)    |
| **Linux**      | x86_64, aarch64                                                       | Kotlin/Native cinterop (static library)    |
| **Windows**    | mingwX64                                                     | Kotlin/Native cinterop (static library)    |
| **tvOS**       | arm64, simulatorArm64                                        | Kotlin/Native cinterop (static library)    |
| **watchOS**    | arm64, simulatorArm64, deviceArm64                           | Kotlin/Native cinterop (static library)    |
| **WebAssembly**| `wasmJs` (browsers)                                          | Emscripten module (`imgui_wasm.wasm`) imported by Kotlin/Wasm |

Android has **two independent APIs**: the JVM API (an AAR with per-ABI JNI `.so` files, loaded via `System.loadLibrary`) and the Kotlin/Native API (`androidNative*` targets, linked as a static library into your `libmain.so`). Use the JVM API from an Android app written in Kotlin/JVM; use the native API when your Android app is Kotlin/Native (e.g. via [sdl-kmp](https://github.com/Enaium/sdl-kmp)'s `libmain.so`), since a JVM `.so` and a native `libmain.so` cannot be loaded side by side.

## Gradle Dependency

**Kotlin Multiplatform / Android / native:**

```kotlin
implementation("cn.enaium.imgui:imgui-kmp:1.0.19-fixed.1.93.1")
```

**JVM:** the right native binary is resolved automatically — the `imgui-kmp-jvm` artifact pulls in the matching `:jni-jvm-*` sibling on the classpath:

- `imgui-kmp-jni-jvm-linux-x86_64`
- `imgui-kmp-jni-jvm-linux-aarch64`
- `imgui-kmp-jni-jvm-darwin-x86_64`
- `imgui-kmp-jni-jvm-darwin-aarch64`
- `imgui-kmp-jni-jvm-windows-x86_64`

`NativeLoader` detects `os.name`/`os.arch` at runtime, extracts the matching binary from the classpath to a temp directory, and `System.load`s it. No `java.library.path` setup is required for downstream JVM consumers. On Android the `.so` is loaded from the AAR's `jniLibs` via `System.loadLibrary`.

## Quick Start

```kotlin
import cn.enaium.imgui.ImGui
import cn.enaium.imgui.ImVec2
import cn.enaium.imgui.extensions.implot.ImPlot

fun main() {
    // 1. Create the imgui context and set up the IO
    val context = ImGui.createContext()
    val io = ImGui.getIO()
    io.displaySize = ImVec2(1280f, 800f)   // set from your window every frame
    io.deltaTime = 1f / 60f

    // 2. ImPlot needs an explicit context bound to the imgui context
    ImPlot.setImGuiContext(context)
    val plotContext = ImPlot.createContext()

    // 3. One frame: build the UI, then render the draw data with your backend
    ImGui.newFrame()
    if (ImGui.begin("Hello")) {
        ImGui.text("Hello, imgui-kmp!")
        if (ImPlot.beginPlot("Sine")) {
            ImPlot.setupFinish()
            val xs = FloatArray(100) { it.toFloat() }
            val ys = FloatArray(100) { kotlin.math.sin(it / 10.0).toFloat() }
            ImPlot.plotLine("sin", xs, ys)
            ImPlot.endPlot()
        }
    }
    ImGui.end()
    ImGui.render()

    // 4. ImGui.getDrawData() -> draw the meshes with your renderer
    val drawData = ImGui.getDrawData()

    ImPlot.destroyContext(plotContext)
    ImGui.destroyContext(context)
}
```

### Examples

The draw data is plain vertex/index buffers (20 bytes per vertex: pos, uv, color), so it can be fed into any renderer. The `examples/` directory holds runnable demos written in Kotlin on top of [sdl-kmp](https://github.com/Enaium/sdl-kmp):

- `common` — shared demo UI (`DemoUi`), the SDL platform backend and the reusable `SdlRendererApp` frame loop.
- `sdl_renderer` — SDL renderer backend using `SDL_RenderGeometry`.
- `sdl_gpu` — SDL3 GPU backend with the precompiled SPIR-V/MSL shaders from Dear ImGui.
- `docking` — IDE-style dockable layout: `DockSpace` host, `DockBuilder` tree, Layout menu.
- `image` — `ImTextureID` textures: procedural gradient, sdl-image-kmp GPU triangle and PNG.
- `node_editor` — blueprints-style node graph: typed pins, link creation/deletion, context menus.
- `club` — `MemoryEditor` hex editor and `MultiContextCompositor` with cross-context drag & drop.
- `implot3d` — 3D line/scatter/surface/mesh plots, box scale & rotation, markers, NaN handling.
- `filedialog` — open/save/directory dialogs with filter collections and per-extension styles.
- `colortextedit` — syntax-highlighted editor with find/replace, markers, completion and event hooks.
- `markdown` — Markdown rendered into a window: headings, lists, code, clickable links.

## API Overview

The binding mirrors the C++ API closely. Widgets take mutable arrays for out-parameters (like `BooleanArray` for `checkbox`), matching the pointer semantics of Dear ImGui:

```kotlin
val value = FloatArray(1) { 0.5f }
if (ImGui.sliderFloat("value", value, 0f, 1f)) { /* value[0] changed */ }

val checked = BooleanArray(1) { true }
ImGui.checkbox("checked", checked)

val current = IntArray(1)
ImGui.combo("fruit", current, arrayOf("Apple", "Banana", "Cherry"))

val text = ImGui.inputText("name", "hello")  // returns the buffer content
```

Style colors and flags are exposed as constants:

```kotlin
ImGui.pushStyleColor(ImGuiCol.BUTTON, ImVec4(0.4f, 0.2f, 0.6f, 1f))
ImGui.popStyleColor()

ImGui.begin("window", flags = ImGuiWindowFlags.NO_SAVED_SETTINGS)
```

Plot items accept an `ImPlotSpec` for per-item styling:

```kotlin
ImPlot.plotScatter("points", xs, ys, ImPlotSpec(marker = ImPlotMarker.CIRCLE, markerSize = 4f))
ImPlot.plotBars("bars", values, barSize = 0.6)
ImPlot.plotHistogram("distribution", values)
ImPlot.pushColormap(ImPlotColormap.PLASMA)
```

The complete demo UI (menu bar, tabs, tables, popups, plots, the built-in `showDemoWindow` / `ImPlot.showDemoWindow`) lives in `examples/common/src/commonMain/kotlin/cn/enaium/imgui/example/common/DemoUi.kt`.

## License

MIT, see [LICENSE](LICENSE). All bundled libraries (Dear ImGui, ImPlot, imgui-node-editor, ImGuiFileDialog, imgui_club) are MIT-licensed as well.
