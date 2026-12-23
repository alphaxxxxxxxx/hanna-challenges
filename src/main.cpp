#include "main.hpp"
#include "hanna/Challenge.hpp"

static modloader::ModInfo modInfo{MOD_ID, VERSION, 0};

Configuration& getConfig() {
    static Configuration config(modInfo);
    return config;
}

MOD_EXTERN_FUNC void setup(CModInfo* info) noexcept {
    *info = modInfo.to_c();
    hanna::Load(getConfig());
    Paper::Logger::RegisterFileContextId(PaperLogger.tag);
    PaperLogger.info("Hanna's Challenge setup complete.");
}

MOD_EXTERN_FUNC void late_load() noexcept {
    il2cpp_functions::Init();
    const auto& state = hanna::GetState();
    PaperLogger.info("Hanna loaded: %u wins, %u permanent constraints.",
                     state.wins, static_cast<unsigned>(state.constraints.size()));
}
