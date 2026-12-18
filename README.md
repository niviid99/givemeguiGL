# moved to https://git.theniviid99.ru/niv/givemeguiGL
# Easy and simple graphical library

### Clone:
```
git clone https://codeberg.org/niv99/givemegui --recursive
```

### Cmake usage:

```
add_subdirectory(./givemegui)
target_link_libraries(`binary name` PRIVATE givemegui)
```


### Easy to use:
```

#include <GL/glew.h>
#include <cmath>

#include "gmgl.hpp"
#include "gmui.hpp"
#include "imgui.h"

const float DEG2RAD = M_PI / 180.0f;

int main() {
  GMUI::Window win(800, 600, "Test");

  win.enableDepthTest();
  GMGL::StaticCamera cam({30.0f, 30.0f, 30.0f}, {0.0f, 0.0f, 0.0f},
                         {0.0f, 1.0f, 0.0f}, 45.0f);

  GMGL::Cone cone(
      {{5.0f, 0.0f, 5.0f}, {0.0f, 10.0f, 0.0f}, {-5.0f, 0.0f, -5.0f}});

  float pitch = 45.0f, yaw = 45.0f, zoom = 50.0f;
  win.run(
      [&]() {
        if (pitch > 90.0f) {
          pitch = 90.0f;
        } else if (pitch < -90.0f) {
          pitch = -90.0f;
        }
        if (yaw > 360.0f) {
          yaw = 0.0f;
        } else if (yaw < 0.0f) {
          yaw = 360.0f;
        }

        cam.position.y = std::sin(pitch * DEG2RAD) * zoom;
        cam.position.x =
            (std::sin(yaw * DEG2RAD) * zoom) * std::cos(pitch * DEG2RAD);
        cam.position.z =
            (std::cos(yaw * DEG2RAD) * zoom) * std::cos(pitch * DEG2RAD);

        win.clearBackground(0, 0, 0);
        cone.render(cam, win.getWindowGeometry(), {0.0f, 0.0f, 0.0f},
                    {1.0f, 0.0f, 0.0f, 1.0f});
      },
      [&]() {
        ImGui::Begin("Camera");
        ImGui::DragFloat("yaw", &yaw);
        ImGui::DragFloat("pitch", &pitch);
        ImGui::DragFloat("zoom", &zoom);
        ImGui::End();
      });
}
```


*LICENSE: MIT*
