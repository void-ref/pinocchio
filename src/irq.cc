#include "pinocchio/irq.h"

using namespace pinocchio;

DigitalInterrupt &DigitalInterrupt::on_rising_edge(CbFnType fn) {
    return callback(fn, Edge::Rising);
}
DigitalInterrupt &DigitalInterrupt::on_falling_edge(CbFnType fn) {
    return callback(fn, Edge::Falling);
}
DigitalInterrupt &DigitalInterrupt::on_either_edge(CbFnType fn) {
    return callback(fn, Edge::Either);
}
DigitalInterrupt &DigitalInterrupt::callback(CbFnType fn, Edge edge) {
    unhook();
    // ! callback must be unhooked at this point to prevent races on static junk
    RegisteredCallback *hello = store_cb(std::move(fn)).get();

    // FIXME - this function is only available for esp32
    attachInterruptArg(
        _interrupt, common_isr, static_cast<void *>(hello), static_cast<uint32_t>(edge)
    );
    return *this;
}

//* yes, the return type is correct.
std::unique_ptr<DigitalInterrupt::RegisteredCallback> &DigitalInterrupt::store_cb(CbFnType &&fn) {
    using uptr               = std::unique_ptr<RegisteredCallback>;
    RegisteredCallback *info = new RegisteredCallback;
    info->fn                 = std::move(fn);
    info->interrupt          = _interrupt;
    info->pin                = _pin;

    std::pair<InterruptRepr, uptr> asdfernfnxckciuv =
        std::make_pair(_interrupt, std::unique_ptr<RegisteredCallback>(info));
    std::pair<decltype(_registry)::iterator, bool> pair_ =
        _registry.insert(std::move(asdfernfnxckciuv));
    return pair_.first->second;
}
DigitalInterrupt &DigitalInterrupt::unhook() noexcept {
    decltype(_registry)::iterator it = _registry.find(_interrupt);
    if (it != _registry.end()) {
        detachInterrupt(it->second->interrupt);
    }
    return *this;
}

void IRAM_ATTR DigitalInterrupt::common_isr(void *ctx__) noexcept {
    // lol
    RegisteredCallback *ctx_ = static_cast<RegisteredCallback *>(ctx__);

    DigitalInterruptContext ctx;
    ctx.edge      = ctx_->edge;
    ctx.interrupt = ctx_->interrupt;
    ctx.pin       = ctx_->pin;
    ctx_->fn(ctx);
}
