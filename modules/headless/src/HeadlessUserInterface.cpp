/** @file HeadlessUserInterface.cpp
 *
 * @author DexrnZacAttack
 * @date 3/28/26
 *
 * @device zPc-i2
 */
#include "TestFramework/ui/headless/HeadlessUserInterface.h"

#include "TestFramework/TestFramework.h"
#include "TestFramework/test/tests/AbstractTest.h"
#include "TestFramework/test/tests/Test.h"
#include "TestFramework/ui/headless/loggers/ConsoleTestLogger.h"

#include <iostream>
#include <print>

namespace tfw::ui::headless {
    void HeadlessUserInterface::postEvent(const Event &ev) {
        if (ev == Event::TEST_STARTING) {
            const auto t = this->currentTest.load();

            std::println("");
            std::println("==============================");
            std::println("Starting test '{}'", t->name());
            std::println("==============================");
            std::println("");
        }

        if (ev == Event::TEST_FINISHED) {
            const auto t = this->currentTest.load();

            std::println("");
            std::println("==============================");
            std::println("Test '{}' finished in {}", t->name(), t->watch().duration());
            std::println("{}", t->result()->toString());
            std::println("==============================");
            ++m_testsRan;
        }
    }

    void HeadlessUserInterface::run() {
        //stall until all tests are finished
        while (m_testsRan != m_framework.testManager().tests().size()) {}

        if (m_framework.testManager().tests().size() == 0) {
            std::println("No runnable tests were found.");
            return;
        }

        //they're finished, print results
        std::println("\n");
        std::println("=============== Results ===============");

        for (const auto &t : m_framework.testManager().tests()) {
            std::println("\nTest: '{}'", t->name());
            std::println("Duration: {}", t->watch().duration());
            if (t->result().has_value()) {
                std::println("{}", t->result()->toString());
            }
        }

        std::println("=======================================");
    }

    std::unique_ptr<test::logging::loggers::ITestLogger> HeadlessUserInterface::makeLogger() {
        return std::make_unique<loggers::ConsoleTestLogger>(this);
    }
}