#pragma once

#include "sentry_combat.hpp"

#include <fuhgame/project/native_modules.hpp>

#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>

namespace nachtsignal {

/// Single gameplay-owned ECS state per active level. NativeState and the fixed
/// system share the same construction path, including the host input opt-in.
inline fuhgame::entity::Entity createDevice(fuhgame::entity::Registry& registry, const PulseDevice& device) {
    const auto handle = registry.create();
    registry.emplace<PulseDevice>(handle, device);
    registry.emplace<fuhgame::runtime::PointerCommands>(handle, fuhgame::runtime::PointerCommands{true});
    return handle;
}

inline PulseDevice shownDevice(const fuhgame::entity::Registry& registry) {
    PulseDevice result;
    registry.each<PulseDevice>([&](fuhgame::entity::Entity, const PulseDevice& device) { result = device; });
    return result;
}

namespace native_state_detail {
using Json = fuhglgraphics::io::Json;

inline Json number(double value) {
    Json result;
    result.type = Json::Type::Number;
    result.number = value;
    return result;
}

inline Json boolean(bool value) {
    Json result;
    result.type = Json::Type::Bool;
    result.boolean = value;
    return result;
}

inline Json string(const std::string& value) {
    Json result;
    result.type = Json::Type::String;
    result.str = value;
    return result;
}

inline Json object() {
    Json result;
    result.type = Json::Type::Object;
    return result;
}

inline double boundedNumber(const Json& value, double maximum, const char* field) {
    if (!value.isNumber() || !std::isfinite(value.number) || value.number < 0 || value.number > maximum)
        throw std::runtime_error(std::string("Invalid NACHTSIGNAL save field: ") + field);
    return value.number;
}

inline double integer(const Json& value, double maximum, const char* field) {
    const auto result = boundedNumber(value, maximum, field);
    if (std::floor(result) != result)
        throw std::runtime_error(std::string("Invalid NACHTSIGNAL integer: ") + field);
    return result;
}

inline std::string levelId(const fuhgame::entity::Registry& registry) {
    std::string result;
    registry.each<fuhgame::runtime::CurrentLevel>([&](fuhgame::entity::Entity, const fuhgame::runtime::CurrentLevel& level) {
        result = level.id;
    });
    return result;
}

inline bool encounter(const std::string& level) {
    return level == sentryLabId || level == signalRecoveryId;
}

/// The host delivers NPC feedback on the next native fixed tick. Never
/// snapshot a strike half-applied, nor an unbooked one-shot relay delta.
inline bool hasPendingEncounterEvents(const fuhgame::entity::Registry& registry) {
    using namespace fuhgame;
    bool pending = false;
    registry.each<runtime::Strike>([&](entity::Entity, const runtime::Strike& event) { pending |= event.id == sentryId; });
    registry.each<runtime::Hurt>([&](entity::Entity, const runtime::Hurt& event) { pending |= event.id == sentryId; });
    registry.each<runtime::Defeated>([&](entity::Entity, const runtime::Defeated& event) { pending |= event.id == sentryId; });
    registry.each<runtime::SpawnRequest>([&](entity::Entity, const runtime::SpawnRequest& event) { pending |= event.id == sentryId; });
    registry.each<runtime::DespawnRequest>([&](entity::Entity, const runtime::DespawnRequest& event) { pending |= event.id == sentryId; });
    registry.each<runtime::VariableRequest>([&](entity::Entity, const runtime::VariableRequest& event) {
        pending |= event.variable == relayUnlockedVariable;
    });
    return pending;
}
} // namespace native_state_detail

/// Only module-owned state belongs in this JSON object. The host already saves
/// player position, suit, mission rule variables, clock and level objects.
/// Current authored levels do not travel: on future level changes the device
/// carries over, while the other level's stationary encounter starts fresh.
inline bool saveNativeState(const fuhgame::entity::Registry& registry, bool leaving,
                            fuhglgraphics::io::Json& output, std::string& reason) {
    using namespace native_state_detail;
    reason.clear();
    if (!leaving && hasPendingEncounterEvents(registry)) return false; // retry next tick
    const auto level = levelId(registry);
    const auto device = shownDevice(registry).snapshot();
    Json state = object();
    state.obj["version"] = number(1);
    state.obj["level"] = string(level);
    auto& savedDevice = state.obj["device"] = object();
    savedDevice.obj["energy"] = number(device.energy);
    savedDevice.obj["recovery"] = number(device.recovery);
    savedDevice.obj["charge"] = number(device.charge);
    savedDevice.obj["emitted"] = number(device.emitted);
    if (encounter(level)) {
        const auto sentry = displayedSentry(registry);
        // A zero-health Hurt without Defeated is not yet a settled encounter.
        if (!leaving && !sentry.disabled && sentry.health <= 0.f) return false;
        auto& savedSentry = state.obj["sentry"] = object();
        savedSentry.obj["health"] = number(sentry.health);
        savedSentry.obj["requests"] = number(sentry.requests);
        savedSentry.obj["disabled"] = boolean(sentry.disabled);
    }
    output = std::move(state);
    return true;
}

/// Validate the entire versioned snapshot before creating anything. The host
/// catches a rejected snapshot and stops loading instead of silently healing,
/// duplicating an NPC, or accepting a corrupt device timer.
inline void loadNativeState(fuhgame::entity::Registry& registry, const fuhglgraphics::io::Json& state) {
    using namespace fuhgame;
    using namespace native_state_detail;
    if (!state.isObject() || integer(state.at("version"), 1, "version") != 1 ||
        !state.at("level").isString() || state.at("level").str.empty() || !state.at("device").isObject())
        throw std::runtime_error("Invalid NACHTSIGNAL save schema");
    const auto& savedDevice = state.at("device");
    PulseDevice device;
    const PulseDevice::Snapshot snapshot{
        static_cast<int>(integer(savedDevice.at("energy"), PulseDevice::capacity, "energy")),
        static_cast<int>(integer(savedDevice.at("recovery"), PulseDevice::recoveryTicks, "recovery")),
        static_cast<int>(integer(savedDevice.at("charge"), PulseDevice::chargeTicks, "charge")),
        static_cast<std::uint32_t>(integer(savedDevice.at("emitted"), std::numeric_limits<std::uint32_t>::max(), "emitted"))};
    if (!device.restore(snapshot)) throw std::runtime_error("Inconsistent NACHTSIGNAL device state");

    const auto savedLevel = state.at("level").str;
    SentryCombat sentry;
    if (encounter(savedLevel)) {
        const auto& savedSentry = state.at("sentry");
        if (!savedSentry.isObject() || !savedSentry.at("disabled").isBool())
            throw std::runtime_error("Invalid NACHTSIGNAL encounter");
        sentry.health = static_cast<float>(boundedNumber(savedSentry.at("health"), sentryHealth, "health"));
        sentry.requests = static_cast<unsigned>(integer(savedSentry.at("requests"), std::numeric_limits<unsigned>::max(), "requests"));
        sentry.disabled = savedSentry.at("disabled").boolean;
        if (sentry.disabled != (sentry.health == 0.f))
            throw std::runtime_error("Inconsistent NACHTSIGNAL encounter state");
    } else if (state.contains("sentry")) {
        throw std::runtime_error("Unexpected NACHTSIGNAL encounter");
    }
    createDevice(registry, device);
    if (encounter(savedLevel) && savedLevel == levelId(registry)) {
        const auto owner = registry.create();
        registry.emplace<SentryCombat>(owner, sentry);
        registry.emplace<runtime::EyeAim>(owner, runtime::EyeAim{pulseRange, {}});
        // A disabled guard is already absent. Never replay defeat, despawn or
        // the relay-unlock delta; the saved rule variable is host-owned.
        if (sentry.disabled) registry.emplace<SentryRequested>(registry.create(), SentryRequested{});
    }
}

} // namespace nachtsignal
