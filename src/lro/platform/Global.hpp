#ifndef OWL_PLATFORM_GLOBAL_H
#define OWL_PLATFORM_GLOBAL_H

#include <algorithm> // std::min

//wayland
#include <wayland-util.h>            // wl_interface
#include <wayland-client-protocol.h> // wl_registry, wl_registry_bind

// owl
#include <lro/core/DataType.hpp>
#include "WaylandPtr.hpp"

namespace owl {
  namespace platform {
    using namespace wl::DataType;
    using namespace core::DataType;

    struct Global {
      CompositorPtr compositor;
      ShmPtr        shm;
      ShellPtr      shell;
      SeatPtr       seat;

      bool isPopulated() const noexcept {
        return compositor && shm && shell;
      }
    };

    template <typename T>
    T* bindGlobal(wl_registry* registry, ui32 name, const wl_interface& interface, ui32 version) {
      const ui32 minVersion{ std::min(version, static_cast<ui32>(interface.version)) };

      return static_cast<T*>(wl_registry_bind(registry, name, &interface, minVersion));
    }
  };
};

#endif //!OWL_PLATFORM_GLOBAL_H
