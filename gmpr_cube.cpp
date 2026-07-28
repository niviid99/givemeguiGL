#include "gmpr.hpp"
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/trigonometric.hpp>

static const char *vs = R"(
#version 330 core 
layout (location = 0) in vec3 aPos;

uniform mat4 u_MVP;

out vec3 opos;

void main() {
  opos = aPos;
  gl_Position = u_MVP * vec4(aPos, 1.0f);
}
)";

static const char *fs = R"(
#version 330 core
out vec4 FragmentColor;
uniform vec4 color;

in vec3 opos;

void main() {
  float dist = length(opos.xyz);
  float brightness = clamp(dist * 0.1, 0.0, 1.0);
  FragmentColor = vec4(color.rgb * brightness, color.a);
}
)";

void GMPR::Cube::prepareGeometryAndIndexes(GMPR::CubeGeometry geo) {

  // 0 front right down
  geometry[0] = geo.d.x;
  geometry[1] = geo.d.y;
  geometry[2] = geo.a.z;

  // 1 front right up
  geometry[3] = geo.d.x;
  geometry[4] = geo.a.y;
  geometry[5] = geo.a.z;

  // 2 front left up
  geometry[6] = geo.a.x;
  geometry[7] = geo.a.y;
  geometry[8] = geo.a.z;

  // 3 front left down
  geometry[9] = geo.a.x;
  geometry[10] = geo.d.y;
  geometry[11] = geo.a.z;

  // 4 back right down
  geometry[12] = geo.d.x;
  geometry[13] = geo.d.y;
  geometry[14] = geo.d.z;

  // 5 back right up
  geometry[15] = geo.d.x;
  geometry[16] = geo.a.y;
  geometry[17] = geo.d.z;

  // 6 back left down
  geometry[18] = geo.a.x;
  geometry[19] = geo.d.y;
  geometry[20] = geo.d.z;

  // 7 back left up
  geometry[21] = geo.a.x;
  geometry[22] = geo.a.y;
  geometry[23] = geo.d.z;

  uint32_t idx[] = {// Front
                    0, 1, 2, 2, 3, 0,

                    // Back
                    4, 6, 7, 7, 5, 4,

                    // Right
                    0, 4, 5, 5, 1, 0,

                    // Left
                    3, 2, 7, 7, 6, 3,

                    // Top
                    1, 5, 7, 7, 2, 1,

                    // Bottom
                    0, 3, 6, 6, 4, 0};

  for (int i = 0; i < 36; ++i)
    indexes[i] = idx[i];
}

GMPR::Cube::Cube(GMPR::CubeGeometry geo) : shader(vs, fs) {
  prepareGeometryAndIndexes(geo);

  buffers.useVAO();

  buffers.useVBO();
  glBufferData(GL_ARRAY_BUFFER, sizeof(geometry), geometry, GL_STATIC_DRAW);

  buffers.useEBO();
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indexes), indexes,
               GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  glBindVertexArray(0);
}

void GMPR::Cube::render(const GMPR::StaticCamera &camera,
                        GMPR::vec2<int> window_geometry,
                        GMPR::vec3<float> position, GMPR::Color col) {
  shader.use();

  glm::mat4 projection =
      glm::perspective(glm::radians(camera.fov),
                       static_cast<float>(window_geometry.x) /
                           static_cast<float>(window_geometry.y),
                       0.1f, 500.0f);

  glm::mat4 view = glm::lookAt(camera.position, camera.target, camera.up);

  glm::mat4 model = glm::mat4(1.0f);
  model = glm::translate(model, glm::vec3(position.x, position.y, position.z));

  glm::mat4 mvp = projection * view * model;

  unsigned int mvpUniform = shader.getUniformLocation("u_MVP");
  glUniformMatrix4fv(mvpUniform, 1, GL_FALSE, glm::value_ptr(mvp));

  unsigned int colorUniform = shader.getUniformLocation("color");
  glUniform4f(colorUniform, col.r, col.g, col.b, col.a);

  buffers.useVAO();
  glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

  glBindVertexArray(0);
}
