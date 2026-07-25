# Easy and simple library
for creating window for imgui and easy to use imgui (only for gui)

### Cmake usage:

```
add_subdirectory(./givemegui)
target_link_libraries(`binary name` PRIVATE givemegui)
```


### Easy setup:

```
#include "givemegui.hpp"
#include "imgui.h"
#include <iostream>

int main() {
  GiveMeGui::Window win(800, 600, "test");

  win.run(
  [&]()
  {
    win.clearBackground(0, 0, 0);
  },
  [&]() {
    ImGui::Begin("TEST");
    ImGui::Text("TEST");
    if (ImGui::Button("Click me")) {
      std::cout << "Clicked\n";
    }
    ImGui::End();
  });
}
```




*LICENSE: MIT*
