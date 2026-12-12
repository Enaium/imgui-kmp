# imgui-kmp — contributor notes

User-facing documentation (platform support, Gradle coordinates, quick start, API overview) lives in [README.md](README.md). This file covers the build, the vendored sources and the cross-platform binding layers.

## Repository layout

The bindings wrap the C++ code from the `includes/` submodules through a C API, a JNI bridge (JVM/Android) and Kotlin/Native cinterop (all native targets).

The Dear ImGui, ImPlot, ImPlot3D, imgui-node-editor, ImGuiFileDialog, ImGuiColorTextEdit, imgui_markdown and imgui_club sources are git submodules under `includes/`:

```bash
git submodule update --init --recursive
```

- `jni/c_api/` — the C API consumed by both the JNI bridge and the cinterop bindings.
- `jni/` — CMake build of the static library (`libimgui.a`) and the JNI bridge, plus the per-OS/arch JVM JNI artifact projects. On Android the JNI library is linked with 16 KB page alignment for Android 15+ devices.
- `imgui-kmp/wasm/` — the Emscripten build: `gen_wasm_shim.py` (C shim + export list from `jni/c_api/*.h`), `gen_wasm_bridge.py` (Kotlin/Wasm `external` bridge from the JNI declarations) and `imgui_kmp_glue.js` (instantiates the module and publishes its exports). emsdk is located via `EMSDK`, the `wasm.emsdk` Gradle property or `~/emsdk`; configure/build/link tasks are skipped when it is missing, and `assembleWasmAssets` fails with an explanatory message.
- `imgui-kmp/` — the multiplatform module: `cn.enaium.imgui` for ImGui, `cn.enaium.imgui.extensions.implot` for ImPlot, `...extensions.implot3d` for ImPlot3D, `...extensions.nodeeditor` for imgui-node-editor, `...extensions.filedialog` for ImGuiFileDialog, `...extensions.colortextedit` for ImGuiColorTextEdit (TextEditor + TrieAutoComplete + Notifications + event hooks), `...extensions.markdown` for imgui_markdown and `...extensions.memoryeditor` / `...extensions.mcc` / `...extensions.threadedrendering` for imgui_club, plus the SDL backends under `cn.enaium.imgui.backends.sdl`.
- `examples/` — the shared demo UI (`examples/common`) and the SDL renderer (`examples/sdl_renderer`), SDL GPU (`examples/sdl_gpu`), docking (`examples/docking`), image (`examples/image`), node editor (`examples/node_editor`), imgui_club (`examples/club`), ImPlot3D (`examples/implot3d`), file dialog (`examples/filedialog`), text editor (`examples/colortextedit`) and Markdown (`examples/markdown`) demos, shared across JVM, desktop native and Android native targets. The Android APKs get their `org.libsdl.app.SDLActivity` glue from sdl-kmp's `sdl-kmp-android` AAR (1.0.11+). The examples consume `:imgui-kmp` as a project dependency, so they always build against the local source.
- `patches/` — fixes applied on top of the pinned submodule commits, see below.

## Submodule patches

The vendored submodules carry fixes that upstream has not released yet. `applySubmodulePatches` (dependent on every native/JNI/wasm build task) applies `patches/*.patch`, is idempotent (checks with `git apply --check` first, supports `--reverse`) and leaves the submodule working trees dirty after a build.

- `patches/imgui-node-editor.patch` — imgui 1.93 compatibility: guards `imgui_extra_math.inl`'s `operator*(float, ImVec2)` behind `IMGUI_VERSION_NUM < 19268` (imgui now defines the same operator itself and node-editor's header forces `IMGUI_DEFINE_MATH_OPERATORS` on, so the TU otherwise fails with a redefinition error) and switches `PathStroke`/`AddRect` calls to the swapped argument order from 1.92.76. Upstream master is pinned at `021aa0e` and still needs it.
- `patches/ImGuiFileDialog.patch` — iOS: detects `TARGET_OS_IPHONE` and excludes the `std::system("mkdir -p ...")` branch, which iOS forbids.

