#ifndef CROPADVISOR_H
#define CROPADVISOR_H

#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>
#include <limits>

struct Features {
    double N, P, K, temperature, humidity, ph, rainfall;
};

struct Recommendation {
    std::string crop;
    double score;
    std::string methodology;
    std::vector<std::string> timeline;
    std::vector<std::string> tools;
    double expectedYieldPerAcre;
};

class CropAdvisor {
public:
    CropAdvisor();

    std::vector<Recommendation> recommend(const Features &f, int topK = 3);
    std::map<std::string, std::string> categorize(const Features &f);

private:
    struct Quintiles {
        double q20, q40, q60, q80;
    };

    std::map<std::string, Features> ideal;
    std::map<std::string, std::string> methodology;
    std::map<std::string, std::vector<std::string>> timeline;
    std::map<std::string, std::vector<std::string>> tools;
    std::map<std::string, double> avgYield;
    std::map<std::string, Quintiles> quint;

    Features globalMin;
    Features globalMax;

    double normalizedDistance(const Features &a, const Features &b) const;
    double normValue(double v, double minv, double maxv) const;
    std::string catFromQuint(double v, const Quintiles &Q) const;
};

#endif
