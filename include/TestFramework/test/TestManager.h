/** @file TestManager.h
 *
 * @author DexrnZacAttack
 * @date 3/30/26
 *
 * @device zPc-i2
 */
#ifndef TFW_TESTMANAGER_H
#define TFW_TESTMANAGER_H
#include "TestFramework/test/result/TestResult.h"
#include "TestFramework/test/tests/ComparableTest.h"
#include "suite/ITestSuite.h"

#include <atomic>
#include <functional>
#include <memory>

#include "TestFramework/ui/IUserInterface.h"

namespace tfw::test {
    namespace suite {
        class ITestSuite;
    }

    template <typename Func, typename... Args>
    concept TestInvocable = std::invocable<Func, logging::loggers::ITestLogger &, Args...>;

    template <typename Func, typename... Args>
    concept ThrowingTestInvocable = TestInvocable<Func, Args...> && (!std::is_nothrow_invocable_v<Func, logging::loggers::ITestLogger &, Args...>);

    template <typename Func, typename Return, typename... Args>
    concept ComparableTestInvocable = std::equality_comparable<Return> && TestInvocable<Func, Args...> &&
                                      std::equality_comparable_with<std::invoke_result_t<Func, logging::loggers::ITestLogger &, Args...>, Return>;

    template <typename Func, typename Return, typename... Args>
    concept ThrowingComparableTestInvocable =
        ComparableTestInvocable<Func, Return, Args...> && (!std::is_nothrow_invocable_v<Func, logging::loggers::ITestLogger &, Args...>);

    class ITestRegistrar {
      protected:
        virtual ~ITestRegistrar() = default;
        virtual ui::IUserInterface *ui() const = 0;

        virtual void doAddTest(std::unique_ptr<tests::AbstractTest> test) = 0;

        template <bool Condition, bool ShouldThrow, typename Func, typename... Args>
        constexpr void emplaceTest(const bool condition, std::string_view name, Func &&f, Args &&...args) {
            if constexpr (Condition) {
                if (condition) {
                    this->doAddTest(std::make_unique<tests::Test<std::decay_t<Func>, std::decay_t<Args>...>>(
                        name, this->ui(), ShouldThrow, std::forward<Func>(f), std::forward<Args>(args)...));
                }
            }
        }

        template <bool Condition, bool ShouldThrow, typename Return, typename Func, typename... Args>
            requires std::equality_comparable<Return>
        constexpr void emplaceComparableTest(const bool condition, std::string_view name, Return &&expected, Func &&f, Args &&...args) {
            if constexpr (Condition) {
                if (condition) {
                    this->doAddTest(std::make_unique<tests::ComparableTest<std::decay_t<Return>, std::decay_t<Func>, std::decay_t<Args>...>>(
                        name, this->ui(), std::forward<Return>(expected), ShouldThrow, std::forward<Func>(f), std::forward<Args>(args)...));
                }
            }
        }

      public:
        template <bool Condition = true, typename TTest>
            requires std::derived_from<TTest, tests::AbstractTest>
        constexpr void addTest(const bool condition, std::unique_ptr<TTest> test) {
            if constexpr (Condition) {
                if (condition)
                    this->doAddTest(std::move(test));
            }
        }

        template <bool Condition = true, typename TTest>
            requires std::derived_from<TTest, tests::AbstractTest>
        constexpr void addTest(std::unique_ptr<TTest> test) {
            this->addTest<Condition>(true, std::move(test));
        }

        template <bool Condition = true, typename Func, typename... Args>
            requires TestInvocable<Func, Args...>
        constexpr void addTest(const bool condition, std::string_view name, Func &&f, Args &&...args) {
            this->emplaceTest<Condition, false>(condition, name, std::forward<Func>(f), std::forward<Args>(args)...);
        }

        template <bool Condition, auto Func, typename... Args>
            requires TestInvocable<decltype(Func), Args...>
        constexpr void addTest(const bool condition, std::string_view name, Args &&...args) {
            if constexpr (Condition) {
                this->emplaceTest<true, false>(condition, name, Func, std::forward<Args>(args)...);
            }
        }

        template <bool Condition = true, typename Func, typename... Args>
            requires TestInvocable<Func, Args...>
        constexpr void addTest(std::string_view name, Func &&f, Args &&...args) {
            this->emplaceTest<Condition, false>(true, name, std::forward<Func>(f), std::forward<Args>(args)...);
        }

