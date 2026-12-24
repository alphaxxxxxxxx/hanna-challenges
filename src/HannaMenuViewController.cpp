#include "HannaMenuViewController.hpp"
#include "hanna/Challenge.hpp"
#include "hanna/Hud.hpp"
#include "main.hpp"
#include "bsml/shared/BSML-Lite.hpp"
#include "HMUI/CurvedTextMeshPro.hpp"
#include "UnityEngine/Transform.hpp"
#include <string>
DEFINE_TYPE(HannaChallenge, HannaMenuViewController)
namespace {
std::string BuildHannaMenuText() {
    const auto& state = hanna::GetState();
    std::string result = "Victories: " + std::to_string(state.wins) + "\n";
    result += "Permanent constraints: " + std::to_string(state.constraints.size()) + "/4\n\n";
    if (state.constraints.empty()) result += "No constraint unlocked yet.\nBeat Hanna to unlock the first one.";
    else {
        result += "Unlocked constraints:\n";
        for (const auto constraint : state.constraints) {
            result += "- ";
            result += hanna::ConstraintName(constraint);
            result += "\n";
        }
    }
    result += "\n";
    if (state.hasLastResult) {
        result += state.lastResultWon ? "Hanna: >:(  You won!\n" : "Hanna: :3  Hanna won this round.\n";
        result += "Your final accuracy: " + std::to_string(static_cast<int>(state.playerAccuracy)) + "%\n";
    } else if (state.hasLiveAccuracy) {
        result += "Live accuracy: " + std::to_string(static_cast<int>(state.playerAccuracy)) + "%\n";
        result += "Hanna: >w< (65%)";
    } else {
        result += "Hanna: >w< (65%)\nNo completed duel yet.";
    }
    return result;
}
}
void HannaChallenge::HannaMenuViewController::DidActivate(bool firstActivation) {
    if (!firstActivation) return;
    auto container = BSML::Lite::CreateScrollableSettingsContainer(this)->get_transform();
    BSML::Lite::CreateToggle(container, "Challenge Hanna", hanna::GetState().duelEnabled,
        [](bool enabled) {
            hanna::SetDuelEnabled(enabled, getConfig());
            if (!enabled) hanna::SetHudEnabled(false);
        });
    auto duel = BSML::Lite::CreateText(container,
        "HANNA'S CHALLENGE\n\nYOU                         HANNA\nPLAYER                    >w<\n\nYOUR TARGET: 65%      HANNA: 65%",
        TMPro::FontStyles::Bold, 4.0f, {0, 0}, {0, 0});
    duel->set_enableWordWrapping(true);
    auto status = BSML::Lite::CreateText(container, BuildHannaMenuText(), TMPro::FontStyles::Normal,
                                         3.2f, {0, 0}, {0, 0});
    status->set_enableWordWrapping(true);
}
void HannaChallenge::HannaMenuViewController::DidActivate2(bool firstActivation, bool addedToHierarchy,
                                                            bool screenSystemEnabling) {
    if (firstActivation) DidActivate(true);
}
