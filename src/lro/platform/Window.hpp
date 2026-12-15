#ifndef OWL_PLATFORM_WINDOW_H
#define OWL_PLATFORM_WINDOW_H

//std
#include <vector>    // std::vector<T>, std::erase_if
#include <array>     // std::array<T, N>
#include <memory>    // std::unique_ptr, std::move, std::make_unique
#include <stdexcept> // std::runtime_error
#include <utility>

// wayland
#include <wayland-util.h> // wl_array
// wl_callback_listener, wl_compositor_create_surface, wl_surface_commit, wl_surface_frame, wl_callback_add_listener
// wl_surface_attach, wl_surface_damage_buffer, wl_callback
#include <wayland-client-protocol.h>
// xdg_surface_listener, xdg_toplevel_listener, xdg_wm_base_get_xdg_surface, xdg_surface_get_toplevel
// xdg_surface_add_listener, xdg_toplevel_add_listener, xdg_surface, xdg_surface_ack_configure
// xdg_toplevel
#include <xdg/xdg-shell.h>

// owl
#include <lro/core/DataType.hpp>
#include <lro/gfx/BGRA.hpp>
#include "WaylandPtr.hpp"
#include "State.hpp"
#include "Buffer.hpp"

namespace owl {
  namespace platform {
    extern xdg_surface_listener surface_listener;
    extern xdg_toplevel_listener topLevel_listener;
    extern wl_callback_listener frame_listener;

    using namespace core::DataType;
    using namespace wl::DataType;

    struct Window {
      State& state;
      ui32 width{};
      ui32 height{};
      ui32 pendingWidth{};
      ui32 pendingHeight{};
      bool shouldClose{ false };
      bool isConfigured{ false };
      bool isFrameReady{ false };

      std::array<std::unique_ptr<Buffer>, 2> buffers;
      std::vector<std::unique_ptr<Buffer>> retiredBuffers;
      Buffer* frameBuffer{ nullptr };

      SurfacePtr surface;
      XdgSurfacePtr xdgSurface;
      TopLevelPtr topLevel;
      CallbackPtr frameCallback;

      Window(const Window&) = delete;
      Window& operator=(const Window&) = delete;

      Window(State& state, ui32 width, ui32 height)
        : state{ state }, width{ width }, height{ height }, pendingWidth{ width }, pendingHeight{ height } {
        createBuffers();

        surface.reset(wl_compositor_create_surface(state.global.compositor.get()));
        if (!surface) {
          throw std::runtime_error{ "[ERROR]: Failed to create wl_surface" };
        }

        xdgSurface.reset(xdg_wm_base_get_xdg_surface(state.global.shell.get(), surface.get()));
        if (!xdgSurface) {
          throw std::runtime_error{ "[ERROR]: Failed to create xdg_surface" };
        }

        topLevel.reset(xdg_surface_get_toplevel(xdgSurface.get()));
        if (!topLevel) {
          throw std::runtime_error{ "[ERROR]: Failed to get topLevel" };
        }

        xdg_surface_add_listener(xdgSurface.get(), &surface_listener, this);
        xdg_toplevel_add_listener(topLevel.get(), &topLevel_listener, this);

        wl_surface_commit(surface.get());

        while (!isConfigured) {
          state.Dispatch();
        }

        isFrameReady = true;
      }

      bool BeginFrame() {
        auto freeBuffer = [this]() -> platform::Buffer* {
          for (auto& buffer : buffers) {
            if (!buffer->isBusy) {
              return buffer.get();
            }
          }

          return nullptr;
        };

        while(!shouldClose && !(isFrameReady && freeBuffer())) {
          state.Dispatch();
        }

        if (shouldClose) {
          return false;
        }

        std::erase_if(retiredBuffers, [](const auto& buffer) { return !buffer->isBusy; });

        frameBuffer = freeBuffer();
        return true;
      }

      void Present() {
        isFrameReady = false;
        frameCallback.reset(wl_surface_frame(surface.get()));
        wl_callback_add_listener(frameCallback.get(), &frame_listener, this);

        wl_surface_attach(surface.get(), frameBuffer->buffer.get(), 0, 0);
        wl_surface_damage_buffer(surface.get(), 0, 0, static_cast<i32>(width), static_cast<i32>(height));

        frameBuffer->isBusy = true;

        wl_surface_commit(surface.get());

        frameBuffer = nullptr;

        state.input.Clear();
      }

      void ApplyResize() {
        if (pendingHeight == height && pendingWidth == width) {
          return;
        }

        width  = pendingWidth;
        height = pendingHeight;
        createBuffers();
      }

      void Close() noexcept {
        shouldClose = true;
      }

      void Draw(ui32 x, ui32 y, gfx::BGRA color) {
        if (!frameBuffer) {
          return;
        }

        frameBuffer->DrawPixel(x, y, color);
      }

      void Resize(ui32 w, ui32 h) {
        if (w > 0) {
          pendingWidth = w;
        }

        if (h > 0) {
          pendingHeight = h;
        }
      }

      Input& GetInput() noexcept { return state.input; }

    private:
      void createBuffers() {
        for (auto& buffer : buffers) {
          if (buffer) {
            retiredBuffers.push_back(std::move(buffer));
          }

          buffer = std::make_unique<platform::Buffer>(state, width, height);
        }

        frameBuffer = nullptr;
      }
    };

    inline xdg_surface_listener surface_listener {
      .configure = [](void* data, struct xdg_surface* surface, ui32 serial) {
        // resize
        Window* window{ static_cast<Window*>(data) };
        xdg_surface_ack_configure(surface, serial);

        window->isConfigured = true;
        window->ApplyResize();
      }
    };

    inline xdg_toplevel_listener topLevel_listener {
      .configure = [](void* data, struct xdg_toplevel*, i32 width, i32 height, struct wl_array*) {
        Window* window{ static_cast<Window*>(data) };
        window->Resize(width, height);
      },

      .close = [](void* data, struct xdg_toplevel*) {
        // close the window
        static_cast<Window*>(data)->Close();
      },

      .configure_bounds = [](void*, struct xdg_toplevel*, i32, i32) {},
      .wm_capabilities  = [](void*, struct xdg_toplevel*, struct wl_array*) {}
    };

    inline wl_callback_listener frame_listener {
      .done = [](void* data, wl_callback*, ui32) {
        Window* window{ static_cast<Window*>(data) };
        window->frameCallback.reset();
        window->isFrameReady = true;
      }
    };
  };
};

#endif //!OWL_PLATFORM_WINDOW_H
