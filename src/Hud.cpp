#include "hanna/Hud.hpp"
#include "hanna/Challenge.hpp"
#include "bsml/shared/BSML/FloatingScreen/FloatingScreen.hpp"
#include "bsml/shared/BSML-Lite.hpp"
#include "HMUI/CurvedTextMeshPro.hpp"
#include "UnityEngine/Quaternion.hpp"
#include "UnityEngine/Vector2.hpp"
#include "UnityEngine/Vector3.hpp"
#include "beatsaber-hook/shared/utils/typedefs-wrappers.hpp"
#include <string>

namespace hanna {
namespace {
SafePtrUnity<BSML::FloatingScreen> hudScreen;
SafePtrUnity<HMUI::CurvedTextMeshPro> hudText;

std::string BuildHudText() {
    const auto& state = GetState();
    std::string text = "HANNA'S CHALLENGE\n";
    text += "YOU                         HANNA\n";
    text += std::to_string(static_cast<int>(state.playerAccuracy)) + "%";
    text += "                         65%\n";
    text += "PLAYER                    >w<";
    return text;
}

void EnsureHud() {
    if (hudScreen.isAlive() && hudText.isAlive()) return;

    hudScreen = BSML::FloatingScreen::CreateFloatingScreen(
        UnityEngine::Vector2(58.0f, 22.0f),
        false,
        UnityEngine::Vector3(0.0f, 1.65f, 2.5f),
        UnityEngine::Quaternion::Euler(0.0f, 180.0f, 0.0f),
        0.0f,
        true
    );
    if (!hudScreen.isAlive()) return;

    hudScreen->get_gameObject()->set_name("HannasChallenge_DuelHUD");
    auto* text = BSML::Lite::CreateText(
        hudScreen->get_transform(),
        BuildHudText(),
        TMPro::FontStyles::Bold,
        3.4f,
        {0, 0},
        {0, 0}
    );
    if (text) {
        text->set_enableWordWrapping(true);
        hudText = text;
    }
}
}

void UpdateHud() {
    EnsureHud();
    if (hudText.isAlive()) hudText->set_text(BuildHudText());
}

void ShowHudResult(bool playerWon) {
    EnsureHud();
    if (!hudText.isAlive()) return;
    const auto& state = GetState();
    std::string text = "HANNA'S CHALLENGE\n";
    text += playerWon ? "YOU WIN!                 HANNA: >:(\n" : "HANNA WINS!              HANNA: :3\n";
    text += "YOUR ACCURACY: " + std::to_string(static_cast<int>(state.playerAccuracy)) + "%\n";
    text += "HANNA: 65%";
    hudText->set_text(text);
}
}
