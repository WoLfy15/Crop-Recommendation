#include "CropAdvisor.h"
#include <vector>
#include <string>
#include <map>
#include <cmath>
#include <algorithm>

CropAdvisor::CropAdvisor() {
    globalMin = {0.0, 5.0, 5.0, 8.825675, 14.258040, 3.504752, 20.211267};
    globalMax = {140.0, 145.0, 205.0, 43.675493, 99.981876, 9.935091, 298.560117};

    quint["N"] = {17.0, 31.0, 54.0, 91.0};
    quint["P"] = {24.0, 42.0, 58.0, 73.0};
    quint["K"] = {19.0, 25.0, 39.0, 52.0};
    quint["temperature"] = {21.79372, 24.630712, 26.719505, 29.131535};
    quint["humidity"] = {54.299873, 70.887043, 82.946909, 90.958747};
    quint["ph"] = {5.858209, 6.25152, 6.60373, 7.042612};
    quint["rainfall"] = {57.195647, 79.26864, 105.866922, 147.820604};

    ideal["rice"]        = {79.89, 47.58, 39.87, 23.69, 82.27, 6.43, 236.18};
    ideal["maize"]       = {77.76, 48.44, 19.79, 22.39, 65.09, 6.25, 84.77};
    ideal["chickpea"]    = {40.09, 67.79, 79.92, 18.87, 16.86, 7.34, 80.06};
    ideal["kidneybeans"] = {20.75, 67.54, 20.05, 20.12, 21.61, 5.75, 105.92};
    ideal["pigeonpeas"]  = {20.73, 67.73, 20.29, 27.74, 48.06, 5.79, 149.46};
    ideal["mothbeans"]   = {21.44, 48.01, 20.23, 28.19, 53.16, 6.83, 51.20};
    ideal["mungbean"]    = {20.99, 47.28, 19.87, 28.53, 85.50, 6.72, 48.40};
    ideal["blackgram"]   = {40.02, 67.47, 19.24, 29.97, 65.12, 7.13, 67.88};
    ideal["lentil"]      = {18.77, 68.36, 19.41, 24.51, 64.80, 6.93, 45.68};
    ideal["pomegranate"] = {18.87, 18.75, 40.21, 21.84, 90.13, 6.43, 107.53};
    ideal["banana"]      = {100.23, 82.01, 50.05, 27.38, 80.36, 5.98, 104.63};
    ideal["mango"]       = {20.07, 27.18, 29.92, 31.21, 50.16, 5.77, 94.70};
    ideal["grapes"]      = {23.18, 132.53, 200.11, 23.85, 81.88, 6.03, 69.61};
    ideal["watermelon"]  = {99.42, 17.0, 50.22, 25.59, 85.16, 6.50, 50.79};
    ideal["muskmelon"]   = {100.32, 17.72, 50.08, 28.66, 92.34, 6.36, 24.69};
    ideal["apple"]       = {20.80, 134.22, 199.89, 22.63, 92.33, 5.93, 112.65};
    ideal["orange"]      = {19.58, 16.55, 10.01, 22.77, 92.17, 7.02, 110.47};
    ideal["papaya"]      = {49.88, 59.05, 50.04, 33.72, 92.40, 6.74, 142.63};
    ideal["coconut"]     = {21.98, 16.93, 30.59, 27.41, 94.84, 5.98, 175.69};
    ideal["cotton"]      = {117.77, 46.24, 19.56, 23.99, 79.84, 6.91, 80.40};
    ideal["jute"]        = {78.40, 46.86, 39.99, 24.96, 79.64, 6.73, 174.79};
    ideal["coffee"]      = {101.20, 28.74, 29.94, 25.54, 58.87, 6.79, 158.07};

    methodology["rice"] = "Flood the field, transplant seedlings, maintain a standing water and fertilizer schedule, and harvest after maturity.";
    methodology["maize"] = "Plough the field, sow quality hybrid seeds, provide timely irrigation, apply fertilizer, and harvest when dry.";
    methodology["chickpea"] = "Perform deep ploughing, sow seeds in rows, apply light irrigation, monitor for pests, and harvest the pods.";
    methodology["banana"] = "Plant tissue-cultured suckers, provide continuous manuring and watering, and protect the plants from wind.";
    methodology["mango"] = "Plant grafted saplings, provide proper orchard care, induce flowering, and manage pests.";
    methodology["grapes"] = "Use a trellis system, practice regular pruning, schedule irrigation, and follow a spray schedule for disease control.";
    methodology["watermelon"] = "Prepare light soil on raised beds, use drip irrigation and fertigation, and monitor for pollination.";
    methodology["cotton"] = "Sow improved varieties, provide timely irrigation, and manage pests, particularly the bollworm.";
    methodology["jute"] = "Sow seeds in a seedbed and then transplant. Maintain soil moisture and perform retting after the harvest.";
    methodology["coffee"] = "Provide adequate shade, apply mulch, perform regular pruning, and harvest ripe cherries.";

    for (auto const& [cropName, features] : ideal) {
        if (methodology.find(cropName) == methodology.end()) {
            methodology[cropName] = "Follow standard agronomic practices, including proper land preparation, seed selection, irrigation, and pest management.";
        }
    }

    timeline["rice"] = {"Land preparation (week 0-1)", "Nursery (weeks 2-5)", "Transplant (week 6)", "Tillering & Fertilization (weeks 6-10)", "Harvest (after ~120-150 days)"};
    timeline["maize"] = {"Seed selection & sowing (week 0)", "Vegetative growth (weeks 1-6)", "Tasseling & Pollination (weeks 7-10)", "Harvest (~90-120 days)"};

    for (auto const& [cropName, features] : ideal) {
        if (timeline.find(cropName) == timeline.end()) {
            timeline[cropName] = {"Sowing", "Vegetative Care", "Fertilization & Irrigation", "Pest Control", "Harvest"};
        }
    }

    for (auto const& [cropName, features] : ideal) {
        tools[cropName] = {"Tractor/Plough", "Seed Drill", "Irrigation Pump / Drip System", "Fertilizer Spreader"};
    }

    avgYield["rice"] = 25.0;
    avgYield["maize"] = 18.0;
    avgYield["chickpea"] = 10.0;
    avgYield["banana"] = 40.0;
    avgYield["mango"] = 12.0;
    avgYield["grapes"] = 20.0;
    avgYield["watermelon"] = 30.0;
    avgYield["cotton"] = 5.0;
    avgYield["jute"] = 10.0;
    avgYield["coffee"] = 3.0;

    for (auto const& [cropName, features] : ideal) {
        if (avgYield.find(cropName) == avgYield.end()) {
            avgYield[cropName] = 15.0;
        }
    }
}

