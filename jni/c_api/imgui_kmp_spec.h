/* Hand-written Emscripten glue: decodes the Kotlin spec encoding.
 *
 * Kotlin encodes ImPlotSpec/ImPlot3DSpec as [setFlag, value(s), ...] floats
 * (see encodeSpec/encodeSpec3d). The JNI bridge decodes that into the C struct
 * with decode_spec/decode_spec3d; the wasm shim needs the same translation
 * because it cannot hand a float array where a struct pointer is expected.
 * Keep these in sync with jni_bridge.cpp and the Kotlin encoders.
 */
#pragma once
#include <string.h>
#include "implot_c.h"
#include "implot3d_c.h"

static implot_spec imgui_kmp_decode_implot_spec(const float* data) {
    implot_spec spec;
    memset(&spec, 0, sizeof(spec));
    if (data == nullptr) return spec;
    int i = 0;
    if (data[i++] != 0.0f) { spec.line_color_set = 1; for (int j = 0; j < 4; j++) spec.line_color[j] = data[i++]; } else i += 4;
    if (data[i++] != 0.0f) { spec.line_weight_set = 1; spec.line_weight = data[i++]; } else i += 1;
    if (data[i++] != 0.0f) { spec.fill_color_set = 1; for (int j = 0; j < 4; j++) spec.fill_color[j] = data[i++]; } else i += 4;
    if (data[i++] != 0.0f) { spec.fill_alpha_set = 1; spec.fill_alpha = data[i++]; } else i += 1;
    if (data[i++] != 0.0f) { spec.marker_set = 1; spec.marker = (int)data[i++]; } else i += 1;
    if (data[i++] != 0.0f) { spec.marker_size_set = 1; spec.marker_size = data[i++]; } else i += 1;
    if (data[i++] != 0.0f) { spec.marker_line_color_set = 1; for (int j = 0; j < 4; j++) spec.marker_line_color[j] = data[i++]; } else i += 4;
    if (data[i++] != 0.0f) { spec.marker_fill_color_set = 1; for (int j = 0; j < 4; j++) spec.marker_fill_color[j] = data[i++]; } else i += 4;
    if (data[i++] != 0.0f) { spec.size_set = 1; spec.size = data[i++]; } else i += 1;
    if (data[i++] != 0.0f) { spec.offset_set = 1; spec.offset = (int)data[i++]; } else i += 1;
    if (data[i++] != 0.0f) { spec.stride_set = 1; spec.stride = (int)data[i++]; } else i += 1;
    if (data[i++] != 0.0f) { spec.flags_set = 1; spec.flags = (int)data[i++]; }
    return spec;
}

static implot3d_spec imgui_kmp_decode_implot3d_spec(const float* data) {
    implot3d_spec spec;
    memset(&spec, 0, sizeof(spec));
    if (data == nullptr) return spec;
    int i = 0;
    if (data[i++] != 0.0f) { spec.line_color_set = 1; for (int j = 0; j < 4; j++) spec.line_color[j] = data[i++]; } else i += 4;
    if (data[i++] != 0.0f) { spec.line_weight_set = 1; spec.line_weight = data[i++]; } else i += 1;
    if (data[i++] != 0.0f) { spec.fill_color_set = 1; for (int j = 0; j < 4; j++) spec.fill_color[j] = data[i++]; } else i += 4;
    if (data[i++] != 0.0f) { spec.fill_alpha_set = 1; spec.fill_alpha = data[i++]; } else i += 1;
    if (data[i++] != 0.0f) { spec.marker_set = 1; spec.marker = (int)data[i++]; } else i += 1;
    if (data[i++] != 0.0f) { spec.marker_size_set = 1; spec.marker_size = data[i++]; } else i += 1;
    if (data[i++] != 0.0f) { spec.marker_line_color_set = 1; for (int j = 0; j < 4; j++) spec.marker_line_color[j] = data[i++]; } else i += 4;
    if (data[i++] != 0.0f) { spec.marker_fill_color_set = 1; for (int j = 0; j < 4; j++) spec.marker_fill_color[j] = data[i++]; } else i += 4;
    if (data[i++] != 0.0f) { spec.offset_set = 1; spec.offset = (int)data[i++]; } else i += 1;
    if (data[i++] != 0.0f) { spec.stride_set = 1; spec.stride = (int)data[i++]; } else i += 1;
    if (data[i++] != 0.0f) { spec.flags_set = 1; spec.flags = (int)data[i++]; }
    return spec;
}
