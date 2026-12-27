// Host tool: keys.dump (MHSHTXT1, from mkkeys.py) -> GXM shader source, one file per key, exactly what the console's compiler would be given.
//   <out>/<gxmhash>.<v|f>.glsl   the vgx text the GXM back end hashes ("#version 100\n" dropped)
//   <out>/<gxmhash>.<v|f>.cg     that text after vitaGL's GLSL->Cg rewriter with the back end's fixed semantic table (gxm_shader.cpp SetupTranslator) = libshacccg's input
//   <out>/manifest.tsv           gxmhash, stage, bytes, translate ok/FAIL
// Run on the host before the console run: a text the translator rejects would fail on the console too (and cost a 0.3 - 1.4 s compile each time it is asked for).
// gxmhash = vgx::gxm::ShaderHash (XXH64, seed 'MP5G' + stage + cache version << 8): the key of the pack and the card cache. Keep ShaderHash below in step with gxm_shader.cpp.
// Build/run: shaderpack/mkshaders.sh
#include "gxm_internal.h"      // kCacheVersion (host_stub headers)
#include "shaderc/glsl_shim.h"
extern "C" {
#include "shaderc/glsl_utils.h"
}
#define XXH_INLINE_ALL
#include "xxhash.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

extern "C" {
void* vglMalloc(size_t n) { return malloc(n); }
void vgl_free(void* p) { free(p); }
void* vgl_realloc(void* p, size_t n) { return realloc(p, n); }
void vgl_log(const char* f, ...) { va_list a; va_start(a, f); fprintf(stderr, "[glsl] "); vfprintf(stderr, f, a); va_end(a); }
void vglAddSemanticBinding(const GLchar* v, GLint i, GLenum t) {
    if (glsl_custom_bindings_num >= MAX_CUSTOM_BINDINGS) return;
    strncpy(glsl_custom_bindings[glsl_custom_bindings_num].name, v, 63);
    glsl_custom_bindings[glsl_custom_bindings_num].name[63] = 0;
    glsl_custom_bindings[glsl_custom_bindings_num].idx = i;
    glsl_custom_bindings[glsl_custom_bindings_num].type = t;
    glsl_custom_bindings[glsl_custom_bindings_num++].ref_idx = 0;
}
}
static uint64_t ShaderHash(bool fragment, const char* text, size_t len) {
    return XXH64(text, len, 0x4D503547ull + (fragment ? 1 : 0) + (static_cast<uint64_t>(vgx::gxm::kCacheVersion) << 8));
}
static void SetupTranslator() {     // = gxm_shader.cpp SetupTranslator
    glsl_sema_mode = VGL_MODE_GLOBAL;
    glsl_precision_low = GL_FALSE;
    glsl_custom_bindings_num = 0;
    vglAddSemanticBinding("v_col0", 0, VGL_TYPE_COLOR);
    vglAddSemanticBinding("v_col1", 1, VGL_TYPE_COLOR);
    char n[16];
    for (int i = 0; i < 8; ++i) { snprintf(n, sizeof n, "v_tex%d", i); vglAddSemanticBinding(n, i, VGL_TYPE_TEXCOORD); }
    vglAddSemanticBinding("v_fog", 8, VGL_TYPE_TEXCOORD);
    vglAddSemanticBinding("v_fogc", 8, VGL_TYPE_TEXCOORD);
    for (int i = 0; i < 8; ++i) { snprintf(n, sizeof n, "v_fogt%d", i); vglAddSemanticBinding(n, 8, VGL_TYPE_TEXCOORD); }
}
static bool Translate(bool frag, const std::string& glsl, std::string& out) {
    shader s;
    memset(&s, 0, sizeof s);
    s.type = frag ? GL_FRAGMENT_SHADER : GL_VERTEX_SHADER;
    s.is_glsl = GL_TRUE;
    s.source = static_cast<char*>(malloc(glsl.size() + 1));
    memcpy(s.source, glsl.c_str(), glsl.size() + 1);
    glsl_current_ref_idx = 0;
    try { glsl_translator_process(&s); } catch (...) { free(s.source); return false; }
    out = s.source ? s.source : "";
    free(s.source);
    return !out.empty();
}
int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "usage: dump2cg keys.dump OUTDIR\n"); return 64; }
    FILE* f = fopen(argv[1], "rb");
    if (!f) { perror(argv[1]); return 1; }
    char head[24];
    if (fread(head, 1, 24, f) != 24 || memcmp(head, "MHSHTXT1", 8)) { fprintf(stderr, "not a MHSHTXT1 file\n"); return 2; }
    std::string dir = argv[2];
    FILE* man = fopen((dir + "/manifest.tsv").c_str(), "w");
    if (!man) { perror("manifest"); return 1; }
    SetupTranslator();
    unsigned nv = 0, nf = 0, bad = 0;
    for (;;) {
        uint32_t h[2];
        if (fread(h, 4, 2, f) != 2) break;
        std::string t(h[1], '\0');
        if (h[1] && fread(&t[0], 1, h[1], f) != h[1]) break;
        if (h[1] & 3u) fseek(f, 4 - (h[1] & 3u), SEEK_CUR);
        if (h[0] != 1 && h[0] != 2) continue;
        const bool frag = h[0] == 2;
        static const char kV[] = "#version 100\n";
        if (t.compare(0, sizeof kV - 1, kV) == 0) t.erase(0, sizeof kV - 1);
        char name[48];
        snprintf(name, sizeof name, "%016llx.%c", static_cast<unsigned long long>(ShaderHash(frag, t.data(), t.size())), frag ? 'f' : 'v');
        std::string cg;
        const bool ok = Translate(frag, t, cg);
        (frag ? nf : nv)++;
        if (!ok) ++bad;
        FILE* o = fopen((dir + "/" + name + ".glsl").c_str(), "wb"); fwrite(t.data(), 1, t.size(), o); fclose(o);
        if (ok) { o = fopen((dir + "/" + name + ".cg").c_str(), "wb"); fwrite(cg.data(), 1, cg.size(), o); fclose(o); }
        fprintf(man, "%.16s\t%c\t%lu\t%s\n", name, frag ? 'F' : 'V', (unsigned long) t.size(), ok ? "ok" : "FAIL");
    }
    fclose(man);
    printf("%u vertex + %u fragment texts -> %s ; translator failures: %u\n", nv, nf, argv[2], bad);
    return bad ? 3 : 0;
}
