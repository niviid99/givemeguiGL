#include "givemeprimetive.hpp"

const char *vs = R"(
#version 330 core

layout (location = 0) in vec3 aPos;
uniform vec2 offsetPos;

void main()
{
  gl_Position = vec4(aPos.xy + offsetPos, aPos.z, 1.0f);
}
)";

const char *fs = R"(
#version 330 core

uniform vec4 color;
out vec4 FragColor;

void main()
{
  FragColor = color;
}
)";

GiveMePrimetive::Triangle::Triangle(GiveMePrimetive::TriangleGeometry geo)
    : shader(vs, fs) {
  geometry[0] = geo.a.x;
  geometry[1] = geo.a.y;
  geometry[2] = 0.0f;

  geometry[3] = geo.b.x;
  geometry[4] = geo.b.y;
  geometry[5] = 0.0f;

  geometry[6] = geo.c.x;
  geometry[7] = geo.c.y;
  geometry[8] = 0.0f;

  buffers.useVAO();
  buffers.useVBO();

  glBufferData(GL_ARRAY_BUFFER, sizeof(geometry), geometry, GL_STATIC_DRAW);
  glEnableVertexAttribArray(0);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, (void *)0);
}

void GiveMePrimetive::Triangle::render(GiveMePrimetive::vec2<float> offset,
                                       GiveMePrimetive::Color color) {
  shader.use();

  const unsigned int offsetUniform = shader.getUniformLocation("offsetPos");
  const unsigned int colorUniform = shader.getUniformLocation("color");

  glUniform2f(offsetUniform, offset.x, offset.y);
  glUniform4f(colorUniform, color.r, color.g, color.b, color.a);

  buffers.useVAO();
  glDrawArrays(GL_TRIANGLES, 0, 3);
}