double CropAdvisor::normValue(double v, double minv, double maxv) const {
    if (maxv - minv < 1e-9) {
        return 0.0;
    }
    return (v - minv) / (maxv - minv);
}

double CropAdvisor::normalizedDistance(const Features &a, const Features &b) const {
    double na = normValue(a.N, globalMin.N, globalMax.N);
    double nb = normValue(b.N, globalMin.N, globalMax.N);
    double dN = na - nb;

    double pa = normValue(a.P, globalMin.P, globalMax.P);
    double pb = normValue(b.P, globalMin.P, globalMax.P);
    double dP = pa - pb;

    double ka = normValue(a.K, globalMin.K, globalMax.K);
    double kb = normValue(b.K, globalMin.K, globalMax.K);
    double dK = ka - kb;

    double ta = normValue(a.temperature, globalMin.temperature, globalMax.temperature);
    double tb = normValue(b.temperature, globalMin.temperature, globalMax.temperature);
    double dT = ta - tb;

    double ha = normValue(a.humidity, globalMin.humidity, globalMax.humidity);
    double hb = normValue(b.humidity, globalMin.humidity, globalMax.humidity);
    double dH = ha - hb;

    double pha = normValue(a.ph, globalMin.ph, globalMax.ph);
    double phb = normValue(b.ph, globalMin.ph, globalMax.ph);
    double dPH = pha - phb;

    double ra = normValue(a.rainfall, globalMin.rainfall, globalMax.rainfall);
    double rb = normValue(b.rainfall, globalMin.rainfall, globalMax.rainfall);
    double dR = ra - rb;

    return sqrt(dN*dN + dP*dP + dK*dK + dT*dT + dH*dH + dPH*dPH + dR*dR);
}

std::string CropAdvisor::catFromQuint(double v, const Quintiles &Q) const {
    if (v <= Q.q20) return "worse";
    if (v <= Q.q40) return "not good";
    if (v <= Q.q60) return "sufficient";
    if (v <= Q.q80) return "good";
    return "best";
}

std::map<std::string, std::string> CropAdvisor::categorize(const Features &f) {
    std::map<std::string, std::string> m;
    m["N"] = catFromQuint(f.N, quint.at("N"));
    m["P"] = catFromQuint(f.P, quint.at("P"));
    m["K"] = catFromQuint(f.K, quint.at("K"));
    m["temperature"] = catFromQuint(f.temperature, quint.at("temperature"));
    m["humidity"] = catFromQuint(f.humidity, quint.at("humidity"));
    m["ph"] = catFromQuint(f.ph, quint.at("ph"));
    m["rainfall"] = catFromQuint(f.rainfall, quint.at("rainfall"));
    return m;
}

std::vector<Recommendation> CropAdvisor::recommend(const Features &f, int topK) {
    std::vector<Recommendation> list;

    for (auto const& [cropName, idealF] : ideal) {
        double dist = normalizedDistance(f, idealF);

        Recommendation r;
        r.crop = cropName;
        r.score = dist;
        r.methodology = methodology.at(cropName);
        r.timeline = timeline.at(cropName);
        r.tools = tools.at(cropName);
        r.expectedYieldPerAcre = avgYield.at(cropName);
        list.push_back(r);
    }

    std::sort(list.begin(), list.end(), [](const Recommendation &a, const Recommendation &b) {
        return a.score < b.score;
    });

    if (static_cast<int>(list.size()) > topK) {
        list.resize(topK);
    }

    return list;
}
