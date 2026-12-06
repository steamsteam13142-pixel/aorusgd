#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>

using namespace geode::prelude;

namespace {
    // Keep the pre-bypass interval for the current process, not across launches.
    bool bypassApplied = false;
    double previousInterval = 1.0 / 60.0;

    void applyFpsSetting() {
        auto director = CCDirector::sharedDirector();
        if (!director) return;
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("fps-bypass")) {
            if (!bypassApplied) {
                previousInterval = director->getAnimationInterval();
                bypassApplied = true;
            }
            auto fps = std::clamp<int64_t>(mod->getSettingValue<int64_t>("fps-target"), 30, 1000);
            director->setAnimationInterval(1.0 / static_cast<double>(fps));
        } else if (bypassApplied) {
            director->setAnimationInterval(previousInterval);
            bypassApplied = false;
        }
    }
}

// Apply persisted settings once the game has a director and its menu is ready.
class $modify(AorusMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        applyFpsSetting();
        return true;
    }
};

class $modify(AorusPlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        // Keep non-object deaths intact (for example, game-initiated resets).
        if (object && Mod::get()->getSettingValue<bool>("noclip")) return;
        PlayLayer::destroyPlayer(player, object);
    }
};

$execute {
    listenForSettingChanges<bool>("fps-bypass", [](bool) { applyFpsSetting(); });
    listenForSettingChanges<int64_t>("fps-target", [](int64_t) { applyFpsSetting(); });
}
