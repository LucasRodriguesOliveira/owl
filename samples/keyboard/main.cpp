// std
#include <cstdlib>  // EXIT_SUCCESS
#include <iostream> // std::cout
#include <format>   // std::format

// linux
#include <linux/input-event-codes.h>

// owl
#include <lro/owl.hpp>
#include <lro/platform/Input.hpp>
#include <lro/platform/Window.hpp>


int main() {
  owl::Run(400, 400, [](owl::platform::Window& window) {
    owl::platform::Input& input{ window.GetInput() };

    if (input.Key(KEY_W).pressed) {
      std::cout << std::format("(KEY PRESSED): {}\n", 'W');
    } else if (input.Key(KEY_A).pressed) {
      std::cout << std::format("(KEY PRESSED): {}\n", 'A');
    } else if (input.Key(KEY_S).pressed) {
      std::cout << std::format("(KEY PRESSED): {}\n", 'S');
    } else if (input.Key(KEY_D).pressed) {
      std::cout << std::format("(KEY PRESSED): {}\n", 'D');
    } else if (input.Key(KEY_ESC).pressed) {
      std::cout << std::format("(KEY PRESSED): {}\n", "ESC");
      window.Close();
    }
  });

  return EXIT_SUCCESS;
}
