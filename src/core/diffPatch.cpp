//
// Created by hashir on 11/15/26.
//
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>

// A minimal, dependency-free unified diff applier
std::string applyUnifiedDiff(const std::vector<std::string>& baseLines, const std::string& diffText) {
    std::istringstream diffStream(diffText);
    std::string line;
    std::vector<std::string> result;
    size_t baseIdx = 0;

    while (std::getline(diffStream, line)) {
        // Skip headers
        if (line.rfind("---", 0) == 0 || line.rfind("+++", 0) == 0 || line.empty()) {
            continue;
        }

        // Parse hunk header: @@ -start,len +start,len @@
        if (line.rfind("@@", 0) == 0) {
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

            // oldStart is 1-based in the diff, convert to 0-based
            size_t targetIdx = oldStart > 0 ? oldStart - 1 : 0;

            // Copy unchanged lines between hunks
            while (baseIdx < targetIdx && baseIdx < baseLines.size()) {
                result.push_back(baseLines[baseIdx++]);
            }
            continue;
        }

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

    // Copy any remaining lines at the end
    while (baseIdx < baseLines.size()) {
        result.push_back(baseLines[baseIdx++]);
    }

    // Re-join with newlines
    std::string out;
    for (size_t i = 0; i < result.size(); ++i) {
        out += result[i];
        if (i + 1 < result.size()) out += '\n';
    }
    return out;
}