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
        const auto console = UI::GetSingleton()->GetMenu<Console>();
        if (!console) {
            return;
        }
        console->SetSelectedRef(playerRef);
        console->ExecuteCommand("tcl");
    }

    SKSEPluginLoad(const LoadInterface* skse) {
        Init(skse);
        GetMessagingInterface()->RegisterListener([](MessagingInterface::Message* message) {
            if (message->type == MessagingInterface::kPostLoadGame) {
                HandlePlayer();
            }
        });
        return true;
    }
}
