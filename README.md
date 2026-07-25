# Easy and simple library
for creating window for imgui and easy to use imgui (only for gui)

### Clone:
```
git clone https://codeberg.org/niv99/givemegui --recursive
```

### Cmake usage:

```
add_subdirectory(./givemegui)
target_link_libraries(`binary name` PRIVATE givemegui)
```


### Easy setup:
```

#include <GL/glew.h> // required to fix include consistency

#include "givemegui.hpp"
#include "givemeprimetive.hpp"
#include "imgui.h"

int main() {
  GiveMeGui::Window win(800, 600, "TEST");

  GiveMePrimetive::vec2<float> pos = {0.0f, 0.0f};
  GiveMePrimetive::Color color = {1.0f, 0.0f, 0.0f, 1.0f};

  GiveMePrimetive::Triangle triangle(
      {{-0.1f, -0.1f}, {0.1f, -0.1f}, {0.0f, 0.1f}});

  win.run(
      [&]() {
        win.clearBackground(0, 0, 0);
        triangle.render(pos, color);
      },
      [&]() {
        ImGui::Begin("Controll panel");

        ImGui::SliderFloat("Red", &color.r, 0.0f, 1.0f);
        ImGui::SliderFloat("Green", &color.g, 0.0f, 1.0f);
        ImGui::SliderFloat("Blue", &color.b, 0.0f, 1.0f);

        ImGui::Spacing();

        ImGui::SliderFloat("Position X", &pos.x, -1.0f, 1.0f);
        ImGui::SliderFloat("Position Y", &pos.y, -1.0f, 1.0f);

        ImGui::End();
      });
}
```


*LICENSE: MIT*