        template <bool Condition, auto Func, typename... Args>
            requires TestInvocable<decltype(Func), Args...>
        constexpr void addTest(std::string_view name, Args &&...args) {
            if constexpr (Condition) {
                this->emplaceTest<true, false>(true, name, Func, std::forward<Args>(args)...);
            }
        }

        template <bool Condition = true, typename Func, typename... Args>
            requires ThrowingTestInvocable<Func, Args...>
        constexpr void addThrowingTest(const bool condition, std::string_view name, Func &&f, Args &&...args) {
            this->emplaceTest<Condition, true>(condition, name, std::forward<Func>(f), std::forward<Args>(args)...);
        }

        template <bool Condition, auto Func, typename... Args>
            requires ThrowingTestInvocable<decltype(Func), Args...>
        constexpr void addThrowingTest(const bool condition, std::string_view name, Args &&...args) {
            if constexpr (Condition) {
                this->emplaceTest<true, true>(condition, name, Func, std::forward<Args>(args)...);
            }
        }

        template <bool Condition = true, typename Func, typename... Args>
            requires ThrowingTestInvocable<Func, Args...>
        constexpr void addThrowingTest(std::string_view name, Func &&f, Args &&...args) {
            this->emplaceTest<Condition, true>(true, name, std::forward<Func>(f), std::forward<Args>(args)...);
        }

        template <bool Condition, auto Func, typename... Args>
            requires ThrowingTestInvocable<decltype(Func), Args...>
        constexpr void addThrowingTest(std::string_view name, Args &&...args) {
            if constexpr (Condition) {
                this->emplaceTest<true, true>(true, name, Func, std::forward<Args>(args)...);
            }
        }
        template <bool Condition = true, typename Return, typename Func, typename... Args>
            requires ComparableTestInvocable<Func, Return, Args...>
        constexpr void addComparableTest(const bool condition, std::string_view name, Return &&expected, Func &&f, Args &&...args) {
            this->emplaceComparableTest<Condition, false>(condition, name, std::forward<Return>(expected), std::forward<Func>(f),
                                                          std::forward<Args>(args)...);
        }

        template <bool Condition, auto Func, typename Return, typename... Args>
            requires ComparableTestInvocable<decltype(Func), Return, Args...>
        constexpr void addComparableTest(const bool condition, std::string_view name, Return &&expected, Args &&...args) {
            if constexpr (Condition) {
                this->emplaceComparableTest<true, false>(condition, name, std::forward<Return>(expected), Func, std::forward<Args>(args)...);
            }
        }

        template <bool Condition = true, typename Return, typename Func, typename... Args>
            requires ComparableTestInvocable<Func, Return, Args...>
        constexpr void addComparableTest(std::string_view name, Return &&expected, Func &&f, Args &&...args) {
            this->emplaceComparableTest<Condition, false>(true, name, std::forward<Return>(expected), std::forward<Func>(f),
                                                          std::forward<Args>(args)...);
        }

        template <bool Condition, auto Func, typename Return, typename... Args>
            requires ComparableTestInvocable<decltype(Func), Return, Args...>
        constexpr void addComparableTest(std::string_view name, Return &&expected, Args &&...args) {
            if constexpr (Condition) {
                this->emplaceComparableTest<true, false>(true, name, std::forward<Return>(expected), Func, std::forward<Args>(args)...);
            }
        }

        template <bool Condition = true, typename Return, typename Func, typename... Args>
            requires ThrowingComparableTestInvocable<Func, Return, Args...>
        constexpr void addThrowingComparableTest(const bool condition, std::string_view name, Return &&expected, Func &&f, Args &&...args) {
            this->emplaceComparableTest<Condition, true>(condition, name, std::forward<Return>(expected), std::forward<Func>(f),
                                                         std::forward<Args>(args)...);
        }

        template <bool Condition, auto Func, typename Return, typename... Args>
            requires ThrowingComparableTestInvocable<decltype(Func), Return, Args...>
        constexpr void addThrowingComparableTest(const bool condition, std::string_view name, Return &&expected, Args &&...args) {
            if constexpr (Condition) {
                this->emplaceComparableTest<true, true>(condition, name, std::forward<Return>(expected), Func, std::forward<Args>(args)...);
            }
        }
        template <bool Condition = true, typename Return, typename Func, typename... Args>
            requires ThrowingComparableTestInvocable<Func, Return, Args...>
        constexpr void addThrowingComparableTest(std::string_view name, Return &&expected, Func &&f, Args &&...args) {
            this->emplaceComparableTest<Condition, true>(true, name, std::forward<Return>(expected), std::forward<Func>(f),
                                                         std::forward<Args>(args)...);
        }

