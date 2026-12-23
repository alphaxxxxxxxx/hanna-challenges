#pragma once
#include "HMUI/ViewController.hpp"
#include "custom-types/shared/macros.hpp"
DECLARE_CLASS_CODEGEN(HannaChallenge, HannaMenuViewController, HMUI::ViewController) {
    DECLARE_INSTANCE_METHOD(void, DidActivate, bool firstActivation);
    DECLARE_OVERRIDE_METHOD(void, DidActivate2,
        il2cpp_utils::FindMethodUnsafe("HMUI", "ViewController", "DidActivate", 3),
        bool firstActivation, bool addedToHierarchy, bool screenSystemEnabling);
};
