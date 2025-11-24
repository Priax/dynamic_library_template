#include <iostream>
#include <filesystem>
#include <memory>
#include "DLLoader.hpp"
#include "IPlugin.hpp"

namespace fs = std::filesystem;

void load_library(const std::string &path) {
    try {
        LLoader::DLLoader<IPlugin> loader(path);
        
        std::shared_ptr<IPlugin> plugin = loader.getInstance("createInstance");
        
        std::cout << "Loading " << path << "..." << std::endl;
        plugin->hello();

        auto graphicPlugin = std::dynamic_pointer_cast<IGraphicPlugin>(plugin);

        if (graphicPlugin) {
            std::cout << " -> Graphic plugin detected! Launching window..." << std::endl;
            graphicPlugin->initWindow();
        } else {
            std::cout << " -> Standard console plugin (no window)." << std::endl;
        }

    } catch (const std::exception& e) {
        std::cerr << "Error loading " << path << ": " << e.what() << std::endl;
    }
}

int main(void)
{
    try {
        std::string directory;

        std::cout << "Enter the directory where the .so files are located: ";
        std::cin >> directory;

        if (directory.empty()) return 1;
        if (directory.back() != '/') {
            directory += '/';
        }

        if (!fs::exists(directory) || !fs::is_directory(directory)) {
            std::cerr << "Invalid directory!" << std::endl;
            return 1;
        }

        for (const auto &entry : fs::directory_iterator(directory)) {
            if (entry.is_regular_file() && entry.path().extension() == ".so") {
                load_library(entry.path().string());
                std::cout << "-----------------------------------" << std::endl;
            }
        }

    } catch (const std::exception& e) {
        std::cerr << "Fatal Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
