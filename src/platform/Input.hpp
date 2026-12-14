#ifndef OWL_PLATFORM_INPUT_H
#define OWL_PLATFORM_INPUT_H

//std
#include <array>     // std::array<T, N>
#include <algorithm> // std::for_each
#include <utility>   // std::pair

// linux
#include <linux/input-event-codes.h>

// owl
#include "WaylandPtr.hpp"
#include "core/DataType.hpp"

namespace owl {
  namespace platform {
    struct KeyState {
      bool pressed;
      bool released;
      bool held;
    };

    struct Input {
      // first{ x }, second{ y }
      std::pair<core::DataType::i32, core::DataType::i32> mousePos;

      wl::DataType::KeyboardPtr keyboard;
      wl::DataType::PointerPtr  pointer;

      std::array<KeyState, KEY_MAX> keys;
      std::array<KeyState, 5> mouseBtns;

      void Key(core::DataType::ui32 code, bool isDown) {
        KeyState& key{ keys[code] };

        if (isDown) {
          key.pressed  = !key.held;
          key.held     = true;
        } else {
          key.released = key.held;
          key.held     = false;
        }
      }

      KeyState& Key(core::DataType::ui32 code) noexcept { return keys[code]; }

      void Button(core::DataType::ui32 code, bool isDown) {
        KeyState& button{ mouseBtns[code - BTN_LEFT] };

        if (isDown) {
          button.pressed  = !button.held;
          button.held     = true;
        } else {
          button.released = button.held;
          button.held     = false;
        }
      }

      KeyState& Button(core::DataType::ui32 code) noexcept { return mouseBtns[code - BTN_LEFT]; }

      void ReleaseAll() {
        const auto releaseKey = [](KeyState& key) { key = KeyState{ false, true, false }; };

        std::for_each(std::begin(keys), std::end(keys), releaseKey);
        std::for_each(std::begin(mouseBtns), std::end(mouseBtns), releaseKey);
      }

      void Clear() {
        const auto resetKey = [](KeyState& key) { key = { false, false, key.held }; };

        std::for_each(std::begin(keys), std::end(keys), resetKey);
        std::for_each(std::begin(mouseBtns), std::end(mouseBtns), resetKey);
      }
    };
  };
};

#endif // !OWL_PLATFORM_INPUT_H
