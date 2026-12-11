#ifndef OWL_GFX_BGRA_H
#define OWL_GFX_BGRA_H

#include "core/DataType.hpp"

namespace owl {
  namespace gfx {
    constexpr core::DataType::ui8 MIN{ 0 };
    constexpr core::DataType::ui8 MAX{ 0xFF };

    struct BGRA{
      core::DataType::ui8 B{};
      core::DataType::ui8 G{};
      core::DataType::ui8 R{};
      core::DataType::ui8 A{};

       [[ nodiscard ]] constexpr static std::size_t size() noexcept {
        return sizeof(BGRA);
      }
    };

    static_assert(sizeof(BGRA) == 4, "BGRA MUST be exactly 4 bytes long");

    constexpr BGRA COLOR_RED{ .R = MAX, .A = MAX };
    constexpr BGRA COLOR_GREEN{ .G = MAX, .A = MAX };
    constexpr BGRA COLOR_BLUE{ .B = MAX, .A = MAX };
    constexpr BGRA COLOR_BLACK{ MIN, MIN, MIN, MAX };
    constexpr BGRA COLOR_WHITE{ MAX, MAX, MAX, MAX };
    constexpr BGRA COLOR_LGRAY{ 200, 200, 200, MAX };
    constexpr BGRA COLOR_DGRAY{ 100, 100, 100, MAX };
  };
};

#endif //!OWL_GFX_BGRA_H
