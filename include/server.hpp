#pragma once

#include <string>

class Server {
public:
    explicit Server(std::string name);

    const std::string& name() const;
    int load() const;
    bool active() const;

    void setActive(bool isActive);
    void handleRequest();
    void resetLoad();

private:
    std::string name_;
    int load_ = 0;
    bool active_ = true;
};

