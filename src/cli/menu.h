#pragma once
#include <string>

namespace cli {

class Menu {
public:
    explicit Menu(const std::string& conninfo);
    void run();

private:
    std::string conninfo_;
};

} // namespace cli
