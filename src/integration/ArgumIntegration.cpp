/** @file ArgumIntegration.cpp
 *
 * @author DexrnZacAttack
 * @date 3/28/26
 * 
 * @device zPc-i2
 */
#include "TestFramework/integration/ArgumIntegration.h"

#include "TestFramework/ui/util/UserInterfaceRegistry.h"

namespace tfw::integration {
    Argum::Option ArgumIntegration::getUserInterfaceTypeOption(ui::util::UserInterfaceRegistry &uiRegistry, const ui::util::UserInterfaceEntry *&ui) {
        Argum::ChoiceParser choices;
        for (const auto id : uiRegistry.entries() | std::views::keys) {
            choices.addChoice(id);
        }

        return Argum::Option("--ui-mode")
            .help("Changes the UI mode used by TFW.")
            .argName(choices.description())
            .occurs(Argum::zeroOrOneTime)
            .handler([&uiRegistry, choices, &ui](const std::string_view value) {
                choices.parse(value);

                ui = uiRegistry.get(value);

                if (ui == nullptr) {
                    std::cout << "No UI mode was found with the provided ui-mode.\n";
                    std::exit(EXIT_FAILURE);
                }
            });
    }
}