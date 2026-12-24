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
SafePtrUnity<HMUI::CurvedTextMeshPro> titleText;
SafePtrUnity<HMUI::CurvedTextMeshPro> playerText;
SafePtrUnity<HMUI::CurvedTextMeshPro> hannaText;

std::string BuildPlayerText() {
    const auto& state = GetState();
    return "YOU\n" +
        std::to_string(static_cast<int>(state.playerAccuracy)) +
        "%\nPLAYER";
}

std::string BuildHannaText() {
    return "HANNA\n65%\n>w<";
}

void EnsureHud() {
    if (hudScreen.isAlive() && titleText.isAlive() &&
        playerText.isAlive() && hannaText.isAlive()) return;

    hudScreen = BSML::FloatingScreen::CreateFloatingScreen(
        UnityEngine::Vector2(42.0f, 20.0f),
        false,
        UnityEngine::Vector3(0.0f, 1.65f, 2.5f),
        UnityEngine::Quaternion::Euler(0.0f, 180.0f, 0.0f),
        0.0f,
        true
    );
    if (!hudScreen.isAlive()) return;

    hudScreen->get_gameObject()->set_name("HannasChallenge_DuelHUD");

    auto* title = BSML::Lite::CreateText(
        hudScreen->get_transform(),
        "HANNA'S CHALLENGE",
        TMPro::FontStyles::Bold,
        3.0f,
        {0.05f, 0.76f},
        {0.95f, 0.98f}
    );
    auto* player = BSML::Lite::CreateText(
        hudScreen->get_transform(),
        BuildPlayerText(),
        TMPro::FontStyles::Bold,
        2.8f,
        {0.04f, 0.08f},
        {0.48f, 0.72f}
    );
    auto* hanna = BSML::Lite::CreateText(
        hudScreen->get_transform(),
        BuildHannaText(),
        TMPro::FontStyles::Bold,
        2.8f,
        {0.52f, 0.08f},
        {0.96f, 0.72f}
    );

    if (title) {
        title->set_enableWordWrapping(false);
        titleText = title;
    }
    if (player) {
        player->set_enableWordWrapping(false);
        playerText = player;
    }
    if (hanna) {
        hanna->set_enableWordWrapping(false);
        hannaText = hanna;
    }
}
}

void SetHudEnabled(bool enabled) {
    if (enabled) {
        EnsureHud();
        if (hudScreen.isAlive()) hudScreen->get_gameObject()->SetActive(true);
    } else if (hudScreen.isAlive()) {
        hudScreen->get_gameObject()->SetActive(false);
    }
}

void UpdateHud() {
    EnsureHud();
    if (hudScreen.isAlive()) hudScreen->get_gameObject()->SetActive(true);
    if (playerText.isAlive()) playerText->set_text(BuildPlayerText());
    if (hannaText.isAlive()) hannaText->set_text(BuildHannaText());
}

void ShowHudResult(bool playerWon) {
    EnsureHud();
    if (!playerText.isAlive() || !hannaText.isAlive()) return;

    const auto& state = GetState();
    playerText->set_text(
        std::string(playerWon ? "YOU WIN!\n" : "YOU LOSE\n") +
        "ACCURACY\n" +
        std::to_string(static_cast<int>(state.playerAccuracy)) + "%"
    );
    hannaText->set_text(
        std::string(playerWon ? "HANNA\n>:(\n" : "HANNA WINS\n:3\n") +
        "ACCURACY\n65%"
    );
}
}
