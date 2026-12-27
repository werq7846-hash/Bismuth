#define GLAD_API_CALL
#include "gl.hpp"

#if defined(__ANDROID__)
#include <EGL/egl.h>
// GLES 3.1 core functions are linked by libGLESv3; resolve them directly.
// Only extension entry points below are fetched through eglGetProcAddress.
#undef glDispatchCompute
#undef glGetProgramResourceIndex
#undef glShaderStorageBlockBinding
#endif

struct CastableFuncPtr {
    void* ptr;

    template <typename T>
    operator T() {
        return (T)ptr;
    }
};

static bool loaded = false;

inline void* glGetProcAddressRaw(const char* name) {
#if defined(_WIN32)
    return (void*)wglGetProcAddress(name);
#elif defined(__ANDROID__)
    return (void*)eglGetProcAddress(name);
#else
    (void)name;
    return nullptr;
#endif
}

inline CastableFuncPtr glGetProcAddress(const char* name) {
    return (CastableFuncPtr)glGetProcAddressRaw(name);
}

bool hasLoadedNewerOpenGLFunctions() {
    return loaded;
}

void loadNewerOpenGLFunctions() {
#if defined(__ANDROID__)
    glad_glMultiDrawElementsIndirect = glGetProcAddress("glMultiDrawElementsIndirect");
    glad_glMultiDrawArraysIndirect = glGetProcAddress("glMultiDrawArraysIndirect");
    glad_glDispatchCompute = &::glDispatchCompute;
    glad_glSpecializeShader = glGetProcAddress("glSpecializeShader");
    glad_glGetProgramResourceIndex = &::glGetProgramResourceIndex;
    glad_glShaderStorageBlockBinding = &::glShaderStorageBlockBinding;
#else
    glMultiDrawElementsIndirect = glGetProcAddress("glMultiDrawElementsIndirect");
    glMultiDrawArraysIndirect = glGetProcAddress("glMultiDrawArraysIndirect");
    glDispatchCompute = glGetProcAddress("glDispatchCompute");
    glSpecializeShader = glGetProcAddress("glSpecializeShader");
    glGetProgramResourceIndex = glGetProcAddress("glGetProgramResourceIndex");
    glShaderStorageBlockBinding = glGetProcAddress("glShaderStorageBlockBinding");
#endif
    loaded = true;
}

static int storedVAO;

void storeVAO() {
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &storedVAO);
}

void restoreVAO() {
    glBindVertexArray(storedVAO);
}