        template <bool Condition, auto Func, typename Return, typename... Args>
            requires ThrowingComparableTestInvocable<decltype(Func), Return, Args...>
        constexpr void addThrowingComparableTest(std::string_view name, Return &&expected, Args &&...args) {
            if constexpr (Condition) {
                this->emplaceComparableTest<true, true>(true, name, std::forward<Return>(expected), Func, std::forward<Args>(args)...);
            }
        }
    };

    class ITestSuiteRegistrar {
      protected:
        virtual ~ITestSuiteRegistrar() = default;
        virtual void doAddSuite(std::unique_ptr<suite::ITestSuite> suite) = 0;

      public:
        template <bool Condition = true, typename TSuite, typename... Args>
            requires std::derived_from<TSuite, suite::ITestSuite>
        void addSuite(const bool condition, Args &&...args) {
            if constexpr (Condition) {
                if (condition)
                    this->doAddSuite(std::make_unique<TSuite>(std::forward<Args>(args)...));
            }
        }

        template <bool Condition = true, typename TSuite, typename... Args>
            requires std::derived_from<TSuite, suite::ITestSuite>
        void addSuite(Args &&...args) {
            this->addSuite<Condition, TSuite>(true, std::forward<Args>(args)...);
        }

        template <typename TSuite, typename... Args>
            requires std::derived_from<TSuite, suite::ITestSuite>
        void addSuite(Args &&...args) {
            this->addSuite<true, TSuite>(std::forward<Args>(args)...);
        }
    };

    class TestManager : public ITestRegistrar, public ITestSuiteRegistrar {
      public:
        struct StagedTestRunner {
            explicit StagedTestRunner(tests::AbstractTest *test) : m_test(test) {}

            StagedTestRunner &then(const std::function<void(tests::AbstractTest *, result::TestResult)> &onFinish);

            void run();

          private:
            tests::AbstractTest *m_test;

            std::vector<std::function<void(tests::AbstractTest *, result::TestResult)>> m_onFinish;
        };

        explicit TestManager(ui::IUserInterface *ui);

        const std::vector<std::unique_ptr<tests::AbstractTest>> &tests() const { return this->m_tests; }

        std::vector<std::unique_ptr<tests::AbstractTest>> &tests() { return this->m_tests; }

        tests::AbstractTest *testAt(const size_t idx) const { return (this->m_tests.size() > idx) ? this->m_tests[idx].get() : nullptr; }

        const std::atomic<tests::AbstractTest *> &currentTest() const { return this->m_runningTest; }

        std::atomic<tests::AbstractTest *> &currentTest() { return this->m_runningTest; }

        [[nodiscard]] StagedTestRunner stage(tests::AbstractTest *test);

        const std::unordered_map<tests::AbstractTest *, const test::result::TestResult> &results() const { return this->m_results; }

        std::unordered_map<tests::AbstractTest *, const test::result::TestResult> &results() { return this->m_results; }

      protected:
        ui::IUserInterface *ui() const override { return this->m_ui; }

        void doAddTest(std::unique_ptr<tests::AbstractTest> test) override { this->m_tests.push_back(std::move(test)); }

        void doAddSuite(std::unique_ptr<suite::ITestSuite> suite) override {
            if (!suite)
                return;

            suite->registerMethods(*this);
            suite->registerSubSuites(*this);

            this->m_suites.push_back(std::move(suite));
        }

      private:
        ui::IUserInterface *m_ui;

        std::atomic<tests::AbstractTest *> m_runningTest;

        // TODO move to tree suite structure
        // testmanager will hold a top level suite that will be the absolute root to register other tests and suites from
        std::vector<std::unique_ptr<suite::ITestSuite>> m_suites;
        std::vector<std::unique_ptr<tests::AbstractTest>> m_tests;

        std::unordered_map<tests::AbstractTest *, const test::result::TestResult> m_results;
    };
} // namespace tfw::test

#endif // TFW_TESTMANAGER_H