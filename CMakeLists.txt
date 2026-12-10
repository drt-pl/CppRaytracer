cmake_minimum_required(VERSION 3.5)

project(cpp-raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(.)
include_directories(src)
include_directories(3rd/sdl/include)

link_directories(3rd/sdl/lib)

link_libraries(SDL2)
link_libraries(SDL2main)

add_executable(
    cpp-raytracer
    src/Application.cpp
    src/Application.h
    src/Camera.h
    src/Color.h
    src/Demo.h
    src/FrameBuffer.h
    src/ImGuiManager.cpp
    src/ImGuiManager.h
    src/Image.h
    src/ImageReader.cpp
    src/ImageReader.h
    src/ImageUtils.h
    src/Intersection.h
    src/Light.h
    src/Logger.cpp
    src/Logger.h
    src/main.cpp
    src/Point2D.h
    src/Ray.h
    src/RayGenerator.h
    src/RayTracer.cpp
    src/RayTracer.h
    src/RayTracerUtils.h
    src/ResolutionProvider.h
    src/SDLManager.cpp
    src/SDLManager.h
    src/Scene.cpp
    src/Scene.h
    src/Shader.h
    src/Shading.h
    src/SimpleDemo.cpp
    src/Sphere.h
    src/Texture.h
    src/TextureCache.cpp
    src/TextureCache.h
    src/Timer.h
    src/Vector3D.h
    3rd/imgui/imgui.cpp
    3rd/imgui/imgui_draw.cpp
    3rd/imgui/imgui_impl_sdl2.cpp
    3rd/imgui/imgui_impl_sdlrenderer2.cpp
    3rd/imgui/imgui_tables.cpp
    3rd/imgui/imgui_widgets.cpp
)

# Put executable in a directory relative to CMakeLists.txt
set_target_properties(cpp-raytracer PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin")

