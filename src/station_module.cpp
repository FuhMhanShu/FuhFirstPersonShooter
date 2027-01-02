#include "station_module.hpp"
#include "pulse_device.hpp"
#include "station_models.hpp"
#include "station_lighting.hpp"
#include "sentry_model.hpp"
#include "sentry_presence.hpp"
#include "sentry_combat.hpp"

#include "device_feedback.hpp"
#include "device_reticle.hpp"
#include "device_model.hpp"

#include <fuhgame/runtime/spawn.hpp>
#include <fuhgame/runtime/game_sounds.hpp>
#include <fuhgame/runtime/texts.hpp>

#include <string>
#include <utility>
#include <vector>

namespace nachtsignal {
namespace {
using namespace fuhgame;

/// Single gameplay-owned ECS state per active level; never retain an entity
/// handle or component pointer across structural edits or level changes.
PulseDevice shownDevice(const entity::Registry& registry) {
    PulseDevice result;
    registry.each<PulseDevice>([&](entity::Entity, const PulseDevice& device) { result = device; });
    return result;
}

void tickDevice(entity::Registry& registry) {
    prepareSentryCombat(registry);
    consumeSentryFeedback(registry);
    entity::Entity deviceEntity{};
    if (!registry.each<PulseDevice>([&](entity::Entity handle, PulseDevice&) { deviceEntity = handle; })) {
        deviceEntity = registry.create();
        registry.emplace<PulseDevice>(deviceEntity, PulseDevice{});
        // Request the host's captured primary-button command for this level.
        registry.emplace<runtime::PointerCommands>(deviceEntity, runtime::PointerCommands{true});
    }
    // The device is currently the sole game command consumer. The host
    // already processed built-in input; discard unhandled commands so that
    // moving through the level never accumulates ECS entities.
    std::vector<std::pair<entity::Entity, std::string>> commands;
    registry.each<runtime::Command>([&](entity::Entity handle, const runtime::Command& command) {
        commands.emplace_back(handle, command.name);
    });
    std::vector<DeviceCue> cues;
    if (auto* device = registry.get<PulseDevice>(deviceEntity)) {
        cues.push_back(advanceDevice(*device)); // native systems run at the engine's fixed cadence
        for (const auto& command : commands)
            cues.push_back(requestDeviceCommand(*device, command.second));
    }
    // Never retain an ECS component pointer across structural edits. The
    // audio host consumes these requests after the native tick.
    for (const auto& command : commands) registry.destroy(command.first);
    for (const auto cue : cues) {
        emitSentryStrike(registry, cue);
        if (const char* name = cueName(cue))
            registry.emplace<runtime::PlaySound>(registry.create(), runtime::PlaySound{name, "", std::nullopt});
    }
}

std::string status(const PulseDevice& device) {
    if (device.chargeRemaining()) return runtime::text("device.charging");
    if (device.recoveryRemaining()) return runtime::text("device.recovering");
    if (!device.energy()) return runtime::text("device.empty");
    return runtime::text("device.ready");
}
} // namespace

fuhgame::project::NativeModule stationModule() {
    using namespace fuhgame;
    project::NativeModule module;
    module.id = "native.nachtsignal";
    module.models = [] {
        return std::vector<project::ModelMesh>{stationTerminal(), stationBulkhead(), stationSentry(),
            stationSentryShutdown(), stationPortalHeader(), deviceModel()};
    };
    module.systems.push_back({{"nachtsignal.device", entity::Phase::Fixed, 0,
        {entity::ComponentAccess::write<PulseDevice>(), entity::ComponentAccess::write<runtime::Command>(),
         entity::ComponentAccess::write<runtime::PointerCommands>(),
         entity::ComponentAccess::write<runtime::PlaySound>(),
         entity::ComponentAccess::read<runtime::CurrentLevel>(), entity::ComponentAccess::write<SentryCombat>(),
         entity::ComponentAccess::write<runtime::EyeAim>(), entity::ComponentAccess::write<runtime::Strike>(),
         entity::ComponentAccess::write<runtime::Hurt>(), entity::ComponentAccess::write<runtime::Defeated>(),
         entity::ComponentAccess::write<runtime::DespawnRequest>(),
         entity::ComponentAccess::write<runtime::VariableRequest>()}},
        [](entity::Registry& registry, const entity::SystemStep&) { tickDevice(registry); }});
    module.systems.push_back({{"nachtsignal.lighting", entity::Phase::Fixed, 1,
        {entity::ComponentAccess::read<runtime::CurrentLevel>(),
         entity::ComponentAccess::write<StationLightingInitialized>(),
         entity::ComponentAccess::write<runtime::Lamp>()}},
        [](entity::Registry& registry, const entity::SystemStep&) { initializeStationLighting(registry); }});
    module.systems.push_back({{"nachtsignal.sentry", entity::Phase::Fixed, 2,
        {entity::ComponentAccess::read<runtime::CurrentLevel>(),
         entity::ComponentAccess::write<SentryRequested>(),
         entity::ComponentAccess::write<runtime::SpawnRequest>()}},
        [](entity::Registry& registry, const entity::SystemStep&) { requestStationSentry(registry); }});
    // Native readout stays machine-readable for the scripted Player smoke test.
    module.readout = [](const entity::Registry& registry) {
        const auto device = shownDevice(registry);
        const auto sentry = displayedSentry(registry);
        std::size_t lights = 0;
        registry.each<runtime::Lamp>([&](entity::Entity, const runtime::Lamp&) { ++lights; });
        return std::vector<std::string>{"Pulse energy=" + std::to_string(device.energy()) +
            " emitted=" + std::to_string(device.emitted()) + " charging=" + std::to_string(device.chargeRemaining() > 0),
            "Device pose frame=" + std::to_string(devicePoseFrame(device)) +
            " recovery=" + std::to_string(device.recoveryRemaining()) + " charge=" + std::to_string(device.chargeRemaining()),
            "Station lights=" + std::to_string(lights),
            "Sentry requests=" + std::to_string(sentry.requests) + " health=" +
            std::to_string(static_cast<int>(sentry.health)) + " disabled=" + std::to_string(sentry.disabled)};
    };
    module.hud = [](const entity::Registry& registry) {
        const auto device = shownDevice(registry);
        hud::GameHud display;
        display.accent = {.28f, .82f, .90f};
        display.style.compact = true;
        display.reticle = deviceReticle();
        display.viewModel = deviceViewModel(device);
        // The level rule owns suit integrity; resolveHud reads that variable
        // directly, never a second prediction in the native module.
        if (currentLevelIs(registry, signalRecoveryId)) {
            display.stocks.push_back({"suit-integrity", 4.0, {{0.0, "suit-shield"}},
                "/4 " + runtime::text("mission.suit")});
            // Persistent mission progress is resolved from the actual level
            // variable, not a second counter in the module.
            display.stocks.push_back({"mission-stage", 0.0, {{0.0, "signal-task"}},
                "/5 " + runtime::text("mission.progress")});
        }
        display.style.panel = {.025f, .05f, .07f, .9f};
        display.style.highlight = {.19f, .72f, .78f, 1.f};
        display.meters.push_back({"cell", runtime::text("device.energy"),
            std::to_string(device.energy()) + "/" + std::to_string(PulseDevice::capacity),
            float(device.energy()) / PulseDevice::capacity, std::nullopt, {}});
        const auto sentry = displayedSentry(registry);
        display.info = hud::HudInfo{"cell", sentry.disabled ? runtime::text("device.sentry-disabled") :
            runtime::text("device.name") + " " + status(device),
            runtime::text("device.controls"), -1.f, "", -1.f};
        return display;
    };
    module.hudPictures = [] {
        return std::vector<hud::HudPicture>{hud::HudPainter()
            .polygon({{.24f,.20f},{.76f,.20f},{.76f,.82f},{.24f,.82f}}, {.28f,.47f,.52f},.05f)
            .polygon({{.36f,.28f},{.64f,.28f},{.64f,.73f},{.36f,.73f}}, {.24f,.84f,.85f},.02f)
            .stroke({.5f,.07f},{.5f,.2f},.08f,{.6f,.7f,.72f}).picture("cell"),
            deviceReticlePicture(),
            hud::HudPainter()
                .polygon({{.18f,.18f},{.50f,.08f},{.82f,.18f},{.78f,.62f},{.50f,.88f},{.22f,.62f}},
                         {.21f,.54f,.56f},.035f)
                .polygon({{.32f,.29f},{.68f,.29f},{.68f,.47f},{.50f,.68f},{.32f,.47f}},
                         {.68f,.93f,.86f},.015f).picture("suit-shield"),
            hud::HudPainter()
                .polygon({{.5f,.08f},{.88f,.5f},{.5f,.92f},{.12f,.5f}}, {.28f,.47f,.52f},.035f)
                .polygon({{.5f,.25f},{.75f,.5f},{.5f,.75f},{.25f,.5f}}, {.68f,.93f,.86f},.015f)
                .stroke({.5f,.35f},{.5f,.65f},.08f,{.12f,.30f,.32f}).picture("signal-task")};
    };
    return module;
}

} // namespace nachtsignal
