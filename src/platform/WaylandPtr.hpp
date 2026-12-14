#ifndef OWL_PLATFORM_WAYLAND_PTR_H
#define OWL_PLATFORM_WAYLAND_PTR_H

// std
#include <memory>

// wayland
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>

// xdg
#include <xdg/xdg-shell.h>

namespace owl {
  namespace platform {
    namespace wl {
      namespace DataType {
        template <typename T> struct WlDestroy;

        #define OWL_WL_DESTROY(Type, Fn) \
          template <> struct WlDestroy<Type> { void operator()(Type* p) const noexcept { Fn(p); } };

        OWL_WL_DESTROY(wl_compositor, wl_compositor_destroy);
        OWL_WL_DESTROY(wl_shm, wl_shm_destroy);
        OWL_WL_DESTROY(wl_buffer, wl_buffer_destroy);
        OWL_WL_DESTROY(wl_registry, wl_registry_destroy);
        OWL_WL_DESTROY(wl_shm_pool, wl_shm_pool_destroy);
        OWL_WL_DESTROY(wl_surface, wl_surface_destroy);
        OWL_WL_DESTROY(wl_callback, wl_callback_destroy);
        OWL_WL_DESTROY(wl_display, wl_display_disconnect);
        OWL_WL_DESTROY(xdg_surface, xdg_surface_destroy);
        OWL_WL_DESTROY(xdg_toplevel, xdg_toplevel_destroy);
        OWL_WL_DESTROY(xdg_wm_base, xdg_wm_base_destroy);
        OWL_WL_DESTROY(wl_seat, wl_seat_release);
        OWL_WL_DESTROY(wl_keyboard, wl_keyboard_release);
        OWL_WL_DESTROY(wl_pointer, wl_pointer_release);

        template<typename T>
        using wlPtr = std::unique_ptr<T, WlDestroy<T>>;

        using CompositorPtr = wlPtr<wl_compositor>;
        using ShmPtr        = wlPtr<wl_shm>;
        using WlBufferPtr   = wlPtr<wl_buffer>;
        using RegistryPtr   = wlPtr<wl_registry>;
        using PoolPtr       = wlPtr<wl_shm_pool>;
        using SurfacePtr    = wlPtr<wl_surface>;
        using CallbackPtr   = wlPtr<wl_callback>;
        using DisplayPtr    = wlPtr<wl_display>;
        using XdgSurfacePtr = wlPtr<xdg_surface>;
        using TopLevelPtr   = wlPtr<xdg_toplevel>;
        using ShellPtr      = wlPtr<xdg_wm_base>;
        using SeatPtr       = wlPtr<wl_seat>;
        using KeyboardPtr   = wlPtr<wl_keyboard>;
        using PointerPtr    = wlPtr<wl_pointer>;
      };
    };
  };
};

#endif // !OWL_PLATFORM_WAYLAND_PTR_H