When bumping a submodule commit, re-check whether the patch still applies (`git apply --check`) and whether upstream fixed the issue; drop the patch and its entry in `build.gradle.kts` when it is no longer needed.

## Build, test and publish

```bash
./gradlew :imgui-kmp:jvmTest          # JVM tests (uses the host JNI artifact)
./gradlew :imgui-kmp:macosArm64Test   # native tests
./gradlew :imgui-kmp:buildAndroidJniLibs  # all four Android ABI .so files (16 KB page aligned)
./gradlew :imgui-kmp:assembleWasmAssets   # imgui_wasm.js/.wasm + the JS glue (needs EMSDK)
./gradlew :examples:sdl_renderer:wasmJsBrowserDevelopmentRun  # ImGui + ImPlot in the browser
./gradlew :imgui-kmp:publishToMavenLocal # publish everything to Maven Local
```

## Running the examples

```bash
# JVM (SDL renderer)
SDL_VIDEO_DRIVER=dummy ./gradlew :examples:sdl_renderer:jvmRun --args="--frames 120"

# JVM (SDL GPU, needs a real display)
./gradlew :examples:sdl_gpu:jvmRun --args="--frames 120"

# JVM (docking layout)
SDL_VIDEO_DRIVER=dummy ./gradlew :examples:docking:jvmRun --args="--frames 120"

# JVM (image textures; GPU window needs a real display)
./gradlew :examples:image:jvmRun --args="--frames 120"

# Native macOS (headless; build the release binary first — see the note below)
./gradlew :examples:sdl_renderer:linkReleaseExecutableMacosArm64
SDL_VIDEO_DRIVER=dummy IMGUI_KMP_FRAMES=120 ./examples/sdl_renderer/build/bin/macosArm64/releaseExecutable/sdl_renderer.kexe

# JVM (node editor)
SDL_VIDEO_DRIVER=dummy ./gradlew :examples:node_editor:jvmRun --args="--frames 120"

# JVM (imgui_club: memory editor + multi-context compositor)
SDL_VIDEO_DRIVER=dummy ./gradlew :examples:club:jvmRun --args="--frames 120"

# JVM (implot3d / filedialog / colortextedit / markdown)
SDL_VIDEO_DRIVER=dummy ./gradlew :examples:implot3d:jvmRun --args="--frames 120"
SDL_VIDEO_DRIVER=dummy ./gradlew :examples:filedialog:jvmRun --args="--frames 120"
SDL_VIDEO_DRIVER=dummy ./gradlew :examples:colortextedit:jvmRun --args="--frames 120"
SDL_VIDEO_DRIVER=dummy ./gradlew :examples:markdown:jvmRun --args="--frames 120"
```

Kotlin/Native emits both a `debugExecutable` and a `releaseExecutable`. Debug binaries are compiled without optimizations (managed frames, safepoints, un-elided boxing and type checks), which costs an order of magnitude on UI-heavy frames: the `sdl_renderer` demo measures ~4 ms/frame as a release binary and ~90 ms/frame as a debug one on an M5. Use the release binary for anything frame-rate related; keep the debug one for stack traces.

## Keeping the binding layers in sync

A new native function is added in four places, in this order:

1. `jni/c_api/imgui_c.h` + `imgui_c.cc` — the C API (`extern "C"`, opaque struct pointers, out-parameters instead of by-value structs).
2. JNI: `jni/jni_bridge.cpp` export, `imgui-kmp/src/jniMain/kotlin/cn/enaium/imgui/Jni.kt` `expect` declaration and the `Jni.jvm.kt` `external` actual.
3. Kotlin common API (`imgui-kmp/src/commonMain/...`) with its `jniMain` and `nativeMain` actuals; text is UTF-8 `ByteArray` encoded/decoded at the C boundary.
4. Kotlin/Wasm: `gen_wasm_bridge.py` derives the `external` declarations and `gen_wasm_shim.py` the by-value-return wrappers from the JNI declarations, so running both generators after step 2 keeps wasm in sync (by-value `ImVec2`/`ImVec4` returns become `(out-float, out-float, ...)` shims).
