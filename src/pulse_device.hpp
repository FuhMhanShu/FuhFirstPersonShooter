#pragma once

#include <algorithm>
#include <cstdint>
#include <limits>

namespace nachtsignal {

/// Game-owned, deliberately fictional energy device. Counts fixed simulation
/// ticks (60 Hz); it has no dependency on rendering, input devices, or physics.
/// A later host adapter will convert an accepted pulse into a world interaction.
class PulseDevice {
public:
    static constexpr int capacity = 6;
    static constexpr int recoveryTicks = 12;
    static constexpr int chargeTicks = 54;

    enum class PulseResult { Emitted, Recovering, Charging, Empty };
    enum class ChargeResult { Started, AlreadyCharging, Full, Recovering };

    int energy() const noexcept { return energy_; }
    int recoveryRemaining() const noexcept { return recoveryRemaining_; }
    int chargeRemaining() const noexcept { return chargeRemaining_; }
    std::uint32_t emitted() const noexcept { return emitted_; }

    /// Consume energy only when an actual game pulse is accepted. Repeated
    /// presses within a recovery/charge interval never consume extra energy.
    PulseResult pulse() noexcept {
        if (chargeRemaining_ > 0) return PulseResult::Charging;
        if (recoveryRemaining_ > 0) return PulseResult::Recovering;
        if (energy_ == 0) return PulseResult::Empty;
        --energy_;
        recoveryRemaining_ = recoveryTicks;
        if (emitted_ < std::numeric_limits<std::uint32_t>::max()) ++emitted_;
        return PulseResult::Emitted;
    }

    /// Charging is explicit. Starting twice cannot prolong or skip charging.
    ChargeResult beginCharge() noexcept {
        if (chargeRemaining_ > 0) return ChargeResult::AlreadyCharging;
        if (energy_ == capacity) return ChargeResult::Full;
        if (recoveryRemaining_ > 0) return ChargeResult::Recovering;
        chargeRemaining_ = chargeTicks;
        return ChargeResult::Started;
    }

    /// No time can be banked. Energy is restored exactly at the charge
    /// boundary; advancing an idle device never changes the resource count.
    void advance(int ticks = 1) noexcept {
        if (ticks <= 0) return;
        recoveryRemaining_ -= std::min(recoveryRemaining_, ticks);
        if (chargeRemaining_ > 0) {
            chargeRemaining_ -= std::min(chargeRemaining_, ticks);
            if (chargeRemaining_ == 0) energy_ = capacity;
        }
    }

private:
    int energy_ = capacity;
    int recoveryRemaining_ = 0;
    int chargeRemaining_ = 0;
    std::uint32_t emitted_ = 0;
};

} // namespace nachtsignal
