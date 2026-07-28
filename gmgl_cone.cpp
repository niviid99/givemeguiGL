#include "gmgl.hpp"
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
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

void GMGL::Cone::prepareGeometryAndIndexes(GMGL::ConeGeometry &geo) {
  float ng[] = {
      geo.a.x, geo.a.y, geo.a.z, // 0

      geo.c.x, geo.a.y, geo.a.z, // 1

      geo.a.x, geo.c.y, geo.c.z, // 2

      geo.c.x, geo.c.y, geo.c.z, // 3

      geo.b.x, geo.b.y, geo.b.z // 4
  };

  unsigned int nv[] = {0, 4, 1,

                       1, 4, 3,

                       3, 4, 2,

                       2, 4, 0,

                       0, 1, 3, 3, 2, 0};

  for (size_t i = 0; i < geometry_size; i++) {
    geometry[i] = ng[i];
  }

  for (size_t i = 0; i < indexes_size; i++) {
    indexes[i] = nv[i];
  }
}

GMGL::Cone::Cone(GMGL::ConeGeometry geo) : shader(vs, fs) {
  prepareGeometryAndIndexes(geo);

  buffers.useVAO();
  buffers.useVBO();

  glBufferData(GL_ARRAY_BUFFER, sizeof(geometry), geometry, GL_STATIC_DRAW);

  buffers.useEBO();

  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indexes), indexes,
               GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void *)0);
  glEnableVertexAttribArray(0);

  glBindVertexArray(0);
}

void GMGL::Cone::render(const StaticCamera &camera, vec2<int> window_geometry,
                        vec3<float> position, Color color) {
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
  glUniform4f(colorUniform, color.r, color.g, color.b, color.a);

  buffers.useVAO();
  glDrawElements(GL_TRIANGLES, indexes_size, GL_UNSIGNED_INT, 0);
  glBindVertexArray(0);
}
