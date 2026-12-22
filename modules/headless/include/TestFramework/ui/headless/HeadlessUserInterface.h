/** @file HeadlessUserInterface.h
 *
 * @author DexrnZacAttack
 * @date 3/28/26
 * 
 * @device zPc-i2
 */
#ifndef TFW_HEADLESSUSERINTERFACE_H
#define TFW_HEADLESSUSERINTERFACE_H
#include "TestFramework/ui/IUserInterface.h"
#include "TestFramework/ui/util/UserInterfaceRegistry.h"

namespace tfw::ui::headless {
    class HeadlessUserInterface : public IUserInterface {
    public:
        static const util::UserInterfaceEntry Entry;

        explicit HeadlessUserInterface(TestFramework &framework)
            : IUserInterface(framework) {
        }

        void postEvent(const Event &ev) override;
        void run() override;

        std::unique_ptr<test::logging::loggers::ITestLogger> makeLogger() override;

    private:
        std::atomic<int> m_testsRan = 0; // if this is not volatile, compilers will optimize out the while loop found in run();
        size_t m_loggerPos = 0;
    };

    constexpr util::UserInterfaceEntry HeadlessUserInterface::Entry {
        .id = "headless",
        .factory = [](TestFramework &tfw) -> std::unique_ptr<IUserInterface> { return std::make_unique<HeadlessUserInterface>(tfw); }
    };
}

#endif // TFW_HEADLESSUSERINTERFACE_H