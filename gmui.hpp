#pragma once

#include "gmgl.hpp"
#include <GLFW/glfw3.h>
#include <functional>

namespace GMUI {

class Window {
  GLFWwindow *win;
  bool depth_test = false;

public:
  Window(unsigned int width, unsigned int height, const char *window_title,
         bool resizable = false);
  ~Window();

  void setFullscreen();

  void clearBackground(unsigned char r, unsigned char g, unsigned char b);

  void hideCursor();
  void showCursor();

  GMGL::vec2<float> getCursorPosition() const;
  bool isButtonPressed(int button) const;
  bool isMousePressed(int button) const;

  GMGL::vec2<int> getWindowGeometry();
  void enableDepthTest();
  void disableDepthTest();

  void run(std::function<void()> fn_layer0, std::function<void()> fn_layer1);
};

}; // namespace GMUI
