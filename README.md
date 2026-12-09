# Custom-Ecs

An ECS written from scratch in C++20, as a learning project.
Requires MSYS2 UCRT64 with CMake, MingGW g++, and vcpkg.
Currently just the build skeleton - CMake, vcpkg, one test passed

## Build
```
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-mingw-dynamic
cmake --build build
```

## Test
```
ctest --test-dir build
```