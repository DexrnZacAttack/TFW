/** @file ArgumIntegration.h
 *
 * @author DexrnZacAttack
 * @date 3/28/26
 * 
 * @device zPc-i2
 */
#ifndef TFW_ARGUMINTEGRATION_H
#define TFW_ARGUMINTEGRATION_H

#include <argum/argum.h>

namespace tfw::ui::util {
    struct UserInterfaceEntry;
    class UserInterfaceRegistry;
}

namespace tfw::integration {
    class ArgumIntegration {
    private:
        ArgumIntegration() = delete;
    public:
        static Argum::Option getUserInterfaceTypeOption(ui::util::UserInterfaceRegistry &uiRegistry, const ui::util::UserInterfaceEntry *&ui);
    };
}

#endif // TFW_ARGUMINTEGRATION_H