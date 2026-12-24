#ifndef GNSS_SIMULATOR_HPP
#define GNSS_SIMULATOR_HPP

#include <string>
#include <vector>

enum class ScenarioExpectation {
    Accepted,
    Rejected
};

struct SimulatedSentence {
    std::string name;
    std::string sentence;
    ScenarioExpectation expected_result;
};

std::vector<SimulatedSentence> generate_test_sentences();

#endif
