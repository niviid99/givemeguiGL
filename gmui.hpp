#pragma once

#include "gmpr.hpp"
#include <GLFW/glfw3.h>
#include <functional>

namespace GMUI {

class Window {
  GLFWwindow *win;

public:
  Window(unsigned int width, unsigned int height, const char *window_title,
         bool resizable = false);
  ~Window();

  void setFullscreen();

  void clearBackground(unsigned char r, unsigned char g, unsigned char b);

  void hideCursor();
  void showCursor();

  GMPR::vec2<float> getCursorPosition() const;
  bool isButtonPressed(int button) const;
  bool isMousePressed(int button) const;

  void run(std::function<void()> fn_gl, std::function<void()> fn_imgui);
};

}; // namespace GMUI
