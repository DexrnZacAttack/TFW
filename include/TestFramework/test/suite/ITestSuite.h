//
// Created by zach on 12/19/26.
//

#ifndef TFW_ITESTSUITE_H
#define TFW_ITESTSUITE_H

#include <string_view>

namespace tfw::test {
    class ITestSuiteRegistrar;
    class ITestRegistrar;
    class TestManager;
}

namespace tfw::test::suite {
    class ITestSuite {
    public:
        virtual ~ITestSuite() = default;

        virtual void registerMethods(ITestRegistrar &reg) {}
        virtual void registerSubSuites(ITestSuiteRegistrar &reg) {}

        virtual std::string_view name() { return ""; }
        virtual std::string_view description() { return ""; }
    };
} // namespace tfw::test::suite

#endif // TFW_ITESTSUITE_H
