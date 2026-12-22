//
// Created by DexrnZacAttack on 3/3/26 using zPc-i2.
//
#ifndef TFW_TESTFRAMEWORK_H
#define TFW_TESTFRAMEWORK_H
#include "TestFramework/test/TestManager.h"
#include "ui/util/UserInterfaceRegistry.h"

#include <future>
#include <memory>
#include <thread>

namespace tfw {
    class TestFramework {
    private:
        explicit TestFramework(std::unique_ptr<ui::IUserInterface> ui);
        explicit TestFramework(const ui::util::UserInterfaceEntry *uiEntry);
    public:
        /** Parses args from the main function and initializes TestFramework
         *
         * ### Args:
         * - @code--ui-mode@endcode: Selects which user interface to use
         */
        static TestFramework *initFromArgs(int argc, char *argv[], ui::util::UserInterfaceRegistry &uiRegistry);
        /** Initializes TestFramework with the given UI type */
        static TestFramework *init(const ui::util::UserInterfaceRegistry &uiRegistry);
        static TestFramework *init(const std::string_view &id, ui::util::UserInterfaceRegistry &uiRegistry);
        static TestFramework *init(const ui::util::UserInterfaceEntry *uiEntry);
        static TestFramework *init(std::unique_ptr<ui::IUserInterface> ui);

        /** Returns the global TestFramework instance
         *
         * @throws std::invalid_argument if TestFramework::init/initFromArgs has not been called yet.
         */
        static TestFramework *getInstance();

        test::TestManager &testManager();

        void run();

    private:
        void exit();

    private:
        static TestFramework *s_instance;
        std::unique_ptr<tfw::ui::IUserInterface> m_ui;

        /// Thread that runs the tasks
        std::jthread m_taskRunnerThread;

        test::TestManager m_testManager;
    };
} // tfw

#endif // TFW_TESTFRAMEWORK_H