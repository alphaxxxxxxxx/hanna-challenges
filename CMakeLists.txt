cmake_minimum_required(VERSION 3.22)
project(HannaChallenge VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# NOTE:
# This is a source skeleton only. A real Quest mod must be generated/configured
# against the matching Quest modding template and its version-specific dependencies.
# Do not attempt to package this target as a loadable Beat Saber mod yet.

add_library(HannaChallenge SHARED
    src/main.cpp
)

target_include_directories(HannaChallenge PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

set_target_properties(HannaChallenge PROPERTIES
    OUTPUT_NAME "HannaChallenge"
)
