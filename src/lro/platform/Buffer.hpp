#ifndef  OWL_GFX_BUFFER_H
#define OWL_GFX_BUFFER_H

//std
#include <cerrno>       // errno
#include <cstddef>      // std::size_t
#include <cstring>      // std::memcpy
#include <stdexcept>    // std::runtime_error
#include <system_error> // std::system_error, std::system_category

// unix
#include <sys/mman.h>  // memfd_create, mmap, PROT_READ, PROT_WRITE, MFD_CLOEXEC, MAP_SHARED, MAP_FAILED, munmap
#include <sys/types.h> // off_t
#include <unistd.h>    // ftruncate, close

// wayland
// WL_SHM_FORMAT_XRGB8888, wl_buffer_listener, wl_shm_create_pool, wl_shm_pool_create_buffer, wl_buffer_add_listener
// wl_buffer
#include <wayland-client-protocol.h>

//owl
#include <lro/core/DataType.hpp>
#include <lro/gfx/BGRA.hpp>
#include "State.hpp"
#include "WaylandPtr.hpp"

namespace owl {
  namespace platform {
    extern wl_buffer_listener buffer_listener;

    using namespace core::DataType;
    using namespace wl::DataType;

    struct Buffer {
      ui32        width;
      ui32        height;
      std::size_t size{ 0 };
      bool        isBusy{ false };
      gfx::BGRA*  data{ nullptr };
      WlBufferPtr buffer;

      static int create_shm_file(std::size_t size) {
        const int fd{ memfd_create("wl_shm", MFD_CLOEXEC) };
        if (fd < 0) {
          throw std::system_error{ errno, std::system_category(), "Failed to create memory-mapped" };
        }

        if (ftruncate(fd, static_cast<off_t>(size)) < 0) {
          const int err{ errno };
          close(fd);
          throw std::system_error{ err, std::system_category(), "Failed to ftruncate memory-mapped" };
        }

        return fd;
      }

      static std::size_t computeSize(ui32 w, ui32 h) noexcept {
        return static_cast<std::size_t>(w) * h * gfx::BGRA::size();
      }

      Buffer(const Buffer&) = delete;
      Buffer& operator=(const Buffer&) = delete;

      Buffer(platform::State& state, ui32 width, ui32 height)
        : width{ width }, height{ height }, size{ computeSize(width, height) } {
        const i32 fd{ create_shm_file(size) };
        void* rawData{ mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0) };

        if (rawData == MAP_FAILED) {
          throw std::runtime_error{ "[ERROR]: Failed to mmap file" };
        }

        PoolPtr pool{ wl_shm_create_pool(state.global.shm.get(), fd, size) };
        buffer.reset(
          wl_shm_pool_create_buffer(
            pool.get(),
            0,
            static_cast<i32>(width),
            static_cast<i32>(height),
            static_cast<i32>(width * gfx::BGRA::size()),
            WL_SHM_FORMAT_XRGB8888)
        );
        if (!buffer) {
          munmap(rawData, size);
          throw std::runtime_error{ "[ERROR]: Failed to create wl_buffer" };
        }

        data = static_cast<gfx::BGRA*>(rawData);
        wl_buffer_add_listener(buffer.get(), &buffer_listener, this);
        close(fd);
      }
      ~Buffer() {
        munmap(data, size);;
      }

      void DrawPixel(ui32 x, ui32 y, gfx::BGRA color) {
        if (x >= width || y >= height) return;

        const std::size_t offset{ static_cast<std::size_t>(y) * width + x };
        std::memcpy(data + offset, &color, gfx::BGRA::size());
      }
    };

    inline wl_buffer_listener buffer_listener {
      .release = [](void* data, struct wl_buffer*) {
        static_cast<Buffer*>(data)->isBusy = false;
      }
    };
  };
};

#endif //!OWL_GFX_BUFFER_H
