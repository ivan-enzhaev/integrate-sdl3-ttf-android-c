cmake_minimum_required(VERSION 3.21)
project(integrate-sdl3-ttf-android-c)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Define imported target for SDL3
add_library(SDL3 SHARED IMPORTED)
set_target_properties(SDL3 PROPERTIES
    IMPORTED_LOCATION "C:/libs/sdl3-3.4.14-android/arm64-v8a/lib/libSDL3.so"
)

# Define imported target for FreeType
add_library(freetype SHARED IMPORTED)
set_target_properties(freetype PROPERTIES
    IMPORTED_LOCATION "C:/libs/freetype-2.14.3-android/arm64-v8a/lib/libfreetype.so"
)

# Define imported target for SDL3_ttf
add_library(SDL3_ttf SHARED IMPORTED)
set_target_properties(SDL3_ttf PROPERTIES
    IMPORTED_LOCATION "C:/libs/sdl3-ttf-3.2.2-android/arm64-v8a/lib/libSDL3_ttf.so"
)

add_library(app SHARED src/main.c)

# Include directories for all libraries
target_include_directories(app PRIVATE 
    "C:/libs/sdl3-3.4.14-android/arm64-v8a/include"
    "C:/libs/sdl3-ttf-3.2.2-android/arm64-v8a/include"
    "C:/libs/freetype-2.14.3-android/arm64-v8a/include"
)

# Link libraries to app (order matters for dynamic linking resolution)
target_link_libraries(app PRIVATE 
    SDL3
    freetype
    SDL3_ttf
)
