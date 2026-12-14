#ifndef OWL_PLATFORM_INPUT_H
#define OWL_PLATFORM_INPUT_H

//std
#include <array>     // std::array<T, N>
#include <utility>   // std::pair
#include <cassert>   // assert

// linux
#include <linux/input-event-codes.h>

// owl
#include "WaylandPtr.hpp"
#include "core/DataType.hpp"

namespace owl {
  namespace platform {
    struct KeyState {
      bool pressed{ false };
      bool released{ false };
      bool held{ false };
    };

    struct Input {
      // first{ x }, second{ y }
      std::pair<core::DataType::i32, core::DataType::i32> mousePos{};

      wl::DataType::KeyboardPtr keyboard;
      wl::DataType::PointerPtr  pointer;

      std::array<KeyState, KEY_MAX> keys{};
      std::array<KeyState, 5> mouseBtns{};

      void Key(core::DataType::ui32 code, bool isDown) {
        assert(code < KEY_MAX && "[ERR] Key code is out of bounds");

        if (code > KEY_MAX) return;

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
        assert(code < mouseBtns.size() && "[ERR] Mouse button code is out of bounds");

        if (code > mouseBtns.size()) return;

        KeyState& button{ mouseBtns[code - BTN_LEFT] };

        if (isDown) {
          button.pressed  = !button.held;
          button.held     = true;
        } else {
          button.released = button.held;
          button.held     = false;
        }
      }

      KeyState& Button(core::DataType::ui32 code) noexcept {
        assert(code < mouseBtns.size() && "[ERR] Mouse button code is out of bounds");

        return mouseBtns[code - BTN_LEFT];
      }

      void ReleaseAll() {
        for (auto& k : keys)      if (k.held) k = KeyState{ false, true, false };
        for (auto& b : mouseBtns) if (b.held) b = KeyState{ false, true, false };
      }

      void Clear() {
        for (auto& k : keys)      k = { false, false, k.held };
        for (auto& b : mouseBtns) b = { false, false, b.held };
      }
    };
  };
};

#endif // !OWL_PLATFORM_INPUT_H
