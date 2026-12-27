#include "common.hpp"
#include "Geode/cocos/CCDirector.h"
#include "renderer/Buffer.hpp"
#include <fstream>

using namespace geode::prelude;

std::chrono::steady_clock::time_point modStartTime;

$on_mod(Loaded) {
    modStartTime = std::chrono::high_resolution_clock::now();
}

std::string byteSizeToString(usize size) {
    std::string unit = "B";
    double dsize = size;
    if (dsize > 1024.0) { dsize /= 1024.0; unit = "KiB"; }
    if (dsize > 1024.0) { dsize /= 1024.0; unit = "MiB"; }
    if (dsize > 1024.0) { dsize /= 1024.0; unit = "GiB"; }
    return fmt::format("{:.3f}{}", dsize, unit);
}

bool isOpenGLAtLeastVersion(u32 major, u32 minor) {
    const auto* versionText = reinterpret_cast<const char*>(glGetString(GL_VERSION));
    if (!versionText)
        return false;

    std::string version(versionText);
    if (version.starts_with("OpenGL ES")) {
        const auto prefixEnd = version.find_first_of("0123456789");
        if (prefixEnd == std::string::npos)
            return false;
        version.erase(0, prefixEnd);
    }

    const auto end = version.find_first_not_of("0123456789.");
    if (end != std::string::npos)
        version.resize(end);

    if (version.find('.') == std::string::npos)
        version += ".0";

    auto parsed = VersionInfo::parse(version);
    if (!parsed)
        return false;

    return VersionInfo(major, minor, 0) <= parsed.unwrap();
}

using ProcGlObjectLabel = void(*)(GLenum, GLuint, GLsizei, const char*);

ProcGlObjectLabel glObjectLabelProc = nullptr;

void glObjectLabel(GLenum id, GLuint name, GLsizei length, const char* label) {
    #ifdef GEODE_WINDOWS
    if (!glObjectLabelProc)
        glObjectLabelProc = (ProcGlObjectLabel)wglGetProcAddress("glObjectLabel");
    if (glObjectLabelProc)
        glObjectLabelProc(id, name, length, label);
    #endif
}

static float fullscreenQuad[] = {
    -1.0, -1.0,
    -1.0,  1.0,
     1.0,  1.0,
    -1.0, -1.0,
     1.0,  1.0,
     1.0, -1.0
};

u32 fullscreenQuadVAO = 0;
UPtr<Buffer> fullscreenQuadVBO = nullptr;

void drawFullscreenQuad() {
    if (!fullscreenQuadVAO) {
        if (!fullscreenQuadVBO)
            fullscreenQuadVBO = Buffer::createStaticDraw("Fullscreen quad buffer", fullscreenQuad, sizeof(fullscreenQuad));

        glGenVertexArrays(1, &fullscreenQuadVAO);
        glBindVertexArray(fullscreenQuadVAO);
        fullscreenQuadVBO->bindAs(GL_ARRAY_BUFFER);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2, (void*)0);
        glEnableVertexAttribArray(0);
    }

    glBindVertexArray(fullscreenQuadVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

#include <Geode/modify/CCDirector.hpp>
class $modify(CommonCCDirector, CCDirector) {
    void purgeDirector() {
        if (fullscreenQuadVAO)
            glDeleteVertexArrays(1, &fullscreenQuadVAO);
        
        fullscreenQuadVAO = 0;
        fullscreenQuadVBO = nullptr;

        CCDirector::purgeDirector();
    }
};

std::optional<std::string> readResourceFile(const fs::path& path) {
    std::ifstream t((Mod::get()->getResourcesDir() / path).string());
    if (!t.is_open())
        return std::nullopt;

    t.seekg(0, std::ios::end);
    size_t size = t.tellg();
    std::string buffer(size, ' ');
    t.seekg(0);
    t.read(buffer.data(), size);
    t.close();

    return buffer;
}
