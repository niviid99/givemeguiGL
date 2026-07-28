#include "gmgl.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

static const char *vs = R"(
#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTextCord;

uniform vec2 offsetPos;
out vec2 TextCord;

void main() {
  TextCord = aTextCord;
  gl_Position = vec4(aPos.xy + offsetPos, aPos.z, 1.0);
}
)";

static const char *fs = R"(
#version 330 core

in vec2 TextCord;

uniform sampler2D image;
uniform vec4 color;

out vec4 FragColor;

void main() {
  vec4 texColor = texture(image, TextCord);
  FragColor = color * texColor;
}
)";

void GMGL::Image::prepareGeometryAndIndexes(GMGL::RectangleGeometry &geo) {
  geometry = {
      geo.a.x, geo.a.y, 0.0f, 0.0f, 0.0f, // 0

      geo.a.x, geo.d.y, 0.0f, 0.0f, 1.0f, // 1

      geo.d.x, geo.d.y, 0.0f, 1.0f, 1.0f, // 2

      geo.d.x, geo.a.y, 0.0f, 1.0f, 0.0f, // 3
  };

  indexes = {0, 1, 2,

             2, 3, 0};
}

GMGL::Image::Image(GMGL::RectangleGeometry geo, const std::string &filename)
    : shader(vs, fs) {
  prepareGeometryAndIndexes(geo);

  buffers.useVAO();

  buffers.useVBO();
  glBufferData(GL_ARRAY_BUFFER, geometry.size() * sizeof(geometry[0]),
               geometry.data(), GL_STATIC_DRAW);

  buffers.useEBO();
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexes.size() * sizeof(indexes[0]),
               indexes.data(), GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (void *)0);
  glEnableVertexAttribArray(0);

  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 5,
                        (void *)(sizeof(float) * 3));
  glEnableVertexAttribArray(1);

  glBindVertexArray(0);

  GMGL::vec2<int> geometry;
  int channels;

  stbi_set_flip_vertically_on_load(true);

  unsigned char *data =
      stbi_load(filename.c_str(), &geometry.x, &geometry.y, &channels, 0);

  if (data == nullptr) {
    std::cerr << "Can't load texture: " << filename << '\n';
    std::exit(122);
  }

  texture.putImageToVRAM(data, geometry, channels);

  stbi_image_free(data);

  shader.use();
  texture.useTexture();
  glUniform1i(shader.getUniformLocation("image"), 0);
}

void GMGL::Image::render(GMGL::vec2<float> position, GMGL::Color color) {
  shader.use();
  texture.useTexture();

  glUniform2f(shader.getUniformLocation("offsetPos"), position.x, position.y);
  glUniform4f(shader.getUniformLocation("color"), color.r, color.g, color.b,
              color.a);

  buffers.useVAO();
  glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

  glBindVertexArray(0);
}
