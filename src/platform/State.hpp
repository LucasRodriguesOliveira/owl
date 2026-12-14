#ifndef OWL_PLATFORM_STATE_H
#define OWL_PLATFORM_STATE_H

// std
#include <cerrno>       // errno
#include <stdexcept>    // std::runtime_error
#include <system_error> // std::system_error, std::system_category

//wayland
// wl_display_connect, wl_display_get_registry, wl_registry_add_listener, wl_display_dispatch, wl_display_roundtrip
// wl_seat_add_listener
#include <wayland-client-protocol.h>
#include <xdg/xdg-shell.h> // xdg_wm_base_add_listener

//owl
#include "WaylandPtr.hpp"
#include "Global.hpp"
#include "Input.hpp"

#include "StateListener.hpp"
#include "InputListener.hpp"

namespace owl {
  namespace platform {
    using namespace wl::DataType;
    using namespace core::DataType;

    struct State {
      DisplayPtr  display;
      RegistryPtr registry;

      Global global;
      Input  input;

      State(const State&) = delete;
      State& operator=(const State&) = delete;

      State() {
        display.reset(wl_display_connect(nullptr));
        if (!display) {
          throw std::runtime_error{ "[ERROR]: Failed to connect to Wayland compositor" };
        }

        registry.reset(wl_display_get_registry(display.get()));
        if (!registry) {
          throw std::runtime_error{ "[ERROR]: Failed to get wl_registry" };
        }

        wl_registry_add_listener(registry.get(), &Listener::registryListener, &global);
      }

      void Dispatch() {
        if (wl_display_dispatch(display.get()) < 0) {
          throw std::system_error{ errno, std::system_category(), "[ERROR]: Wayland connection lost" };
        }
      }

      void Roundtrip() {
        if (wl_display_roundtrip(display.get()) < 0) {
          throw std::system_error{ errno, std::system_category(), "[ERROR]: Wayland roundtrip failed" };
        }
      }

      void PopulateGlobals() {
        Roundtrip();
        if (!global.isPopulated()) {
          throw std::runtime_error{ "[ERROR]: Failed to get globals" };
        }

        xdg_wm_base_add_listener(global.shell.get(), &Listener::shell_listener, nullptr);

        if (global.seat) {
          wl_seat_add_listener(global.seat.get(), &Listener::seatListener, &input);
          Roundtrip();
        }
      }
    };
  };
};

#endif //!OWL_PLATFORM_STATE_H
