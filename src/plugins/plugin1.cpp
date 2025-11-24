#include <iostream>
#include "IPlugin.hpp"

class Plugin1 : public IPlugin {
    public:
        void hello() override {
            std::cout << "Hello from Plugin 1!" << std::endl;
        }
};

extern "C" IPlugin *createInstance() {
    return new Plugin1();
}

