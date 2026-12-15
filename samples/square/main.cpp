// std
#include <cstdlib>      // EXIT_SUCCESS

#include <lro/owl.hpp>

int main() {
  owl::Run(600, 800, [](owl::platform::Window& window){
    for (int x{}; x < 50; x++) {
      for (int y{}; y < 50; y++) {
        window.Draw(100 + x, 100 + y, owl::gfx::COLOR_RED);
      }
    }
  });

  return EXIT_SUCCESS;
}
