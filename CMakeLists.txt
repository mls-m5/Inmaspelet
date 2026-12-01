cmake_minimum_required(VERSION 3.16)
project(Inmaspelet CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(WEB_SHELL_FILE "" CACHE FILEPATH "Optional Emscripten shell file")

if(EMSCRIPTEN)
    set(CMAKE_EXECUTABLE_SUFFIX .html)
endif()

add_executable(Inmaspelet
    main.cpp
    draw.cpp
    shaderprogram.cpp
    Game.cpp
    Ship.cpp
    Projectile.cpp
    Rock.cpp
    Image.cpp
)

if(EMSCRIPTEN)
    set(SDL_FLAGS -sUSE_SDL=2 -sUSE_SDL_IMAGE=2 "-sSDL2_IMAGE_FORMATS=[\"png\"]")
    target_compile_options(Inmaspelet PRIVATE ${SDL_FLAGS})
    target_link_options(Inmaspelet PRIVATE
        ${SDL_FLAGS}
        -sALLOW_MEMORY_GROWTH=1
        -sMAX_WEBGL_VERSION=2
        "SHELL:--preload-file ${CMAKE_CURRENT_SOURCE_DIR}/data@data")
    if(WEB_SHELL_FILE)
        target_link_options(Inmaspelet PRIVATE --shell-file ${WEB_SHELL_FILE})
    endif()
else()
    find_package(SDL2 REQUIRED)
    find_package(OpenGL REQUIRED)
    find_library(SDL2_IMAGE_LIBRARY SDL2_image REQUIRED)
    if(TARGET SDL2::SDL2)
        target_link_libraries(Inmaspelet PRIVATE SDL2::SDL2)
    else()
        target_include_directories(Inmaspelet PRIVATE ${SDL2_INCLUDE_DIRS})
        target_link_libraries(Inmaspelet PRIVATE ${SDL2_LIBRARIES})
    endif()
    target_link_libraries(Inmaspelet PRIVATE ${SDL2_IMAGE_LIBRARY} OpenGL::GL)
    # The game loads data/*.png relative to the current directory.
    file(COPY data DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
endif()
