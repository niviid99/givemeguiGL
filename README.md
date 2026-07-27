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

#include <GL/glew.h> // to fix consistency

#include "gmpr.hpp"
#include "gmui.hpp"

int main() {
  GMUI::Window win(800, 600, "Test");

  GMPR::Rectangle rect({{-0.5f, 0.5f}, {0.5f, -0.5f}});

  win.run(
      [&]() {
        win.clearBackground(0, 0, 0);
        rect.render({0.0f, 0.0f}, {1.0f, 0.0f, 0.0f, 1.0f});
      },
      [&]() {

      });
}```


*LICENSE: MIT*
