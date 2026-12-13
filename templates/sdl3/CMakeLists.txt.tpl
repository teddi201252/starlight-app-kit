# {{APP_NAME}}: built with the PeOS ports SDK (make APP_ID={{APP_ID}} build
# fetches it): cmake -DCMAKE_TOOLCHAIN_FILE=<sdk>/cmake/peos-toolchain.cmake
cmake_minimum_required(VERSION 3.20)
project({{APP_ID}} C)
find_package(SDL3 REQUIRED CONFIG)
add_executable(app.bin src/main.c)
target_link_libraries(app.bin PRIVATE SDL3::SDL3 m)
