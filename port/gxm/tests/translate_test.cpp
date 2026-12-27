// Host test: run GLSL ES text (the utility shaders, and any file given on the command line) through vitaGL's GLSL -> Cg translator with the
// fixed semantic table the GXM back end uses, and print the Cg. Needs no Vita and no shacccg; checks that the translation succeeds and that the
// varyings land on the expected COLOR / TEXCOORD slots.
//   g++ -m32 -std=gnu++17 -I.. -I../shaderc translate_test.cpp ../shaderc/glsl_utils.c ../shaderc/preprocessor/*.cpp -o translate_test   (see run_translate_test.sh)
#include "shaderc/glsl_shim.h"
extern "C" {
#include "shaderc/glsl_utils.h"
}
#include <cstdarg>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

extern "C" {
void* vglMalloc(size_t n) { return malloc(n); }
void vgl_free(void* p) { free(p); }
void* vgl_realloc(void* p, size_t n) { return realloc(p, n); }
void vgl_log(const char* f, ...) { va_list a; va_start(a, f); vfprintf(stderr, f, a); va_end(a); }
void vglAddSemanticBinding(const GLchar* v, GLint i, GLenum t) {
    strncpy(glsl_custom_bindings[glsl_custom_bindings_num].name, v, 63);
    glsl_custom_bindings[glsl_custom_bindings_num].idx = i;
    glsl_custom_bindings[glsl_custom_bindings_num].type = t;
    glsl_custom_bindings[glsl_custom_bindings_num++].ref_idx = 0;
}
}

static std::string Translate(bool frag, const std::string& glsl) {
    shader s;
    memset(&s, 0, sizeof s);
    s.type = frag ? GL_FRAGMENT_SHADER : GL_VERTEX_SHADER;
    s.is_glsl = GL_TRUE;
    s.source = (char*)malloc(glsl.size() + 1);
    memcpy(s.source, glsl.c_str(), glsl.size() + 1);
    glsl_current_ref_idx = 0;
    glsl_translator_process(&s);
    std::string out = s.source;
    free(s.source);
    return out;
}

int main(int argc, char** argv) {
    glsl_sema_mode = VGL_MODE_GLOBAL;
    vglAddSemanticBinding("v_col0", 0, VGL_TYPE_COLOR);
    vglAddSemanticBinding("v_col1", 1, VGL_TYPE_COLOR);
    for (int i = 0; i < 8; ++i) { char n[16]; snprintf(n, sizeof n, "v_tex%d", i); vglAddSemanticBinding(n, i, VGL_TYPE_TEXCOORD); }
    int failures = 0;
    auto check = [&](const char* what, bool frag, const std::string& src, const char* mustContain) {
        std::string out;
        try { out = Translate(frag, src); } catch (...) { std::cout << "FAIL " << what << ": exception\n"; ++failures; return; }
        const bool ok = out.find(mustContain) != std::string::npos;
        std::cout << (ok ? "ok   " : "FAIL ") << what << "\n";
        if (!ok) { ++failures; std::cout << out << "\n"; }
        else if (argc > 1) std::cout << out << "\n";
    };
    // a vertex / fragment pair in the style of vgx_shadergen.cpp (attributes a_*, varyings v_*, uniform arrays u_*)
    const std::string vs =
        "attribute vec4 a_pos;\nattribute vec4 a_col0;\nattribute vec2 a_tex0;\nuniform mat4 u_proj;\nuniform vec4 u_mv[6];\nvarying vec4 v_col0;\nvarying vec2 v_tex0;\n"
        "void main() {\n  vec4 p = vec4(dot(u_mv[0], a_pos), dot(u_mv[1], a_pos), dot(u_mv[2], a_pos), 1.0);\n  gl_Position = u_proj * p;\n  v_col0 = a_col0;\n  v_tex0 = a_tex0;\n}\n";
    const std::string fs =
        "#ifdef GL_FRAGMENT_PRECISION_HIGH\nprecision highp float;\n#else\nprecision mediump float;\n#endif\nuniform sampler2D u_tex0;\nuniform vec4 u_tev[4];\nvarying vec4 v_col0;\nvarying vec2 v_tex0;\n"
        "void main() {\n  vec4 t = texture2D(u_tex0, v_tex0);\n  vec4 c = t * v_col0 * u_tev[0];\n  if (c.a < u_tev[1].x) discard;\n  gl_FragColor = c;\n}\n";
    check("vgx-style vertex shader", false, vs, "VOUT(vec2 v_tex0,0)");
    check("vgx-style fragment shader", true, fs, "CIN(vec4 v_col0, 0)");
    for (int i = 1; i < argc; ++i) {
        std::ifstream f(argv[i]);
        std::stringstream ss; ss << f.rdbuf();
        const bool frag = std::string(argv[i]).find(".fs") != std::string::npos || std::string(argv[i]).find("frag") != std::string::npos;
        check(argv[i], frag, ss.str(), "void main");
    }
    std::cout << (failures ? "FAILED\n" : "PASSED\n");
    return failures != 0;
}
