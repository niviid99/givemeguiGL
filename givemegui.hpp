#pragma once

#include <GLFW/glfw3.h>
#include <functional>

namespace GiveMeGui {

class Window {
  GLFWwindow *win;

public:
  Window(unsigned int width, unsigned int height, const char *window_title,
         bool resizable = false);
  ~Window();

  void setFullscreen();
  void clearBackground(unsigned char r, unsigned char g, unsigned char b);
  void run(std::function<void()> fn_gl, std::function<void()> fn_imgui);
};

}; // namespace GiveMeGui
