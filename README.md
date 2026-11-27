# raytracer

Legacy Windows C++ ray-tracing application using Direct3D 11 and HLSL. The source contains path-tracing, bidirectional path-tracing, irradiance, and light-tracing integrator implementations; the compile-time default is path tracing. Rendering uses worker threads in Release builds.

## Project layout

- `raytracer.sln`, `raytracer.vcxproj` — Visual Studio solution and project.
- `raytracer/` — C++ source and HLSL shaders.
- `raytracer/geometry/`, `raytracer/raytracing/` — geometry, acceleration structures, integrators, and BRDF implementations.
