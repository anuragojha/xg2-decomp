# Nothing to build: with no static libasound from vcpkg, SDL's build finds the system's shared one and loads it at
# run time by name (libasound.so.2), as SDL's own releases do.
set(VCPKG_POLICY_EMPTY_PACKAGE enabled)
