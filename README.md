# custom-ecs

An ECS written from scratch in C++20, as a learning project.

Windows build uses MSYS2 UCRT64, MinGW g++, and vcpkg. macOS build uses Homebrew's googletest.

Registry creates entities and stores a Position component per entity, which can be found by entity ID.

## Windows
```
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-mingw-dynamic
cmake --build build
```

## macOS
```
brew install cmake googletest
cmake -S . -B build -DCMAKE_PREFIX_PATH=/opt/homebrew
cmake --build build
```
 

## Test
```
ctest --test-dir build
```