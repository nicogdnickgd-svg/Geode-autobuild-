#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cctype>

namespace autodeco {

struct Intent {
    std::string kind;
    std::string shape;
    std::string pattern;
    std::string color;
    int count = 10;
    float spacing = 30.f;
    int objId = 0;
};

class AIParser {
public:
    AIParser() {
        objIds_ = {
            {"spike-small", 39}, {"spike", 8}, {"block-small", 467}, {"block", 1},
            {"orb-yellow", 36}, {"orb-blue", 84}, {"orb-pink", 141}, {"orb", 36},
            {"saw-small", 184}, {"saw", 183}, {"pad-yellow", 35}, {"pad", 35},
            {"coin", 1329}, {"custom", 211}
        };
        patterns_ = {"line", "grid", "arc", "random", "scatter", "border"};
        colors_ = {"red", "blue", "gold", "purple", "rainbow", "default"};
    }

    Intent parse(const std::string& raw) {
        std::string s = lower(raw);
        Intent it;

        it.count = 10;
        for (size_t i = 0; i < s.size(); ) {
            if (std::isdigit((unsigned char)s[i])) {
                int n = 0;
                while (i < s.size() && std::isdigit((unsigned char)s[i])) { n = n * 10 + (s[i] - '0'); ++i; }
                it.count = std::clamp(n, 1, 2000);
                break;
            }
            ++i;
        }

        it.shape = "spike";
        for (auto& [k, id] : objIds_) {
            if (s.find(k) != std::string::npos) { it.shape = k; it.objId = id; break; }
        }
        it.kind = "deco";

        it.pattern = "line";
        for (auto& p : patterns_) if (s.find(p) != std::string::npos) { it.pattern = p; break; }

        it.color = "default";
        for (auto& c : colors_) if (s.find(c) != std::string::npos) { it.color = c; break; }

        it.spacing = 30.f;
        if (s.find("wide") != std::string::npos) it.spacing = 60.f;
        if (s.find("tight") != std::string::npos) it.spacing = 15.f;

        if (s.find("clear") != std::string::npos || s.find("remove") != std::string::npos) it.kind = "clear";
        return it;
    }

private:
    std::unordered_map<std::string, int> objIds_;
    std::vector<std::string> patterns_, colors_;
    static std::string lower(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return std::tolower(c); });
        return s;
    }
};
}
