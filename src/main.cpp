#include "main.hpp"
#include "hanna/Challenge.hpp"
#include "hanna/Hud.hpp"
#include "HannaMenuViewController.hpp"
#include "custom-types/shared/register.hpp"

#include "bsml/shared/BSML.hpp"
#include "bsml/shared/BSML-Lite.hpp"
#include "HMUI/ViewController.hpp"
#include "HMUI/CurvedTextMeshPro.hpp"
#include "GlobalNamespace/ScoreController.hpp"
#include "GlobalNamespace/StandardLevelGameplayManager.hpp"
#include "GlobalNamespace/NoteController.hpp"
#include "GlobalNamespace/NoteCutInfo.hpp"
#include "qppopt/shared/api.hpp"
#include "qppopt/shared/sources.hpp"
#include "qppopt/shared/events.hpp"
#include "metacore/shared/events.hpp"

#include <string>

static modloader::ModInfo modInfo{MOD_ID, VERSION, 0};
static HMUI::CurvedTextMeshPro* statusText = nullptr;
static constexpr const char* HannaQounterSource = "Hanna's Challenge Duel";

Configuration& getConfig() {
    static Configuration config(modInfo);
    return config;
}

static std::string BuildStatusText() {
    const auto& state = hanna::GetState();
    std::string result = "HANNA'S CHALLENGE\n";
    result += "Hanna accuracy: 65%\n";
    result += "Victories: " + std::to_string(state.wins) + "\n";
    result += "Permanent constraints: " + std::to_string(state.constraints.size()) + "/4\n\n";
    if (state.constraints.empty()) {
        result += "No constraint unlocked yet.\nBeat Hanna to unlock the first one.";
    } else {
        result += "Unlocked constraints:\n";
        for (const auto constraint : state.constraints) {
            result += "- ";
            result += hanna::ConstraintName(constraint);
            result += "\n";
        }
    }
    result += "\nLive accuracy tracking: ";
    result += state.hasLiveAccuracy ? std::to_string(static_cast<int>(state.playerAccuracy)) + "%" : "waiting for a song";
    return result;
}

static std::string BuildQounterText() {
    const auto& state = hanna::GetState();
    std::string result = "YOU\n";
    result += state.hasLiveAccuracy ? std::to_string(static_cast<int>(state.playerAccuracy)) + "%" : "--";
    result += "\nPLAYER\n\nHANNA\n65%\n";
    if (state.hasLastResult) {
        result += state.lastResultWon ? ">:( " : ":3";
    } else {
        result += ">w<";
    }
    return result;
}

static void CreateHannaQounterSourceUI(UnityEngine::GameObject* parent, UnparsedJSON unparsed) {
    // Qounters++ requires a real settings UI callback for every custom source.
    // This source has no user-configurable options, so show an explanatory label.
    BSML::Lite::CreateText(parent, "Live Hanna duel: player accuracy, Hanna's fixed 65%, and the final reaction.");
}

static bool qountersIntegrationRegistered = false;

static void RegisterQountersIntegration() {
    if (qountersIntegrationRegistered) return;

    const bool qountersInstalled = Qounters::API::IsInstalled();
    const bool qountersEnabled = qountersInstalled && Qounters::API::IsEnabled();
    PaperLogger.info(std::string("Qounters++ check: installed=") +
                     (qountersInstalled ? "true" : "false") +
                     ", enabled=" + (qountersEnabled ? "true" : "false"));
    PaperLogger.info(std::string("Qounters++ text sources before Hanna registration: ") +
                     std::to_string(Qounters::Sources::texts.size()));

    if (!qountersInstalled) {
        PaperLogger.info("Qounters++ not ready yet; will retry when Hanna's settings are opened.");
        return;
    }

    Qounters::Sources::RegisterText(
        HannaQounterSource,
        Qounters::Types::SourceFn<std::string>([](UnparsedJSON) { return BuildQounterText(); }),
        Qounters::Types::SourceUIFn(CreateHannaQounterSourceUI)
    );
    Qounters::Events::RegisterToEvent(
        Qounters::Types::Sources::Text,
        HannaQounterSource,
        MetaCore::Events::ScoreChanged
    );
    Qounters::Events::RegisterToEvent(
        Qounters::Types::Sources::Text,
        HannaQounterSource,
        MetaCore::Events::MapEnded
    );

    qountersIntegrationRegistered = true;
    PaperLogger.info(std::string("Qounters++ integration registered. Text source count: ") +
                     std::to_string(Qounters::Sources::texts.size()) +
                     ". Add '" + HannaQounterSource + "' in Qounters++.");
}

