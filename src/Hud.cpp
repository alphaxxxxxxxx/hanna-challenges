#include "hanna/Hud.hpp"
#include "hanna/Challenge.hpp"
#include "qppopt/shared/api.hpp"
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

    // Keep Hanna's scoreboard beside the playfield instead of covering the notes.
    hudScreen = BSML::FloatingScreen::CreateFloatingScreen(
        UnityEngine::Vector2(20.0f, 12.0f),
        false,
        UnityEngine::Vector3(-0.95f, 1.55f, 2.15f),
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
        2.2f,
        {0.0f, 4.2f},
        {18.0f, 2.8f}
    );
    auto* player = BSML::Lite::CreateText(
        hudScreen->get_transform(),
        BuildPlayerText(),
        TMPro::FontStyles::Bold,
        2.0f,
        {-4.8f, -0.5f},
        {8.5f, 7.0f}
    );
    auto* hanna = BSML::Lite::CreateText(
        hudScreen->get_transform(),
        BuildHannaText(),
        TMPro::FontStyles::Bold,
        2.0f,
        {4.8f, -0.5f},
        {8.5f, 7.0f}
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
    if (Qounters::API::IsInstalled()) return;
    if (enabled) {
        EnsureHud();
        if (hudScreen.isAlive()) hudScreen->get_gameObject()->SetActive(true);
    } else if (hudScreen.isAlive()) {
        hudScreen->get_gameObject()->SetActive(false);
    }
}

void UpdateHud() {
    if (Qounters::API::IsInstalled()) return;
    EnsureHud();
    if (hudScreen.isAlive()) hudScreen->get_gameObject()->SetActive(true);
    if (playerText.isAlive()) playerText->set_text(BuildPlayerText());
    if (hannaText.isAlive()) hannaText->set_text(BuildHannaText());
}

void ShowHudResult(bool playerWon) {
    if (Qounters::API::IsInstalled()) return;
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
