#pragma once

namespace life {

class Application {
public:
    int run(int argc, char* argv[]) const;

private:
    static void printUsage(const char* executable);
};

} // namespace life
