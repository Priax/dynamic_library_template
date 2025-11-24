#ifndef DLLOADER_HPP_
#define DLLOADER_HPP_

#include <iostream>
#include <dlfcn.h>
#include <memory>
#include <stdexcept>

namespace LLoader {
    template <typename T> class DLLoader;
}

template <typename T>
class LLoader::DLLoader {
    public:
        DLLoader() = default;
        DLLoader(const std::string &path);
        ~DLLoader();

        void loadInstance(const std::string &path);
        void unloadInstance();
        T *getInstance(std::string instance) const;

    private:
        void *_handle = nullptr;
};

template <typename T>
LLoader::DLLoader<T>::DLLoader(const std::string &path)
{
    this->loadInstance(path);
}

template <typename T>
LLoader::DLLoader<T>::~DLLoader()
{
    this->unloadInstance();
}

template <typename T>
void LLoader::DLLoader<T>::loadInstance(const std::string &path)
{
    this->_handle = dlopen(path.c_str(), RTLD_LAZY);
    if (!this->_handle)
        throw std::runtime_error(dlerror());
}

template <typename T>
void LLoader::DLLoader<T>::unloadInstance()
{
    if (this->_handle) {
        dlclose(this->_handle);
        this->_handle = nullptr;
    }
}

template <typename T>
T *LLoader::DLLoader<T>::getInstance(std::string instance) const
{
    typedef T *(*CreateInstanceFunc)();
    char *error = NULL;

    if (!this->_handle)
        return nullptr;
    dlerror();
    CreateInstanceFunc conversion = (CreateInstanceFunc)dlsym(this->_handle, instance.c_str());
    error = dlerror();
    if (error) {
        throw std::string(error);
    }
    return conversion();
}

#endif /* !DLLOADER_HPP_ */
