#include "File.h"

#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>

// dtl doesn't have an out of the box function for merging diffs, so it's upto us to do it
std::string applyUnifiedDiff(const std::vector<std::string>& baseLines, const std::string& diffText) {
    std::istringstream diffStream(diffText);
    std::string line;
    std::vector<std::string> result;
    size_t baseIdx = 0;
    bool inHunk = false;

    while (std::getline(diffStream, line)) {
        // Parse hunk header
        if (line.rfind("@@", 0) == 0) {
            inHunk = true;
            size_t minusPos = line.find('-');
            size_t commaPos = line.find(',', minusPos);
            size_t spacePos = line.find(' ', commaPos);

            size_t oldStart = 0;
            if (commaPos != std::string::npos && spacePos != std::string::npos) {
                oldStart = std::stoul(line.substr(minusPos + 1, commaPos - minusPos - 1));
            } else {
                size_t space = line.find(' ', minusPos);
                if (space == std::string::npos) space = line.find("@@", minusPos);
                oldStart = std::stoul(line.substr(minusPos + 1, space - minusPos - 1));
            }

            size_t targetIdx = oldStart > 0 ? oldStart - 1 : 0;
            while (baseIdx < targetIdx && baseIdx < baseLines.size()) {
                result.push_back(baseLines[baseIdx++]);
            }
            continue;
        }

        // Skip headers/junk before the first hunk
        if (!inHunk) continue;

        // Handle actual lines
        if (!line.empty()) {
            if (line[0] == ' ') {
                result.push_back(line.substr(1));
                baseIdx++;
            } else if (line[0] == '-') {
                baseIdx++;
            } else if (line[0] == '+') {
                result.push_back(line.substr(1));
            }
        }
    }

    while (baseIdx < baseLines.size()) {
        result.push_back(baseLines[baseIdx++]);
    }

    std::string out;
    for (size_t i = 0; i < result.size(); ++i) {
        out += result[i];
        if (i + 1 < result.size()) out += '\n';
    }
    return out;
}
