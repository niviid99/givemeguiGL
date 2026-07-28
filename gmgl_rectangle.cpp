#include "gmgl.hpp"

static const char *vs = R"(
#version 330 core

layout (location = 0) in vec3 aPos;
uniform vec2 offsetPos;

void main() {
  gl_Position = vec4(aPos.xy + offsetPos, aPos.z, 1.0f);
}
)";

static const char *fs = R"(
#version 330 core

uniform vec4 color;
out vec4 FragColor;

void main() {
  FragColor = color;
}
)";

GMGL::Rectangle::Rectangle(GMGL::RectangleGeometry geo) : shader(vs, fs) {
  geometry[0] = geo.a.x;
  geometry[1] = geo.a.y;
  geometry[2] = 0.0f;

  geometry[3] = geo.a.x;
  geometry[4] = geo.d.y;
  geometry[5] = 0.0f;

  geometry[6] = geo.d.x;
  geometry[7] = geo.a.y;
  geometry[8] = 0.0f;

  geometry[9] = geo.d.x;
  geometry[10] = geo.d.y;
  geometry[11] = 0.0f;

  indexes[0] = 0;
  indexes[1] = 1;
  indexes[2] = 2;
  indexes[3] = 1;
  indexes[4] = 2;
  indexes[5] = 3;

  buffers.useVAO();
  buffers.useVBO();

  glBufferData(GL_ARRAY_BUFFER, sizeof(geometry), geometry, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, (void *)0);
  glEnableVertexAttribArray(0);

  buffers.useEBO();
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indexes), indexes,
               GL_STATIC_DRAW);
}

void GMGL::Rectangle::render(GMGL::vec2<float> position, GMGL::Color color) {
  shader.use();

  unsigned int uniformOffset = shader.getUniformLocation("offsetPos");
  unsigned int uniformColor = shader.getUniformLocation("color");

  glUniform2f(uniformOffset, position.x, position.y);
  glUniform4f(uniformColor, color.r, color.g, color.b, color.a);

  buffers.useVAO();
  glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}
