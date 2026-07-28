cmake_minimum_required(VERSION 3.16)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(givemegui CXX)


find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

add_library(imgui STATIC
  ./imgui/imgui.cpp
  ./imgui/imgui_demo.cpp
  ./imgui/imgui_draw.cpp
  ./imgui/imgui_tables.cpp
  ./imgui/imgui_widgets.cpp
  ./imgui/backends/imgui_impl_glfw.cpp
  ./imgui/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC ./imgui ./imgui/backends)
target_link_libraries(imgui PUBLIC OpenGL::GL glfw)

add_library(${PROJECT_NAME} STATIC 
  ./gmui.cpp
  ./gmgl_triangle.cpp
  ./gmgl_rectangle.cpp
  ./gmgl_cube.cpp
  ./gmgl_cone.cpp
  ./gmgl_image.cpp
)


target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(${PROJECT_NAME} PUBLIC OpenGL::GL GLEW::GLEW glfw imgui glm::glm)
