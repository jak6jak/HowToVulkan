#define VULKAN_HPP_DISPATCH_LOADER_DYNAMIC 1
#define VULKAN_HPP_USE_STD_EXPECTED
#define VULKAN_HPP_NO_CONSTRUCTORS

#include <expected>
#include <iostream>
#include <vulkan/vulkan.hpp>
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

VULKAN_HPP_DEFAULT_DISPATCH_LOADER_DYNAMIC_STORAGE

// For functions returning bool
template<typename Func, typename... Args>
std::expected<void, std::string> sdl_check(Func&& func, Args&&... args) {
    if (func(std::forward<Args>(args)...)) {
        return {};
    }
    return std::unexpected(std::string(SDL_GetError()));
}

auto setup_instance() -> std::expected<VkInstance,std::string>
{
    if (auto init = sdl_check(SDL_Init,SDL_INIT_VIDEO); !init)
    {
        return std::unexpected(init.error());
    }
    if (auto vk = sdl_check(SDL_Vulkan_LoadLibrary,nullptr); !vk)
    {
        return std::unexpected(vk.error());
    }
    vk::ApplicationInfo appinfo {
        .pApplicationName = "How to Vulkan",
        .apiVersion = vk::ApiVersion14 // Use Vulkan 1.3
    };
    uint32_t instanceExtensionCount{0};
    char const* const* instanceExtensions {SDL_Vulkan_GetInstanceExtensions(&instanceExtensionCount)};
    vk::InstanceCreateInfo instanceCI {
        .pApplicationInfo = &appinfo,
        .enabledExtensionCount = instanceExtensionCount,
        .ppEnabledExtensionNames = instanceExtensions
    };
    std::expected<vk::Instance, vk::Result> instanceResult = vk::createInstance(instanceCI, nullptr);
    if (!instanceResult.has_value())
    {
        return std::unexpected(vk::to_string(instanceResult.error()));
    }
    auto instance = instanceResult.value();
    VULKAN_HPP_DEFAULT_DISPATCHER.init(instance);
    return instance;
}


int main()
{
    VULKAN_HPP_DEFAULT_DISPATCHER.init();
    if(auto instance = setup_instance(); instance.has_value())
    {

    }else
    {
        std::cout << instance.error() << std::endl;
    }

    return 0;
}