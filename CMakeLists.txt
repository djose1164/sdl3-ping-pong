cmake_minimum_required(VERSION 3.16)

project(ping-pong LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 REQUIRED)
find_package(SDL3_image)
find_package(SDL3_ttf)

file(COPY sheet.png DESTINATION ${CMAKE_BINARY_DIR})

add_executable(ping-pong main.cpp
    game.h game.cpp
    texture.h texture.cpp
    entity.h
    player.h player.cpp
    ball.h ball.cpp)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        SDL3::SDL3
        SDL3_image::SDL3_image
        SDL3_ttf::SDL3_ttf
)

include(GNUInstallDirs)
install(TARGETS ping-pong
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
