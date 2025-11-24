#include <iostream>
#include "IPlugin.hpp"

class Plugin2 : public IPlugin {
    public:
        void hello() override {
            std::cout << "Hello from Plugin 2!" << std::endl;
        }
};

extern "C" IPlugin *createInstance() {
    return new Plugin2();
}

