#pragma once

#include <GL/glew.h>

#include <GL/gl.h>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <glm/ext/vector_float3.hpp>
#include <iostream>

namespace GMGL {

template <typename T> struct vec2 {
  T x;
  T y;

  vec2() = default;
  vec2(T xt, T yt) : x(xt), y(yt) {}
  vec2(const vec2<T> &from) = default;
};

template <typename T> struct vec3 {
  T x;
  T y;
  T z;

  vec3() = default;
  vec3(T xt, T yt, T yz) : x(xt), y(yt), z(yz) {}
  vec3(const vec3<T> &from) = default;
};

struct Color {
  float r;
  float g;
  float b;
  float a;

  static Color RED() { return {1.0f, 0.0f, 0.0f, 1.0f}; }
  static Color GREEN() { return {0.0f, 1.0f, 0.0f, 1.0f}; }
  static Color BLUE() { return {0.0f, 0.0f, 1.0f, 1.0f}; }
  static Color YELLOW() { return {1.0f, 1.0f, 0.0f, 1.0f}; }
};

struct VideoAOBO {
  unsigned int VAO = 0, VBO = 0;

  VideoAOBO() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
  }

  VideoAOBO(VideoAOBO &&other) noexcept : VAO(other.VAO), VBO(other.VBO) {
    other.VAO = 0;
    other.VBO = 0;
  }

  VideoAOBO &operator=(VideoAOBO &&other) noexcept {
    if (this != &other) {
      glDeleteVertexArrays(1, &VAO);
      glDeleteBuffers(1, &VBO);

      VAO = other.VAO;
      VBO = other.VBO;

      other.VAO = 0;
      other.VBO = 0;
    }
    return *this;
  }

  ~VideoAOBO() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
  }

  VideoAOBO(const VideoAOBO &) = delete;
  VideoAOBO &operator=(const VideoAOBO &) = delete;

  void useVAO() const { glBindVertexArray(VAO); }
  void useVBO() const { glBindBuffer(GL_ARRAY_BUFFER, VBO); }
};

struct VideoAOBOelemented {
  unsigned int VAO = 0, VBO = 0, EBO = 0;

  VideoAOBOelemented() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
  }

  VideoAOBOelemented(VideoAOBOelemented &&other) noexcept
      : VAO(other.VAO), VBO(other.VBO), EBO(other.EBO) {
    other.VAO = 0;
    other.VBO = 0;
    other.EBO = 0;
  }

  VideoAOBOelemented &operator=(VideoAOBOelemented &&other) noexcept {
    if (this != &other) {
      glDeleteVertexArrays(1, &VAO);
      glDeleteBuffers(1, &VBO);
      glDeleteBuffers(1, &EBO);

      VAO = other.VAO;
      VBO = other.VBO;
      EBO = other.EBO;

      other.VAO = 0;
      other.VBO = 0;
      other.EBO = 0;
    }
    return *this;
  }

  ~VideoAOBOelemented() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
  }

  VideoAOBOelemented(const VideoAOBOelemented &) = delete;
  VideoAOBOelemented &operator=(const VideoAOBOelemented &) = delete;

  void useVAO() const { glBindVertexArray(VAO); }
  void useVBO() const { glBindBuffer(GL_ARRAY_BUFFER, VBO); }
  void useEBO() const { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO); }
};

class ShaderVF {
  unsigned int shader_program = 0;

public:
  ShaderVF(const char *vs_source, const char *fs_source) {
    unsigned int vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &vs_source, nullptr);
    glCompileShader(vs);

    int vs_compile_res;
    glGetShaderiv(vs, GL_COMPILE_STATUS, &vs_compile_res);
    if (!vs_compile_res) {
      std::cout << "Can't compile vertex shader!\n";
      std::exit(512);
    }

