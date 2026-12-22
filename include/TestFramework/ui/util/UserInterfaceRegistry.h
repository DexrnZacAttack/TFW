/** @file UserInterfaceFactory.h
 *
 * @author DexrnZacAttack
 * @date 3/28/26
 * 
 * @device zPc-i2
 */
#ifndef TFW_USERINTERFACEFACTORY_H
#define TFW_USERINTERFACEFACTORY_H
#include "TestFramework/ui/IUserInterface.h"

#include <memory>

namespace tfw {
    class TestFramework;
}

namespace tfw::ui::util {
    struct UserInterfaceEntry {
        using FactoryDelegate = std::unique_ptr<IUserInterface>(*)(TestFramework &);

        std::string_view id;
        FactoryDelegate factory;
    };

    template <typename T>
    concept UserInterfaceRegistrable = std::derived_from<T, IUserInterface> && requires
    {
        requires std::same_as<std::remove_cv_t<decltype(T::Entry)>, UserInterfaceEntry>;
        requires !std::is_member_object_pointer_v<decltype(&T::Entry)>;
    };

    class UserInterfaceRegistry {
    public:
        bool add(const UserInterfaceEntry *entry);
        bool addDefault(const UserInterfaceEntry *entry);

        template <UserInterfaceRegistrable TUIRegistrable>
        bool add() {
            return add(&TUIRegistrable::Entry);
        }

        template <UserInterfaceRegistrable TUIRegistrable>
        bool addDefault() {
            return addDefault(&TUIRegistrable::Entry);
        }

        void setDefault(const UserInterfaceEntry *entry);
        const UserInterfaceEntry *getDefault() const;

        const UserInterfaceEntry *get(const std::string_view &id) const;
        const UserInterfaceEntry *getOrDefault(const std::string_view &id) const;

        const std::unordered_map<std::string_view, const UserInterfaceEntry *> &entries() const;
    private:
        const UserInterfaceEntry *m_default = nullptr;
        std::unordered_map<std::string_view, const UserInterfaceEntry *> m_entries{};
    };
} // namespace tfw::ui::util

#endif // TFW_USERINTERFACEFACTORY_H