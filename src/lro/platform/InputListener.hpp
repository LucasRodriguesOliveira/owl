#ifndef OWL_PLATFORM_INPUT_LISTENER_H
#define OWL_PLATFORM_INPUT_LISTENER_H

// std
#include <utility> // std::make_pair

//unix
#include <unistd.h>

// wayland
// wl_keyboard_listener, wl_keyboard, wl_surface, wl_pointer_listener, wl_pointer, wl_seat_listener, wl_seat_get_keyboard,
// wl_keyboard_add_listener, wl_seat_get_pointer, wl_pointer_add_listener
// WL_POINTER_BUTTON_STATE_PRESSED, WL_KEYBOARD_KEY_STATE_PRESSED, WL_SEAT_CAPABILITY_KEYBOARD, WL_SEAT_CAPABILITY_POINTER
#include <wayland-client-protocol.h>
// wl_array, wl_fixed_t, wl_fixed_to_int
#include <wayland-util.h>

// owl
#include <lro/core/DataType.hpp>
#include <lro/platform/Input.hpp>

namespace owl {
  namespace platform {
    namespace Listener {
      using namespace core::DataType;

      inline constexpr struct wl_keyboard_listener keyboardListener {
        .keymap = [](void*, struct wl_keyboard*, ui32, i32 fd, ui32) {
          close(fd);
        },
        .enter  = [](void*, struct wl_keyboard*, ui32, struct wl_surface*, struct wl_array*){},
        .leave  = [](void* data, struct wl_keyboard*, ui32, struct wl_surface*) {
          static_cast<Input*>(data)->ReleaseAll();
        },

        .key    = [](void* data, struct wl_keyboard*, ui32, ui32, ui32 key, ui32 state) {
          Input* input{ static_cast<Input*>(data) };
          input->Key(key, WL_KEYBOARD_KEY_STATE_PRESSED == state);
        },
        .modifiers = [](void*, struct wl_keyboard*, ui32, ui32, ui32, ui32, ui32) {},
        .repeat_info = [](void*, struct wl_keyboard*, i32, i32) {}
      };

      inline constexpr struct wl_pointer_listener pointerListener {
        .enter = [](void* data, struct wl_pointer*, ui32, struct wl_surface*, wl_fixed_t surface_x, wl_fixed_t surface_y) {
          Input* input{ static_cast<Input*>(data) };

          i32 x{ wl_fixed_to_int(surface_x) };
          i32 y{ wl_fixed_to_int(surface_y) };

          input->mousePos = std::make_pair(x, y);
        },

        .leave = [](void*, struct wl_pointer*, ui32, struct wl_surface*) {},

        .motion = [](void* data, struct wl_pointer*, ui32, wl_fixed_t surface_x, wl_fixed_t surface_y) {
          Input* input{ static_cast<Input*>(data) };

          input->mousePos.first = wl_fixed_to_int(surface_x);
          input->mousePos.second = wl_fixed_to_int(surface_y);
        },

        .button = [](void* data, struct wl_pointer*, ui32, ui32, ui32 button, ui32 state) {
          Input* input{ static_cast<Input*>(data) };

          input->Button(button, WL_POINTER_BUTTON_STATE_PRESSED == state);
        },

        .axis                    = [](void*, struct wl_pointer*, ui32, ui32, wl_fixed_t) {},
        .frame                   = [](void*, struct wl_pointer*) {},
        .axis_source             = [](void*, struct wl_pointer*, ui32) {},
        .axis_stop               = [](void*, struct wl_pointer*, ui32, ui32) {},
        .axis_discrete           = [](void*, struct wl_pointer*, ui32, i32) {},
        .axis_value120           = [](void*, struct wl_pointer*, ui32, i32) {},
        .axis_relative_direction = [](void*, struct wl_pointer*, ui32, ui32) {},
        .warp                    = [](void*, struct wl_pointer*, wl_fixed_t, wl_fixed_t) {}
      };

      inline constexpr struct wl_seat_listener seatListener {
        .capabilities = [](void* data, struct wl_seat* seat, ui32 capabilities) {
          Input* input{ static_cast<Input*>(data) };

          if (!input->keyboard && (capabilities & WL_SEAT_CAPABILITY_KEYBOARD)) {
            input->keyboard.reset(wl_seat_get_keyboard(seat));
            wl_keyboard_add_listener(input->keyboard.get(), &keyboardListener, input);
          } else {
            input->keyboard.reset();
          }

          if (!input->pointer && (capabilities & WL_SEAT_CAPABILITY_POINTER)) {
            input->pointer.reset(wl_seat_get_pointer(seat));
            wl_pointer_add_listener(input->pointer.get(), &pointerListener, input);
          } else {
            input->pointer.reset();
          }
        },

        .name = [](void*, struct wl_seat*, const char*){}
      };
    };
  };
};

#endif //!OWL_PLATFORM_INPUT_LISTENER_H
