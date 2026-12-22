#include "RE/Skyrim.h"
#include "SKSE/SKSE.h"
using namespace RE;
using namespace SKSE;

namespace SavingOnHorse {
    void HandlePlayer() {
        const auto playerRef = PlayerCharacter::GetSingleton();
        if (!playerRef) {
            return;
        }
        if (!playerRef->IsOnMount()) {
            return;
        }
        auto console = UI::GetSingleton()->GetMenu<Console>();
        if (!console) {
            return;
        }
        console->SetSelectedRef(playerRef);
        console->ExecuteCommand("tcl");
    }

    void HandleFollowers() {
        const auto processLists = ProcessLists::GetSingleton();
        if (!processLists) {
            return;
        }
        const auto highActorHandles = processLists->highActorHandles;
        for (auto& actorHandle : highActorHandles) {
            if (!actorHandle) {
                continue;
            }
            auto actorPtr = actorHandle.get();
            if (!actorPtr) {
                continue;
            }
            const auto actor = actorPtr.get();
            if (!actor) {
                continue;
            }
            if (!actor->IsOnMount()) {
                return;
            }
            if (actor->GetScale() == 1.0f) {
                return;
            }
            actor->SetScale(1.0f); 
        }
    }

    void OnGameLoaded() {
        //HandleFollowers();
        HandlePlayer();
    }

    SKSEPluginLoad(const LoadInterface* skse) {
        Init(skse);
        GetMessagingInterface()->RegisterListener([](MessagingInterface::Message* message) {
            if (message->type == MessagingInterface::kPostLoadGame) {
                OnGameLoaded();
            }
        });
        return true;
    }
}
