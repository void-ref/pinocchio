#ifndef _INCLUDE_GPIOLIB_GPIO_H
#define _INCLUDE_GPIOLIB_GPIO_H

#include <Arduino.h>
#include <cstdint>
#include <memory>
#include <unordered_map>

#include "digital.h"
#include "typedefs.h"

namespace pinocchio {

    enum class PinMode : uint8_t {
        Input           = INPUT,
        Output          = OUTPUT,
        Pullup          = PULLUP,
        InputPullup     = INPUT_PULLUP,
        Pulldown        = PULLDOWN,
        InputPulldown   = INPUT_PULLDOWN,
        OpenDrain       = OPEN_DRAIN,
        OutputOpenDrain = OUTPUT_OPEN_DRAIN,
        Analog          = ANALOG,
    };

    class Pin {
    public:
        constexpr Pin() noexcept
            : pin_(0) {
        }
        constexpr Pin(const PinRepr pin_number) noexcept
            : pin_(pin_number) {
        }

        constexpr PinRepr pin() const noexcept {
            return pin_;
        }

        [[nodiscard]]
        constexpr DigitalInterrupt interrupt() const noexcept {
            return DigitalInterrupt(pin_);
        }
        Pin set_mode(PinMode mode) const noexcept {
            pinMode(pin_, static_cast<uint8_t>(mode));
            return *this;
        }

        [[nodiscard]]
        GpioState read() const {
            return GpioState(static_cast<LevelRepr>(digitalRead(pin_)));
        }

        [[nodiscard]]
        bool is_low() const noexcept {
            return read() == GpioState::Low;
        }
        [[nodiscard]]
        bool is_high() const noexcept {
            return read() == GpioState::High;
        }

        Pin write(GpioState value) noexcept {
            digitalWrite(pin_, value.as_u8());
            return *this;
        }
        Pin low() noexcept {
            return write(GpioState::Low);
        }
        Pin high() noexcept {
            return write(GpioState::High);
        }
        Pin toggle() noexcept {
            return write(!read());
        }

    private:
        PinRepr pin_;
    };

} // namespace pinocchio

#endif /* _INCLUDE_GPIOLIB_GPIO_H */
