rmdir /s /q buildw32
mkdir buildw32
cd buildw32
cmake .. -DCMAKE_GENERATOR_PLATFORM=Win32 -DVCPKG_ROOT=c:/home/dev/vcpkg -DVCPKG_TARGET_TRIPLET=x86-wxwidget-static-stl -DCMAKE_TOOLCHAIN_FILE=c:/home/dev/vcpkg/scripts/buildsystems/vcpkg.cmake
