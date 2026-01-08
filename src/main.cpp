#include "pch.h"
#include "Config.h"

namespace AutoNips {
    // XPMSSE Node Constants
    static constexpr auto NodeL = "MagicNippleLeft [MNL]"sv;
    static constexpr auto NodeR = "MagicNippleRight [MNR]"sv;
    static constexpr auto AnchorL = "CME L Breast [LBrp]"sv;
    static constexpr auto AnchorR = "CME R Breast [RBrp]"sv;

    void SyncMagicNodes(RE::Actor* a_actor) {
        if (!Config::bEnabled || !a_actor || !a_actor->Is3DLoaded()) return;

        auto root = a_actor->Get3D();
        if (!root) return;

        // Iterate through both sides
        for (int i = 0; i < 2; ++i) {
            auto magicName = (i == 0) ? NodeL : NodeR;
            auto anchorName = (i == 0) ? AnchorL : AnchorR;

            auto magicNode = root->GetObjectByName(magicName);
            auto anchorNode = root->GetObjectByName(anchorName);

            if (magicNode && anchorNode) {
                // We sync the local translation of the Magic Node 
                // to the CME node which is driven by BodyMorphs.
                magicNode->local.translate = anchorNode->local.translate;
                
                // Apply the InterruptingOctopus custom offsets from the .ini
                magicNode->local.translate.y += Config::fForwardOffset;
                magicNode->local.translate.z += Config::fUpOffset;

                // Notify the engine that the scene graph has changed
                RE::NiUpdateData data;
                magicNode->Update(data);
            }
        }
    }

    // VTable Hook for Character::Update
    struct CharacterUpdateHook {
        static void thunk(RE::Character* a_self, float a_delta) {
            func(a_self, a_delta);
            // AutoNips currently focuses on the player, 
            // but can be extended to NPCs by removing the check below.
            if (a_self->IsPlayerRef()) {
                SyncMagicNodes(a_self);
            }
        }
        static inline REL::Relocation<decltype(thunk)> func;
    };

    void Initialize() {
        // 0xAD is the standard vtable index for Character::Update in SE/AE
        REL::Relocation<std::uintptr_t> characterVtbl{ RE::VTABLE_Character[0] };
        CharacterUpdateHook::func = characterVtbl.write_vfunc(0xAD, CharacterUpdateHook::thunk);
    }
}

/**
 * SKSE Plugin Entry Point
 */
SKSEPluginLoad(const SKSE::LoadInterface* a_skse) {
    SKSE::Init(a_skse);
    
    Config::Load();
    AutoNips::Initialize();

    auto messaging = SKSE::GetMessagingInterface();
    messaging->RegisterListener([](SKSE::MessagingInterface::Message* a_msg) {
        if (a_msg->type == SKSE::MessagingInterface::kDataLoaded) {
            // Plugin is now active and data is loaded.
        }
    });

    return true;
}