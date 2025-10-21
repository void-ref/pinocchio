#ifndef _INCLUDE_GPIOLIB_IRQ_H
#define _INCLUDE_GPIOLIB_IRQ_H

#include <memory>
#include <unordered_map>

#include <Arduino.h>

#include "port.h"
#include "typedefs.h"

namespace pinocchio {
    enum class Edge {
        Rising  = RISING,
        Falling = FALLING,
        Either  = CHANGE,
    };

    struct DigitalInterruptContext {
        Edge          edge;
        PinRepr       pin;
        InterruptRepr interrupt;
    };

    // TODO - this needs a bit of rework for mux'd up interrupt lines such as with STM32s
    class DigitalInterrupt {
        //? I saw a lovely non-allocating generic function wrapper the other day...
        using CbFnType = std::function<void(DigitalInterruptContext)>;

        struct RegisteredCallback {
            CbFnType      fn;
            Edge          edge;
            InterruptRepr interrupt;
            PinRepr       pin;
        };

    public:
        DigitalInterrupt() = delete;
        constexpr DigitalInterrupt(PinRepr pin) noexcept
            : _interrupt(digitalPinToInterrupt(pin)),
              _pin(pin) {
        }

        DigitalInterrupt &on_rising_edge(CbFnType fn);
        DigitalInterrupt &on_falling_edge(CbFnType fn);
        DigitalInterrupt &on_either_edge(CbFnType fn);
        DigitalInterrupt &callback(CbFnType fn, Edge edge);
        DigitalInterrupt &unhook() noexcept;

    private:
        static std::unordered_map<InterruptRepr, std::unique_ptr<RegisteredCallback>> _registry;

        const InterruptRepr _interrupt;
        const PinRepr       _pin;

        std::unique_ptr<RegisteredCallback> &store_cb(CbFnType &&fn);

        static void IRAM_ATTR common_isr(void *ctx__) noexcept;
    };

} // namespace gpiolib

#endif /* _INCLUDE_GPIOLIB_IRQ_H */