    unsigned int fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &fs_source, nullptr);
    glCompileShader(fs);

    int fs_compile_res;
    glGetShaderiv(fs, GL_COMPILE_STATUS, &fs_compile_res);
    if (!fs_compile_res) {
      std::cout << "Can't compile fragment shader!\n";
      std::exit(513);
    }

    shader_program = glCreateProgram();
    glAttachShader(shader_program, vs);
    glAttachShader(shader_program, fs);
    glLinkProgram(shader_program);

    int program_link_res;
    glGetProgramiv(shader_program, GL_LINK_STATUS, &program_link_res);
    if (!program_link_res) {
      glDeleteShader(vs);
      glDeleteShader(fs);

      std::cout << "Can't link shader program!\n";
      std::exit(514);
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
  }

  ShaderVF(const ShaderVF &) = delete;
  ShaderVF &operator=(const ShaderVF &) = delete;

  ShaderVF(ShaderVF &&other) noexcept : shader_program(other.shader_program) {
    other.shader_program = 0;
  }
  ShaderVF &operator=(ShaderVF &&other) noexcept {
    if (this != &other) {
      glDeleteProgram(shader_program);
      shader_program = other.shader_program;
      other.shader_program = 0;
    }
    return *this;
  }

  ~ShaderVF() { glDeleteProgram(shader_program); }

  const unsigned int getProgram() { return shader_program; }
  unsigned int getUniformLocation(const std::string &title) const {
    return glGetUniformLocation(shader_program, title.c_str());
  }
  void use() const { glUseProgram(shader_program); }
};

struct TriangleGeometry {
  vec2<float> a;
  vec2<float> b;
  vec2<float> c;
};

class Triangle {
  VideoAOBO buffers;
  ShaderVF shader;
  float geometry[9];

public:
  Triangle(TriangleGeometry geo);

  Triangle(const Triangle &) = delete;
  Triangle &operator=(const Triangle &) = delete;

  Triangle(Triangle &&other) noexcept = default;

  Triangle &operator=(Triangle &&other) noexcept = default;

  void render(vec2<float> offset, Color color);
};

struct RectangleGeometry {
  vec2<float> a;
  vec2<float> d;
};

class Rectangle {
  VideoAOBOelemented buffers;
  ShaderVF shader;
  float geometry[12];
  unsigned int indexes[6];

public:
  Rectangle(RectangleGeometry geo);

  Rectangle(const Rectangle &) = delete;
  Rectangle &operator=(const Rectangle &) = delete;

  Rectangle(Rectangle &&other) = default;
  Rectangle &operator=(Rectangle &&other) = default;

  void render(vec2<float> position, Color color);
};

struct StaticCamera {
  float fov;
  glm::vec3 position;
  glm::vec3 target;
  glm::vec3 up;

  StaticCamera(vec3<float> pos_t, vec3<float> target_t, vec3<float> up_t,
               float fov)
      : fov(fov) {
    position = glm::vec3(pos_t.x, pos_t.y, pos_t.z);
    target = glm::vec3(target_t.x, target_t.y, target_t.z);
    up = glm::vec3(up_t.x, up_t.y, up_t.z);
  }

  StaticCamera(const StaticCamera &) = default;
  StaticCamera &operator=(const StaticCamera &) = default;
  StaticCamera(StaticCamera &&) = default;
  StaticCamera &operator=(StaticCamera &&) = default;
};

struct CubeGeometry {
  vec3<float> a;
  vec3<float> d;
};

class Cube {
  VideoAOBOelemented buffers;
  ShaderVF shader;
  float geometry[24];
  unsigned int indexes[36];

  void prepareGeometryAndIndexes(CubeGeometry geo);

public:
  Cube(CubeGeometry geo);

  Cube(const Cube &) = delete;
  Cube &operator=(const Cube &) = delete;

  Cube(Cube &&other) = default;
  Cube &operator=(Cube &&other) = default;

  void render(const StaticCamera &camera, vec2<int> window_geometry,
              vec3<float> position, Color color);
};

struct ConeGeometry {
  vec3<float> a;
  vec3<float> b;
  vec3<float> c;
};

class Cone {
  VideoAOBOelemented buffers;
  ShaderVF shader;

  static constexpr size_t geometry_size = 15, indexes_size = 18;
  float geometry[geometry_size];
  unsigned int indexes[indexes_size];

  void prepareGeometryAndIndexes(ConeGeometry &geo);

public:
  Cone(ConeGeometry geo);

  Cone(const Cone &) = delete;
  Cone &operator=(const Cone &) = delete;

  Cone(Cone &&) = default;
  Cone &operator=(Cone &&) = default;

  void render(const StaticCamera &camera, vec2<int> window_geometry,
              vec3<float> position, Color color);
};

} // namespace GMGL
