# raytracer

Legacy Windows C++ ray-tracing application using Direct3D 11 and HLSL. The source contains path-tracing, bidirectional path-tracing, irradiance, and light-tracing integrator implementations; the compile-time default is path tracing. Rendering uses worker threads in Release builds.

## Project layout

- `raytracer.sln`, `raytracer.vcxproj` — Visual Studio solution and project.
- `raytracer/` — C++ source and HLSL shaders.
- `raytracer/geometry/`, `raytracer/raytracing/` — geometry, acceleration structures, integrators, and BRDF implementations.

## Build

The project targets Visual Studio 2022's v143 C++ toolset and Windows 10 SDK. Open `raytracer.sln`, select a configuration such as `Release | x64`, and build.

Build and runtime behavior have not been verified. `raytracer/utility.h` currently hard-codes an absolute project directory; update it for a different checkout location before running.

## Scene assets and output

The default scene loads `statue.obj` from `raytracer/obj/` and writes `output.pfm` to the working directory. Sample OBJ/MTL models are kept locally and ignored by Git, so they are not included in this repository. To run the default scene, place a permitted `statue.obj` and its referenced material file under `raytracer/obj/`.

## Provenance and license

The HLSL helper headers retain their KIT source-reference comments; `wardbrdf.h` references Ward's BRDF notes. No project license file is included.
