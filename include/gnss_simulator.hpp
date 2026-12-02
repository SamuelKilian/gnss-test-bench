#ifndef GNSS_SIMULATOR_HPP
#define GNSS_SIMULATOR_HPP

#include <string>
#include <vector>

struct SimulatedSentence {
    std::string name;
    std::string sentence;
};

std::vector<SimulatedSentence> generate_test_sentences();

#endif
