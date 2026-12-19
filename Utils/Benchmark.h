#pragma once
#include <string>

struct BenchmarkResult {
    int numTrips = 0;
    int numTickets = 0;
    int numQueries = 0;
    double tripInsertMs = 0.0;
    double hashBuildMs = 0.0;
    double hashLookupMs = 0.0;
    double linearLookupMs = 0.0;
    double routeSearchMs = 0.0;
    double hashLoadFactor = 0.0;
    int hashBuckets = 0;
    int hashMaxChain = 0;
    long long hashMatches = 0;
    long long linearMatches = 0;
};

namespace Benchmark {
    BenchmarkResult run(int numTickets = 20000,
                        int numQueries = 2000,
                        const std::string& outputFilePath = "");
}
