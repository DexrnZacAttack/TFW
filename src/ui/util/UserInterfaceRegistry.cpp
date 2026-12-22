/** @file UserInterfaceFactory.cpp
 *
 * @author DexrnZacAttack
 * @date 3/28/26
 * 
 * @device zPc-i2
 */
#include "TestFramework/ui/util/UserInterfaceRegistry.h"


namespace tfw::ui::util {
    bool UserInterfaceRegistry::add(const UserInterfaceEntry *entry) {
        return m_entries.try_emplace(entry->id, entry).second;
    }

    bool UserInterfaceRegistry::addDefault(const UserInterfaceEntry *entry) {
        const bool a = add(entry);
        if (a) {
            setDefault(entry);
        }

        return a;
    }

    void UserInterfaceRegistry::setDefault(const UserInterfaceEntry *entry) {
        m_default = entry;
    }
    const UserInterfaceEntry *UserInterfaceRegistry::getDefault() const {
        return m_default;
    }

    const UserInterfaceEntry *UserInterfaceRegistry::get(const std::string_view &id) const {
        const auto it = m_entries.find(id);
        if (it == m_entries.end()) {
            return nullptr;
        }

        return it->second;
    }

    const UserInterfaceEntry *UserInterfaceRegistry::getOrDefault(const std::string_view &id) const {
        const auto e = this->get(id);
        if (e == nullptr) {
            return m_default;
        }

        return e;
    }
    const std::unordered_map<std::string_view, const UserInterfaceEntry *> &UserInterfaceRegistry::entries() const {
        return m_entries;
    }
} // namespace tfw::ui::util