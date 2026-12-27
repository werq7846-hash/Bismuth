# Android64 Port Status

Last updated: 2026-12-28

## Target

- Geometry Dash: 2.2081
- Geode SDK: 5.11.2
- Android ABI: arm64-v8a
- Working branch: `android64-port`
- Development method: AI-assisted; see the disclosure in `README.md`.

## Implemented so far

- Added Android64 to the build workflow alongside the Windows regression target.
- Switched platform-specific GL includes to Geode's generic `CCGL.h`.
- Split Windows WGL/OpenCL code from the Android EGL/GLES path.
- Added GLES 3.1 shader version selection, buffer readback, and single-command indirect draw fallback.
- Added runtime capability checks so the custom renderer declines to initialize when required GLES 3.1 features are absent.
- Prevented failed renderer instances from clearing an already active renderer.
- Added explicit standard-library headers for `std::filesystem`, `std::optional`, and resource-file I/O.
- Skip renderer capability probing entirely when the Bismuth enabled setting is off.
- Pinned the workflow's direct checkout and Geode build action references.
- Disabled artifact combining/upload in the workflow. AI-modified binaries must not be distributed under this project's license.

## Important runtime blocker

Bismuth's custom renderer uses compute shaders, shader-storage buffers, and indirect drawing. The Android implementation currently requires an OpenGL ES 3.1 context.

The inspected Geometry Dash-oriented Cocos Android source requests an ES 2.0 context in
`Cocos2dxGLSurfaceView.initView()` by calling
`setEGLContextClientVersion(2)`:
https://github.com/altalk23/cocos2d-x-gd/blob/main/cocos2dx/platform/android/java/src/org/cocos2dx/lib/Cocos2dxGLSurfaceView.java#L76

That source is a public Cocos2d-x-for-Geometry-Dash code reference, not proof of the exact context created by every Geometry Dash 2.2081 build. The actual `GL_VERSION` string must be recorded from the target device.

If the running game context is ES 2.0, the current Android renderer cannot activate. It should fail its capability check and allow the vanilla rendering path to continue. This is not yet a feature-complete Android64 port. To make Bismuth's optimization usable in that environment, a separate GLES 2-compatible rendering backend would be required, or the target game would need to expose a verified GLES 3.1 context.

## Verification status

- Source changes are committed to `android64-port`.
- Static source review has been performed.
- No successful Android64 or Windows build is claimed.
- No actual Geometry Dash device runtime test is claimed.
- No GitHub Actions run result is currently available for the branch; the repository API currently returns no runs for `android64-port`.
- No `.geode` binary is published or uploaded by this workflow.

## Next validation steps

1. In the repository's Actions tab, enable Actions if needed and manually run `Build Geode Mod` on `android64-port` (the workflow already declares `workflow_dispatch`).
2. Record `glGetString(GL_VERSION)`, vendor, and renderer from Geometry Dash 2.2081 on the target Android64 device.
3. Confirm that a failed capability check leaves the vanilla rendering path intact.
4. Only after context compatibility is demonstrated, continue with in-game rendering validation or implement the GLES 2 fallback backend.

## License restriction

This fork uses AI assistance. The upstream license explicitly prohibits distribution of binaries modified using AI and prohibits using the project to facilitate Geometry Dash level generation or modification using generative AI. Do not publish or upload AI-modified binaries.
