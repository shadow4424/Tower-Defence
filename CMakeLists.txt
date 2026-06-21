cmake_minimum_required(VERSION 3.20)
project(TowerDefence CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# ── raylib ────────────────────────────────────────────────────────────────────
FetchContent_Declare(raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG        5.0
  GIT_SHALLOW    TRUE
)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)

# ── nlohmann/json ─────────────────────────────────────────────────────────────
FetchContent_Declare(nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG        v3.11.3
  GIT_SHALLOW    TRUE
)
set(JSON_BuildTests OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(nlohmann_json)

# ── GoogleTest ────────────────────────────────────────────────────────────────
FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.14.0
  GIT_SHALLOW    TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# ── td_core (pure logic, no raylib) ──────────────────────────────────────────
file(GLOB_RECURSE CORE_SOURCES "src/core/*.cpp")
add_library(td_core STATIC ${CORE_SOURCES})
target_include_directories(td_core PUBLIC include)
target_link_libraries(td_core PUBLIC nlohmann_json::nlohmann_json)

# ── td (executable, adds raylib) ─────────────────────────────────────────────
file(GLOB_RECURSE APP_SOURCES "src/app/*.cpp")
add_executable(td src/main.cpp ${APP_SOURCES})
target_include_directories(td PRIVATE include)
target_link_libraries(td PRIVATE td_core raylib)

# Copy assets next to the binary
add_custom_command(TARGET td POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/assets"
    "$<TARGET_FILE_DIR:td>/assets"
)

# ── td_tests ──────────────────────────────────────────────────────────────────
file(GLOB_RECURSE TEST_SOURCES "tests/*.cpp")
add_executable(td_tests ${TEST_SOURCES})
target_include_directories(td_tests PRIVATE include)
target_link_libraries(td_tests PRIVATE td_core GTest::gtest_main)

enable_testing()
include(GoogleTest)
gtest_discover_tests(td_tests)
