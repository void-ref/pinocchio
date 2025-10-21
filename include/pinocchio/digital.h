#ifndef _INCLUDE_GPIOLIB_DIGITAL_H
#define _INCLUDE_GPIOLIB_DIGITAL_H

#include "irq.h"
#include "typedefs.h"

namespace pinocchio {
    using LevelRepr = uint8_t;

    class GpioState {

    public:
        static GpioState const Low;
        static GpioState const High;

        constexpr GpioState() noexcept = default;
        constexpr explicit GpioState(LevelRepr state) noexcept
            : inner_(state) {
        }

        constexpr bool operator==(const GpioState &) const noexcept = default;
        constexpr bool operator!=(const GpioState &) const noexcept = default;
        constexpr bool operator>(const GpioState &) const noexcept  = default;
        constexpr bool operator>=(const GpioState &) const noexcept = default;
        constexpr bool operator<(const GpioState &) const noexcept  = default;
        constexpr bool operator<=(const GpioState &) const noexcept = default;

        explicit constexpr operator LevelRepr() const noexcept {
            return static_cast<LevelRepr>(inner_);
        }
        constexpr GpioState operator~() const noexcept {
            return !*this;
        }
        constexpr GpioState operator!() const noexcept {
            return GpioState(!static_cast<LevelRepr>(inner_));
        }
        constexpr bool as_bool() const noexcept {
            return static_cast<bool>(inner_);
        }
        constexpr uint8_t as_u8() const noexcept {
            return static_cast<uint8_t>(inner_);
        }
        constexpr LevelRepr as_level_repr() const noexcept {
            return static_cast<LevelRepr>(inner_);
        }

    private:
        const LevelRepr inner_;
    };
    constexpr GpioState const GpioState::Low  = GpioState(0);
    constexpr GpioState const GpioState::High = GpioState(1);

} // namespace gpiolib

#endif /* _INCLUDE_GPIOLIB_DIGITAL_H */
