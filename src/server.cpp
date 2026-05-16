#include "server.hpp"

Server::Server(std::string name) : name_(std::move(name)) {}

const std::string& Server::name() const { return name_; }
int Server::load() const { return load_; }
bool Server::active() const { return active_; }

void Server::setActive(bool isActive) { active_ = isActive; }

void Server::handleRequest() {
    if (!active_) return;
    load_++;
}

void Server::resetLoad() { load_ = 0; }

