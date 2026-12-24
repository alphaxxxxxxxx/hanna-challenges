#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "beatsaber-hook/shared/config/config-utils.hpp"

namespace hanna {

enum class Constraint : std::uint8_t {
    FasterSong = 0,
    InvertedSabers = 1,
    HiddenNotes = 2,
    NoFailDisabled = 3
};

struct State {
    float hannaAccuracy = 65.0f;
    float playerAccuracy = 0.0f;
    bool duelEnabled = false;
    bool songInProgress = false;
    bool hasLiveAccuracy = false;
    bool hasLastResult = false;
    bool lastResultWon = false;
    std::uint32_t wins = 0;
    std::vector<Constraint> constraints;
};

struct Result {
    bool playerWon = false;
    bool constraintAdded = false;
    Constraint addedConstraint = Constraint::FasterSong;
};

State& GetState();
void Load(Configuration& config);
void Save(Configuration& config);
void SetDuelEnabled(bool enabled, Configuration& config);
void UpdateLiveAccuracy(float modifiedScore, float maxPossibleScore);
Result FinishSong(Configuration& config);
Result SubmitPlayerAccuracy(float accuracy, Configuration& config);
const char* ConstraintName(Constraint constraint);

}
