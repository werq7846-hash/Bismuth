# Bismuth
Rendering optimization mod with the goal of fully
rewriting the rendering side of Geometry Dash
for maximum performance.

Currently experimental

You can try the latest builds from the discord server: https://discord.gg/MDbQt3w8HC

<img src="logo.png" alt="Bismuth logo" width="100"/>

## AI-assisted development disclosure

The Android64 porting work in this fork is AI-assisted.
OpenAI ChatGPT (GPT-6) has been used for repository inspection,
platform-compatibility analysis, and porting planning.
Any AI-generated or AI-modified source changes will be reviewed
before they are treated as accepted project changes.

This disclosure does not change the license terms below and does
not grant permission to distribute AI-modified binaries.

## Android64 port status

The Android64 work is experimental and is not yet a verified runtime port.
The port currently requires an OpenGL ES 3.1 context for its compute-shader
and shader-storage-buffer renderer. The Geometry Dash-oriented Android
Cocos source currently available for inspection requests an ES 2.0 context
with `setEGLContextClientVersion(2)`
([source](https://github.com/altalk23/cocos2d-x-gd/blob/main/cocos2dx/platform/android/java/src/org/cocos2dx/lib/Cocos2dxGLSurfaceView.java#L76)).
The exact context exposed by the target Geometry Dash 2.2081 runtime still
requires on-device verification. If it is ES 2.0, the optimized renderer
will decline initialization; a GLES 2.0-compatible renderer or a verified
ES 3.1 context is required for functional Android optimization.

No successful Android build or in-game runtime test is claimed at this stage.
The CI workflow is configured for build validation only and does not upload
AI-modified binaries.

## License

Bismuth - Optimization mod for Geometry Dash

Copyright (C) 2026 IliasHDZ

If the program has been modified using AI, you CANNOT DISTRIBUTE
a binary of the modified program.

This project also CANNOT BE USED UNDER ANY CIRCUMSTANCES TO
FACILITATE OR ADVANCE GEOMETRY DASH LEVEL GENERATION OR
MODIFICATION USING GENERATIVE AI.

Except for the above clauses, the GPL v3 license applies:

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