static void OnSettingsActivated(HMUI::ViewController* viewController,
                                bool firstActivation, bool, bool) {
    // Qounters++ may finish initializing after early mods receive late_load.
    // Opening the settings menu is a safe later point to retry registration.
    RegisterQountersIntegration();
    if (firstActivation) {
        auto container = BSML::Lite::CreateScrollableSettingsContainer(viewController)->get_transform();
        statusText = BSML::Lite::CreateText(container, BuildStatusText());
        statusText->set_enableWordWrapping(true);
    }
    if (statusText) statusText->set_text(BuildStatusText());
}

MAKE_HOOK_MATCH(Hanna_ScoreController_HandleNoteWasCut,
                &GlobalNamespace::ScoreController::HandleNoteWasCut,
                void,
                GlobalNamespace::ScoreController* self,
                GlobalNamespace::NoteController* noteController,
                ByRef<GlobalNamespace::NoteCutInfo> noteCutInfo) {
    Hanna_ScoreController_HandleNoteWasCut(self, noteController, noteCutInfo);
    if (!hanna::GetState().duelEnabled) return;
    hanna::UpdateLiveAccuracy(static_cast<float>(self->get_modifiedScore()),
                              static_cast<float>(self->get_immediateMaxPossibleModifiedScore()));
    hanna::UpdateHud();
}

MAKE_HOOK_MATCH(Hanna_ScoreController_HandleNoteWasMissed,
                &GlobalNamespace::ScoreController::HandleNoteWasMissed,
                void,
                GlobalNamespace::ScoreController* self,
                GlobalNamespace::NoteController* noteController) {
    Hanna_ScoreController_HandleNoteWasMissed(self, noteController);
    if (!hanna::GetState().duelEnabled) return;
    hanna::UpdateLiveAccuracy(static_cast<float>(self->get_modifiedScore()),
                              static_cast<float>(self->get_immediateMaxPossibleModifiedScore()));
    hanna::UpdateHud();
}

MAKE_HOOK_MATCH(Hanna_GameplayManager_HandleSongDidFinish,
                &GlobalNamespace::StandardLevelGameplayManager::HandleSongDidFinish,
                void,
                GlobalNamespace::StandardLevelGameplayManager* self) {
    Hanna_GameplayManager_HandleSongDidFinish(self);
    if (!hanna::GetState().duelEnabled) return;
    const auto result = hanna::FinishSong(getConfig());
    hanna::ShowHudResult(result.playerWon);
    if (result.playerWon) {
        PaperLogger.info("Hanna duel won. Player accuracy: %.2f%%.", hanna::GetState().playerAccuracy);
    } else {
        PaperLogger.info("Hanna duel finished without a win. Player accuracy: %.2f%%.", hanna::GetState().playerAccuracy);
    }
}

MOD_EXTERN_FUNC void setup(CModInfo* info) noexcept {
    *info = modInfo.to_c();
    hanna::Load(getConfig());
    Paper::Logger::RegisterFileContextId(PaperLogger.tag);
    PaperLogger.info("Hanna's Challenge setup complete.");
}

MOD_EXTERN_FUNC void late_load() noexcept {
    il2cpp_functions::Init();
    BSML::Init();
    custom_types::Register::AutoRegister();
    RegisterQountersIntegration();
    INSTALL_HOOK(PaperLogger, Hanna_ScoreController_HandleNoteWasCut);
    INSTALL_HOOK(PaperLogger, Hanna_ScoreController_HandleNoteWasMissed);
    INSTALL_HOOK(PaperLogger, Hanna_GameplayManager_HandleSongDidFinish);
    BSML::Register::RegisterMainMenu<HannaChallenge::HannaMenuViewController*>("Hanna's Challenge", "Hanna's Challenge", "Challenge Hanna");
    BSML::Register::RegisterSettingsMenu("Hanna's Challenge", OnSettingsActivated, false);
    const auto& state = hanna::GetState();
    PaperLogger.info("Hanna loaded: %u wins, %u permanent constraints.",
                     state.wins, static_cast<unsigned>(state.constraints.size()));
}
