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

    /// Persist only the simulation values, never derived presentation or input.
    struct Snapshot {
        int energy = capacity;
        int recovery = 0;
        int charge = 0;
        std::uint32_t emitted = 0;
    };

    Snapshot snapshot() const noexcept { return {energy_, recoveryRemaining_, chargeRemaining_, emitted_}; }

    /// Reject impossible states before touching the current device. All
    /// accepted snapshots continue at the same fixed-tick boundary.
    bool restore(const Snapshot& saved) noexcept {
        if (saved.energy < 0 || saved.energy > capacity ||
            saved.recovery < 0 || saved.recovery > recoveryTicks ||
            saved.charge < 0 || saved.charge > chargeTicks ||
            (saved.recovery && saved.charge) ||
            (saved.energy == capacity && (saved.recovery || saved.charge)) ||
            saved.emitted < static_cast<std::uint32_t>(capacity - saved.energy))
            return false;
        energy_ = saved.energy;
        recoveryRemaining_ = saved.recovery;
        chargeRemaining_ = saved.charge;
        emitted_ = saved.emitted;
        return true;
    }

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
