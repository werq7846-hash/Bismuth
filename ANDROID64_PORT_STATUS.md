# Android64 Port Status

Last updated: 2026-12-28

## Target

- Geometry Dash: 2.2081
- Geode SDK: 5.11.2
- Android ABI: arm64-v8a
- Working branch: `android64-port`
- Development method: AI-assisted; see the disclosure in `README.md`.

## Implemented so far

- Added an Android64 build-validation workflow for the `arm64-v8a` target.
- Pinned the workflow's `actions/checkout` action to a commit SHA.
- Pinned Geode CLI v4.0.2 and verify the downloaded Linux archive against its SHA-256 digest before execution.
- Disabled build artifact publishing; the workflow does not upload `.geode` or `.so` files.
- Updated the mod manifest to Geode 5.11.2 and Geometry Dash 2.2081.
- Replaced Windows-specific GL headers with Geode's platform-neutral `CCGL.h`.
- Split the Windows WGL/OpenCL code from Android's EGL/GLES path.
- Pinned GLM, glslang, and OpenCL-Headers to immutable source commits in CMake.
- Added GLES 3.1 shader selection, buffer readback, and a single-command indirect-draw fallback.
- Added runtime capability checks so the custom renderer declines initialization when required GLES 3.1 features are absent.
- Validate the actual SSBO limits used by the renderer: 16 binding points, 14 compute-stage blocks, 5 vertex-stage blocks, and 14 combined blocks.
- Place the compute-to-draw memory barrier immediately after dispatch, before indirect commands and shader-storage output are consumed.
- Kept the renderer registered during initialization because game hooks can query `Renderer::get()` while setup is in progress. Failed initialization is cleaned up by the renderer destructor.
- Added graphics API, vendor, and renderer diagnostics.

## Important runtime blocker

Bismuth's custom renderer uses compute shaders and shader-storage buffers. The Android implementation currently requires an OpenGL ES 3.1 context.

The inspected Geometry Dash-oriented Cocos Android source requests an ES 2.0 context in
`Cocos2dxGLSurfaceView.initView()` by calling
`setEGLContextClientVersion(2)`:
https://github.com/altalk23/cocos2d-x-gd/blob/main/cocos2dx/platform/android/java/src/org/cocos2dx/lib/Cocos2dxGLSurfaceView.java#L76

That source is a public Cocos2d-x-for-Geometry-Dash code reference, not proof of the exact context created by every Geometry Dash 2.2081 build. The actual `GL_VERSION` string must be recorded from the target device.

If the running game context is ES 2.0, the current Android renderer cannot activate. It should fail its capability check and allow the vanilla rendering path to continue. This is not yet a feature-complete Android64 port. To make Bismuth's optimization usable in that environment, a separate GLES 2-compatible rendering backend would be required, or the target game would need to expose a verified ES 3.1 context.

## Verification status

- Source changes are committed to `android64-port`.
- Static source review has been performed.
- The workflow YAML was parsed locally.
- The current workflow covers Android64 only; it does not currently run a Windows regression job.
- The CLI archive digest matches the SHA-256 digest published in the Geode CLI release metadata.
- No successful Android64 build is claimed.
- The GitHub Actions API currently reports no workflow runs for this branch.
- No actual Geometry Dash device runtime test is claimed.
- No `.geode` binary is published or uploaded by this workflow.

## Next validation steps

1. Run the Android64 workflow from GitHub Actions or allow the next branch push to trigger it.
2. Fix any compiler or linker errors reported by the first Android64 build.
3. Record `glGetString(GL_VERSION)`, vendor, and renderer from Geometry Dash 2.2081 on the target Android64 device.
4. Confirm that a failed capability check leaves the vanilla rendering path intact.
5. Only after context compatibility is demonstrated, continue with in-game rendering validation or implement a GLES 2 fallback backend.

## License restriction

This fork uses AI assistance. The upstream license explicitly prohibits distribution of binaries modified using AI and prohibits using the project to facilitate Geometry Dash level generation or modification using generative AI. Do not publish or upload AI-modified binaries.
