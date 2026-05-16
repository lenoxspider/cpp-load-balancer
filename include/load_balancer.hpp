#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "server.hpp"

enum class Algorithm {
    RoundRobin,
    LeastLoaded
};

struct RouteResult {
    bool routed = false;
    std::size_t serverIndex = 0; // 0-based
};

class LoadBalancer {
public:
    explicit LoadBalancer(std::vector<Server> servers, Algorithm algorithm);

    Algorithm algorithm() const;
    std::vector<Server>& servers();
    const std::vector<Server>& servers() const;

    RouteResult distributeRequest();
    void resetLoads();

private:
    RouteResult distributeRoundRobin();
    RouteResult distributeLeastLoaded();

    std::vector<Server> servers_;
    Algorithm algorithm_;
    std::size_t rrIndex_ = 0;
};

Algorithm parseAlgorithm(const std::string& value);

