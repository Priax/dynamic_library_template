#ifndef DLLOADER_HPP_
#define DLLOADER_HPP_

#include <iostream>
#include <dlfcn.h>
#include <memory>
#include <functional>
#include <stdexcept>

namespace LLoader {
    template <typename T>
    class DLLoader {
    public:
        DLLoader(const std::string &path) {
            void *handle = dlopen(path.c_str(), RTLD_LAZY);
            if (!handle) {
                throw std::runtime_error(dlerror());
            }

            _libHandle = std::shared_ptr<void>(handle, [](void *h) {
                dlclose(h);
            });
        }

        std::shared_ptr<T> getInstance(const std::string &factorySym) {
            dlerror();
            
            using CreateFunc = T *(*)();
            CreateFunc create = reinterpret_cast<CreateFunc>(dlsym(_libHandle.get(), factorySym.c_str()));
            
            const char *error = dlerror();
            if (error) {
                throw std::runtime_error(error);
            }

            T *rawPtr = create();

            std::shared_ptr<void> keepAlive = _libHandle;
            
            return std::shared_ptr<T>(rawPtr, [keepAlive](T *p) {
                delete p; 
            });
        }

    private:
        std::shared_ptr<void> _libHandle;
    };
}

#endif /* !DLLOADER_HPP_ */
