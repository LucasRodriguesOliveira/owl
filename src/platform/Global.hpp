#ifndef OWL_PLATFORM_GLOBAL_H
#define OWL_PLATFORM_GLOBAL_H

//wayland
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>

// owl
#include "core/DataType.hpp"
#include "WaylandPtr.hpp"

namespace owl {
  namespace platform {
    struct Global {
      wl::DataType::CompositorPtr compositor;
      wl::DataType::ShmPtr        shm;
      wl::DataType::ShellPtr      shell;
      wl::DataType::SeatPtr       seat;

      bool isPopulated() const noexcept {
        return compositor && shm && shell;
      }
    };

    template <typename T>
    T* bindGlobal(wl_registry* registry, core::DataType::ui32 name, const wl_interface& interface, core::DataType::ui32 version) {
      const core::DataType::ui32 minVersion{ std::min(version, static_cast<core::DataType::ui32>(interface.version)) };

      return static_cast<T*>(wl_registry_bind(registry, name, &interface, minVersion));
    }
  };
};

#endif //!OWL_PLATFORM_GLOBAL_H
