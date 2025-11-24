#ifndef IPLUGIN_HPP_
#define IPLUGIN_HPP_

class IPlugin {
    public:
        virtual ~IPlugin() = default;
        virtual void hello() = 0;
};

class IGraphicPlugin : public virtual IPlugin {
    public:
        virtual void initWindow() = 0;
};

typedef IPlugin *(*CreateInstanceFunc)();

#endif /* !IPLUGIN_HPP_ */
