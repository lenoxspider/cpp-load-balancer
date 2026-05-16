#include "load_balancer.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

LoadBalancer::LoadBalancer(std::vector<Server> servers, Algorithm algorithm)
    : servers_(std::move(servers)), algorithm_(algorithm) {}

Algorithm LoadBalancer::algorithm() const { return algorithm_; }
std::vector<Server>& LoadBalancer::servers() { return servers_; }
const std::vector<Server>& LoadBalancer::servers() const { return servers_; }

RouteResult LoadBalancer::distributeRequest() {
    if (servers_.empty()) return {};
    if (algorithm_ == Algorithm::LeastLoaded) return distributeLeastLoaded();
    return distributeRoundRobin();
}

void LoadBalancer::resetLoads() {
    for (auto& server : servers_) server.resetLoad();
}

RouteResult LoadBalancer::distributeRoundRobin() {
    const std::size_t n = servers_.size();
    for (std::size_t attempts = 0; attempts < n; attempts++) {
        std::size_t idx = rrIndex_ % n;
        rrIndex_ = (rrIndex_ + 1) % n;
        if (!servers_[idx].active()) continue;
        servers_[idx].handleRequest();
        return {.routed = true, .serverIndex = idx};
    }
    return {};
}

RouteResult LoadBalancer::distributeLeastLoaded() {
    int bestLoad = std::numeric_limits<int>::max();
    std::size_t bestIndex = 0;
    bool found = false;

    for (std::size_t i = 0; i < servers_.size(); i++) {
        const auto& server = servers_[i];
        if (!server.active()) continue;
        if (server.load() < bestLoad) {
            bestLoad = server.load();
            bestIndex = i;
            found = true;
        }
    }

    if (!found) return {};
    servers_[bestIndex].handleRequest();
    return {.routed = true, .serverIndex = bestIndex};
}

Algorithm parseAlgorithm(const std::string& value) {
    if (value == "rr" || value == "round-robin" || value == "roundrobin") return Algorithm::RoundRobin;
    if (value == "least" || value == "least-loaded" || value == "leastloaded") return Algorithm::LeastLoaded;
    throw std::invalid_argument("Unknown algorithm: " + value);
}
