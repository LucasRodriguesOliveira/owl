#ifndef OWL_H
#define OWL_H

#include "core/DataType.hpp"
#include "platform/State.hpp"
#include "platform/Window.hpp"

namespace owl {
  void Run(const core::DataType::ui32 width, const core::DataType::ui32 height, const auto& Fn) {
    platform::State state;
    state.PopulateGlobals();

    platform::Window window{ state, width, height };

    while (window.BeginFrame()) {
      Fn(window);

      window.Present();
    }
  }
};

#endif //! OWL_H
