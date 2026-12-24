#include "hanna/Challenge.hpp"
#include <algorithm>
#include <cmath>

namespace hanna {
namespace {
State state;
constexpr std::uint32_t kMaxConstraints = 4;

bool HasConstraint(Constraint value) {
    return std::find(state.constraints.begin(), state.constraints.end(), value) != state.constraints.end();
}

void ReadState(const ConfigDocument& doc) {
    state = State{};
    if (!doc.IsObject()) return;
    if (doc.HasMember("wins") && doc["wins"].IsUint()) state.wins = doc["wins"].GetUint();
    if (doc.HasMember("duelEnabled") && doc["duelEnabled"].IsBool()) state.duelEnabled = doc["duelEnabled"].GetBool();
    if (doc.HasMember("constraints") && doc["constraints"].IsArray()) {
        const auto& array = doc["constraints"];
        for (auto it = array.Begin(); it != array.End(); ++it) {
            if (!it->IsUint()) continue;
            const auto raw = it->GetUint();
            if (raw < kMaxConstraints) {
                const auto constraint = static_cast<Constraint>(raw);
                if (!HasConstraint(constraint)) state.constraints.push_back(constraint);
            }
        }
    }
}

void WriteState(ConfigDocument& doc) {
    auto& allocator = doc.GetAllocator();
    doc.SetObject();
    doc.AddMember("wins", state.wins, allocator);
    doc.AddMember("duelEnabled", state.duelEnabled, allocator);
    rapidjson::Value array(rapidjson::kArrayType);
    for (const auto constraint : state.constraints)
        array.PushBack(static_cast<std::uint32_t>(constraint), allocator);
    doc.AddMember("constraints", array, allocator);
}
}

State& GetState() { return state; }

void Load(Configuration& config) {
    config.Load();
    ReadState(config.config);
    state.hannaAccuracy = 65.0f;
}

void Save(Configuration& config) {
    WriteState(config.config);
    config.Write();
}

void SetDuelEnabled(bool enabled, Configuration& config) {
    state.duelEnabled = enabled;
    if (!enabled) {
        state.songInProgress = false;
        state.hasLiveAccuracy = false;
    }
    Save(config);
}

void UpdateLiveAccuracy(float modifiedScore, float maxPossibleScore) {
    if (!std::isfinite(modifiedScore) || !std::isfinite(maxPossibleScore) || maxPossibleScore <= 0.0f)
        return;
    if (!state.songInProgress) state.hasLastResult = false;
    state.playerAccuracy = std::clamp((modifiedScore / maxPossibleScore) * 100.0f, 0.0f, 100.0f);
    state.hasLiveAccuracy = true;
    state.songInProgress = true;
}

Result SubmitPlayerAccuracy(float accuracy, Configuration& config) {
    Result result{};
    if (!std::isfinite(accuracy)) return result;
    const float boundedAccuracy = std::clamp(accuracy, 0.0f, 100.0f);
    state.playerAccuracy = boundedAccuracy;
    result.playerWon = boundedAccuracy > state.hannaAccuracy;
    state.hasLastResult = true;
    state.lastResultWon = result.playerWon;

    if (result.playerWon) {
        ++state.wins;
        for (std::uint32_t i = 0; i < kMaxConstraints; ++i) {
            const auto candidate = static_cast<Constraint>(i);
            if (!HasConstraint(candidate)) {
                state.constraints.push_back(candidate);
                result.constraintAdded = true;
                result.addedConstraint = candidate;
                break;
            }
        }
        Save(config);
    }
    return result;
}

Result FinishSong(Configuration& config) {
    if (!state.songInProgress || !state.hasLiveAccuracy) return {};
    const float finalAccuracy = state.playerAccuracy;
    state.songInProgress = false;
    state.hasLiveAccuracy = false;
    return SubmitPlayerAccuracy(finalAccuracy, config);
}

const char* ConstraintName(Constraint constraint) {
    switch (constraint) {
        case Constraint::FasterSong: return "Vitesse augmentee";
        case Constraint::InvertedSabers: return "Couleurs de sabres inversees";
        case Constraint::HiddenNotes: return "Notes cachees";
        case Constraint::NoFailDisabled: return "No Fail indisponible";
        default: return "Contrainte inconnue";
    }
}

}
