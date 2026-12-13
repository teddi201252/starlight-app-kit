# {{APP_NAME}}: built with the PeOS ports SDK (make APP_ID={{APP_ID}} build
# fetches it): cmake -DCMAKE_TOOLCHAIN_FILE=<sdk>/cmake/peos-toolchain.cmake
# OpenGL is Mesa, static (PeOS::GL): the app links with the C++ driver.
cmake_minimum_required(VERSION 3.20)
project({{APP_ID}} C CXX)
find_package(PeOSGL REQUIRED CONFIG)
add_executable(app.bin src/main.c)
set_target_properties(app.bin PROPERTIES LINKER_LANGUAGE CXX)
target_link_libraries(app.bin PRIVATE PeOS::GL m)
