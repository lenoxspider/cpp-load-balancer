#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "load_balancer.hpp"

struct Args {
    Algorithm algorithm = Algorithm::RoundRobin;
    int servers = 3;
    int requests = 10;
    std::vector<int> downServers1Based;
};

static void printUsage() {
    std::cout
        << "Usage:\n"
        << "  load-balancer.exe [--algo rr|least] [--servers N] [--requests N] [--down list]\n\n"
        << "Examples:\n"
        << "  load-balancer.exe --algo rr --servers 3 --requests 10\n"
        << "  load-balancer.exe --algo least --servers 4 --requests 12\n"
        << "  load-balancer.exe --algo rr --servers 3 --requests 10 --down 2,3\n";
}

static std::vector<int> parseDownList(const std::string& value) {
    std::vector<int> out;
    std::stringstream ss(value);
    std::string token;
    while (std::getline(ss, token, ',')) {
        if (token.empty()) continue;
        out.push_back(std::stoi(token));
    }
    return out;
}

static Args parseArgs(int argc, char** argv) {
    Args args;
    for (int i = 1; i < argc; i++) {
        std::string key = argv[i];
        if (key == "--help" || key == "-h") {
            printUsage();
            std::exit(0);
        }

        auto requireValue = [&](const std::string& flag) -> std::string {
            if (i + 1 >= argc) throw std::invalid_argument("Missing value for " + flag);
            return argv[++i];
        };

        if (key == "--algo") {
            args.algorithm = parseAlgorithm(requireValue("--algo"));
        } else if (key == "--servers") {
            args.servers = std::stoi(requireValue("--servers"));
        } else if (key == "--requests") {
            args.requests = std::stoi(requireValue("--requests"));
        } else if (key == "--down") {
            args.downServers1Based = parseDownList(requireValue("--down"));
        } else {
            throw std::invalid_argument("Unknown flag: " + key);
        }
    }

    if (args.servers < 1) throw std::invalid_argument("--servers must be >= 1");
    if (args.requests < 0) throw std::invalid_argument("--requests must be >= 0");
    for (int s : args.downServers1Based) {
        if (s < 1 || s > args.servers) {
            throw std::invalid_argument("--down server out of range: " + std::to_string(s));
        }
    }
    return args;
}

static std::vector<Server> makeServers(int count) {
    std::vector<Server> servers;
    servers.reserve(count);
    for (int i = 0; i < count; i++) {
        std::string name;
        if (i < 26) {
            name = std::string(1, static_cast<char>('A' + i));
        } else {
            name = "S" + std::to_string(i + 1);
        }
        servers.emplace_back(name);
    }
    return servers;
}

static void showServerStatus(const std::vector<Server>& servers) {
    std::cout << "\nServer Status:\n";
    for (std::size_t i = 0; i < servers.size(); i++) {
        const auto& s = servers[i];
        std::cout << (i + 1) << ") " << s.name()
                  << " - Load: " << s.load()
                  << " - " << (s.active() ? "ACTIVE" : "DOWN")
                  << "\n";
    }
}

int main(int argc, char** argv) {
    try {
        Args args = parseArgs(argc, argv);

        auto servers = makeServers(args.servers);
        for (int down : args.downServers1Based) {
            servers[static_cast<std::size_t>(down - 1)].setActive(false);
        }

        LoadBalancer lb(std::move(servers), args.algorithm);

        std::cout << "Algorithm: " << (lb.algorithm() == Algorithm::RoundRobin ? "Round Robin" : "Least Loaded") << "\n";
        std::cout << "Servers: " << args.servers << " | Requests: " << args.requests << "\n";

        for (int i = 0; i < args.requests; i++) {
            RouteResult result = lb.distributeRequest();
            if (!result.routed) {
                std::cout << "Request " << (i + 1) << ": dropped (no active servers)\n";
                continue;
            }

            const auto& server = lb.servers()[result.serverIndex];
            std::cout << "Request " << (i + 1) << " -> " << server.name() << " (load: " << server.load() << ")\n";
        }

        showServerStatus(lb.servers());
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n\n";
        printUsage();
        return 1;
    }
}

