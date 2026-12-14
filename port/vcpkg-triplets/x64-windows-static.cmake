# vcpkg's own x64-windows-static triplet, plus: SDL3 is compiled with its source file names starting at its
# own folder, so the program does not carry the build folder's full path (it held the builder's Windows user
# name, issue #4). Used with --overlay-triplets=port\vcpkg-triplets (port/build.bat's first-time steps).
set(VCPKG_TARGET_ARCHITECTURE x64)
set(VCPKG_CRT_LINKAGE static)
set(VCPKG_LIBRARY_LINKAGE static)
set(VCPKG_PROVIDED_FORTRAN ON)

if(PORT STREQUAL "sdl3")
    get_filename_component(XG2_VCPKG_BUILDTREES "${CMAKE_CURRENT_LIST_DIR}/../vcpkg/buildtrees" ABSOLUTE)
    file(TO_NATIVE_PATH "${XG2_VCPKG_BUILDTREES}" XG2_VCPKG_BUILDTREES)
    set(VCPKG_C_FLAGS "/d1trimfile:${XG2_VCPKG_BUILDTREES}")
    set(VCPKG_CXX_FLAGS "/d1trimfile:${XG2_VCPKG_BUILDTREES}")
endif()
