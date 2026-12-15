#ifndef OWL_PLATFORM_STATE_LISTENER_H
#define OWL_PLATFORM_STATE_LISTENER_H

//std
#include <cassert>  // assert
#include <cstring>  // std::strcmp
#include <string>   // std::string

// wayland
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>

// owl
#include "Global.hpp"
#include <lro/core/DataType.hpp>

namespace owl {
  namespace platform {
    namespace Listener {
      inline constexpr struct wl_registry_listener registryListener {
        .global = [] (void* data, struct wl_registry* registry, core::DataType::ui32 name, const char* interface, core::DataType::ui32 version) {
          owl::platform::Global* g{ static_cast<owl::platform::Global*>(data) };

          if (std::strcmp(interface, "wl_compositor") == 0) {
            assert(version >= 4 && "[ERR]: wl_compositor version must be at least 4 or greater");

            if (version >= 4) {
              g->compositor.reset(bindGlobal<wl_compositor>(registry, name, wl_compositor_interface, version));
            }
          } else if (std::strcmp(interface, "wl_shm") == 0) {
            g->shm.reset(bindGlobal<wl_shm>(registry, name, wl_shm_interface, version));
          } else if (std::strcmp(interface, "xdg_wm_base") == 0) {
            g->shell.reset(bindGlobal<xdg_wm_base>(registry, name, xdg_wm_base_interface, version));
          } else if (std::strcmp(interface, "wl_seat") == 0) {
            std::string warnMessage{ "[WRN]: Seat version not compatible \"v" + std::to_string(version) + "\"" };
            assert(version >= 5 && warnMessage.c_str());

            if (version >= 5) {
              g->seat.reset(bindGlobal<wl_seat>(registry, name, wl_seat_interface, version));
            }
          }
        },

        .global_remove = [](void*, struct wl_registry*, core::DataType::ui32) {}
      };

      inline constexpr xdg_wm_base_listener shell_listener {
        .ping = [](void*, struct xdg_wm_base* shell, core::DataType::ui32 serial) {
          xdg_wm_base_pong(shell, serial);
        }
      };
    };
  };
};

#endif //!OWL_PLATFORM_STATE_LISTENER_H
