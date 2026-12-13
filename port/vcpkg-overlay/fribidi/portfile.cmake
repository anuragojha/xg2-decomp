# Nothing to build: with no static libfribidi from vcpkg, SDL's build finds the system's shared one and loads it at
# run time by name (libfribidi.so.0) when it is there.
set(VCPKG_POLICY_EMPTY_PACKAGE enabled)
