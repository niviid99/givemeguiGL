#include <GL/glew.h>

#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include "givemegui.hpp"
#include "imgui.h"
#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <cstdlib>
#include <functional>
#include <iostream>

GiveMeGui::Window::Window(unsigned int width, unsigned int height,
                          const char *window_title, bool resizable) {
  glfwInit();

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  glfwWindowHint(GLFW_RESIZABLE, resizable ? GLFW_TRUE : GLFW_FALSE);

  win = glfwCreateWindow(width, height, window_title, nullptr, nullptr);
  if (win == nullptr) {
    std::cerr << "!!! Can't init glfw window!" << std::endl;
    std::exit(555);
  }

  glfwMakeContextCurrent(win);

  glewExperimental = GL_TRUE;
  GLenum res = glewInit();
  if (res != GLEW_OK) {
    std::cout << "!!! GLEW: " << glewGetErrorString(res) << std::endl;
  }

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  (void)io;

  ImGui::StyleColorsDark();

  ImGui_ImplGlfw_InitForOpenGL(win, true);
  ImGui_ImplOpenGL3_Init("#version 330");
}

GiveMeGui::Window::~Window() {
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();

  glfwDestroyWindow(win);
  glfwTerminate();
}

void GiveMeGui::Window::setFullscreen() {
  std::cout << "GiveMeGui::Window::setFullscreen is undefined" << std::endl;
}

void GiveMeGui::Window::clearBackground(unsigned char r, unsigned char g,
                                        unsigned char b) {
  glClearColor(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);
}

void GiveMeGui::Window::run(std::function<void()> fn_gl,
                            std::function<void()> fn_imgui) {

  while (!glfwWindowShouldClose(win)) {

    int width, height;
    glfwGetFramebufferSize(win, &width, &height);
    glViewport(0, 0, width, height);
    glDisable(GL_SCISSOR_TEST);

    fn_gl();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    fn_imgui();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(win);
    glfwPollEvents();
  }
}
