#include <gtest/gtest.h>

#include "pks/ConsoleVisualizer.hpp"

#include <chrono>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace pks;

TEST(ConsoleVisualizer, ConstructorStoresParameters) {
    ConsoleVisualizer visualizer(5, std::chrono::milliseconds(7));
    EXPECT_EQ(visualizer.maxHeight(), 5);
    EXPECT_EQ(visualizer.delay().count(), 7);
}

TEST(ConsoleVisualizer, RejectsNonPositiveHeight) {
    EXPECT_THROW(ConsoleVisualizer(0, std::chrono::milliseconds(0)), std::invalid_argument);
    EXPECT_THROW(ConsoleVisualizer(-1, std::chrono::milliseconds(0)), std::invalid_argument);
}

TEST(ConsoleVisualizer, RejectsNegativeDelay) {
    EXPECT_THROW(ConsoleVisualizer(5, std::chrono::milliseconds(-1)), std::invalid_argument);
}

TEST(ConsoleVisualizer, RendersEmptyArrayMessage) {
    ConsoleVisualizer visualizer(5, std::chrono::milliseconds(0));
    const auto frame = visualizer.renderFrame({}, {SortEventType::Complete, -1, -1, "empty"});
    EXPECT_NE(frame.find("[empty array]"), std::string::npos);
}

TEST(ConsoleVisualizer, RendersBarsForValues) {
    ConsoleVisualizer visualizer(4, std::chrono::milliseconds(0));
    const auto frame = visualizer.renderFrame({1, 2, 4}, {SortEventType::Compare, -1, -1, "bars"});
    EXPECT_NE(frame.find("##"), std::string::npos);
    EXPECT_NE(frame.find(" 1  2  4"), std::string::npos);
}

TEST(ConsoleVisualizer, HighlightsSelectedIndexes) {
    ConsoleVisualizer visualizer(4, std::chrono::milliseconds(0));
    const auto frame = visualizer.renderFrame({1, 2, 4}, {SortEventType::Compare, 1, 2, "highlight"});
    EXPECT_NE(frame.find("XX"), std::string::npos);
}

TEST(ConsoleVisualizer, IncludesEventMessage) {
    ConsoleVisualizer visualizer(4, std::chrono::milliseconds(0));
    const auto frame = visualizer.renderFrame({1, 2}, {SortEventType::Swap, 0, 1, "swap message"});
    EXPECT_NE(frame.find("swap message"), std::string::npos);
}

TEST(ConsoleVisualizer, DrawWritesFrameToStream) {
    ConsoleVisualizer visualizer(4, std::chrono::milliseconds(0));
    std::ostringstream out;
    visualizer.draw({1, 2}, {SortEventType::Compare, 0, 1, "draw"}, out);
    EXPECT_NE(out.str().find("draw"), std::string::npos);
}
