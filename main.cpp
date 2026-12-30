#include <array>
#include <cstddef>
#include <cstdint>
#include <format>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <vulkan/vk_platform.h>
#include <vulkan/vulkan_core.h>

#include "bmp.h"
#include "capture_pass.h"
#include "error.h"
#include "file.h"
#include "scene_pass.h"
#include "scoped.h"
#include "vk_command.h"
#include "vk_device.h"
#include "vk_memory.h"
#include "vk_pfn.h"
#include "vk_queue.h"
#include "vk_result.h"
#include "vk_struct.h"

namespace {
vvvv::Error run();
} // namespace

int main()
{
    const auto err = run();
    if (err.has()) {
        std::cerr << "Error: " << err.message() << "\n";
        return 1;
    }
    return 0;
}

namespace {
struct VkDispatchTable {
public:
    vvvv::Error resolveFrom(VkInstance instance) noexcept
    {
        vkCreateDebugUtilsMessenger = vvvv::resolveVkInstanceProcAddr<PFN_vkCreateDebugUtilsMessengerEXT>(instance, "vkCreateDebugUtilsMessengerEXT");
        if (vkCreateDebugUtilsMessenger == nullptr) {
            return vvvv::Error("vkCreateDebugUtilsMessengerEXT not available");
        }

        vkDestroyDebugUtilsMessenger = vvvv::resolveVkInstanceProcAddr<PFN_vkDestroyDebugUtilsMessengerEXT>(instance, "vkDestroyDebugUtilsMessengerEXT");
        if (vkDestroyDebugUtilsMessenger == nullptr) {
            return vvvv::Error("vkDestroyDebugUtilsMessengerEXT not available");
        }

        return vvvv::Error::none();
    }

public:
    PFN_vkCreateDebugUtilsMessengerEXT vkCreateDebugUtilsMessenger = nullptr;
    PFN_vkDestroyDebugUtilsMessengerEXT vkDestroyDebugUtilsMessenger = nullptr;
};
} // namespace

namespace {
VKAPI_ATTR VkBool32 VKAPI_CALL vkDebugUtilsMessengerCallback(
    VkDebugUtilsMessageSeverityFlagBitsEXT severity,
    VkDebugUtilsMessageTypeFlagsEXT types,
    const VkDebugUtilsMessengerCallbackDataEXT* data,
    void* userData
);
} // namespace

namespace {
vvvv::Error run()
{
    VkAllocationCallbacks* allocator = nullptr;

    vvvv::Scoped<VkInstance> instance {};
    {
        const auto appInfo = vvvv::vkStruct<VkApplicationInfo>([](auto& v) {
            v.pApplicationName = "vvvv";
            v.apiVersion = VK_MAKE_API_VERSION(0, 1, 4, 0);
        });

        const auto layerNames = std::to_array({
            "VK_LAYER_KHRONOS_validation",
        });
        const auto extensionNames = std::to_array({
            VK_EXT_DEBUG_UTILS_EXTENSION_NAME,
        });

        const auto info = vvvv::vkStruct<VkInstanceCreateInfo>(
            vvvv::VkStructOptions<VkInstanceCreateInfo>::enabledLayerNames(layerNames),
            vvvv::VkStructOptions<VkInstanceCreateInfo>::enabledExtensionNames(extensionNames),
            [&](auto& v) {
                v.pApplicationInfo = &appInfo;
            }
        );

        VkInstance h = VK_NULL_HANDLE;
        const auto r = vkCreateInstance(&info, allocator, &h);
        if (r != VK_SUCCESS) {
            return vvvv::Error::wrap("creating VkInstance", vvvv::vkResultError(r));
        }

        instance = vvvv::Scoped(h, { .allocator = allocator });
        std::cout << "VkInstance: " << instance.value() << "\n";

        std::cout << "VkInstance layers:\n";
        for (const auto& name : layerNames) {
            std::cout << "- " << name << "\n";
        }

        std::cout << "VkInstance extensions:\n";
        for (const auto& name : extensionNames) {
            std::cout << "- " << name << "\n";
        }
    }

    VkDispatchTable dispatchTable {};
    {
        const auto err = dispatchTable.resolveFrom(instance.value());
        if (err.has()) {
            return vvvv::Error::wrap("resolving VkInstance dispatch table", err);
        }
    }

    vvvv::Scoped<VkDebugUtilsMessengerEXT> debugMessenger {};
    {
        const auto info = vvvv::vkStruct<VkDebugUtilsMessengerCreateInfoEXT>([&](auto& v) {
            v.messageSeverity = static_cast<VkFlags>(0)
                | VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT
                | VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT
                | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT
                | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
            v.messageType = static_cast<VkFlags>(0)
                | VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT
                | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT
                | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT
                | VK_DEBUG_UTILS_MESSAGE_TYPE_DEVICE_ADDRESS_BINDING_BIT_EXT;
            v.pfnUserCallback = vkDebugUtilsMessengerCallback;
        });

        VkDebugUtilsMessengerEXT h = VK_NULL_HANDLE;
        const auto r = dispatchTable.vkCreateDebugUtilsMessenger(instance.value(), &info, allocator, &h);
        if (r != VK_SUCCESS) {
            return vvvv::Error::wrap("creating VkDebugUtilsMessenger", vvvv::vkResultError(r));
        }

        debugMessenger = vvvv::Scoped(
            h,
            {
                .instance = instance.value(),
                .allocator = allocator,
                .vkDestroyDebugUtilsMessenger = dispatchTable.vkDestroyDebugUtilsMessenger,
            }
        );
        std::cout << "VkDebugUtilsMessenger: " << debugMessenger.value() << "\n";
    }

    VkPhysicalDevice physicalDevice {};
    uint32_t queueFamilyIndex {};
    {
        std::vector<VkPhysicalDevice> physicalDevices {};
        {
            auto r = vvvv::enumerateVkPhysicalDevices(instance.value());
            if (!r.isOK()) {
                return vvvv::Error::wrap("enumerating VkPhysicalDevices", r.error());
            }

            physicalDevices = std::move(r.ok());
        }
        {
            const auto queueFlags = static_cast<VkQueueFlags>(VK_QUEUE_GRAPHICS_BIT);
            for (const auto& device : physicalDevices) {
                const auto props = vvvv::enumerateVkQueueFamilyProperties(device);
                const auto r = vvvv::findVkQueueFamilyIndex(props, queueFlags);
                if (r.has_value()) {
                    physicalDevice = device;
                    queueFamilyIndex = *r;
                    break;
                }
            }
            if (physicalDevice == VK_NULL_HANDLE) {
                return vvvv::Error::wrap(
                    "finding VkPhysicalDevice",
                    vvvv::Error(std::format("no suitable device (queueFlags: {})", queueFlags))
                );
            }
        }

        std::cout << "VkPhysicalDevice: " << physicalDevice << "\n";
        std::cout << "VkQueueFamilyIndex: " << queueFamilyIndex << "\n";
    }

    VkPhysicalDeviceMemoryProperties memoryProperties {};
    {
        auto props = vvvv::vkStruct<VkPhysicalDeviceMemoryProperties2>();
        vkGetPhysicalDeviceMemoryProperties2(physicalDevice, &props);
        memoryProperties = props.memoryProperties;
    }

    vvvv::Scoped<VkDevice> device {};
    VkQueue queue {};
    {
        {
            auto feature11 = vvvv::vkStruct<VkPhysicalDeviceVulkan11Features>([](auto& v) {
                v.shaderDrawParameters = VK_TRUE;
            });
            auto feature13 = vvvv::vkStruct<VkPhysicalDeviceVulkan13Features>([](auto& v) {
                v.synchronization2 = VK_TRUE;
                v.dynamicRendering = VK_TRUE;
            });

            const auto queuePriorities = std::to_array({ 1.0F });
            const auto queueCreateInfos = std::to_array({
                vvvv::vkStruct<VkDeviceQueueCreateInfo>(
                    vvvv::VkStructOptions<VkDeviceQueueCreateInfo>::queuePriorities(queuePriorities),
                    [&](auto& v) {
                        v.queueFamilyIndex = queueFamilyIndex;
                    }
                ),
            });

            const auto info = vvvv::vkStruct<VkDeviceCreateInfo>(
                vvvv::VkStructOptions<VkDeviceCreateInfo>::queueCreateInfos(queueCreateInfos),
                [&](auto& v) {
                    v.pNext = vvvv::ChainVkBaseOutStructures()(feature11, feature13);
                }
            );

            VkDevice h = VK_NULL_HANDLE;
            const auto r = vkCreateDevice(physicalDevice, &info, allocator, &h);
            if (r != VK_SUCCESS) {
                return vvvv::Error::wrap("creating VkDevice", vvvv::vkResultError(r));
            }

            device = vvvv::Scoped(h, { .allocator = allocator });
        }

        vkGetDeviceQueue(device.value(), queueFamilyIndex, 0, &queue);

        std::cout << "VkDevice: " << device.value() << "\n";
        std::cout << "VkQueue: " << queue << "\n";
    }

    vvvv::Scoped<VkCommandPool> commandPool {};
    {
        const auto info = vvvv::vkStruct<VkCommandPoolCreateInfo>([&](auto& v) {
            v.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
            v.queueFamilyIndex = queueFamilyIndex;
        });

        VkCommandPool h = VK_NULL_HANDLE;
        const auto r = vkCreateCommandPool(device.value(), &info, allocator, &h);
        if (r != VK_SUCCESS) {
            return vvvv::Error::wrap("creating VkCommandPool", vvvv::vkResultError(r));
        }

        commandPool = vvvv::Scoped(h, { .device = device.value(), .allocator = allocator });
        std::cout << "VkCommandPool: " << commandPool.value() << "\n";
    }

    vvvv::Scoped<vvvv::OnVkDeviceMemory<VkImage>> outputImage {};
    {
        vvvv::Scoped<VkImage> image {};
        {
            const auto info = vvvv::vkStruct<VkImageCreateInfo>(
                vvvv::VkStructOptions<VkImageCreateInfo>::plain(),
                [&](auto& v) {
                    v.imageType = VK_IMAGE_TYPE_2D;
                    v.format = VK_FORMAT_B8G8R8A8_UNORM;
                    v.extent = VkExtent3D { .width = 512, .height = 512, .depth = 1 };
                    v.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
                }
            );

            VkImage h = VK_NULL_HANDLE;
            const auto r = vkCreateImage(device.value(), &info, allocator, &h);
            if (r != VK_SUCCESS) {
                return vvvv::Error::wrap("creating VkImage for output image", vvvv::vkResultError(r));
            }

            image = vvvv::Scoped(h, { .device = device.value(), .allocator = allocator });
        }

        vvvv::Scoped<VkDeviceMemory> memory {};
        {
            auto reqs = vvvv::vkStruct<VkMemoryRequirements2>();
            const auto info = vvvv::vkStruct<VkImageMemoryRequirementsInfo2>([&](auto& v) {
                v.image = image.value();
            });
            vkGetImageMemoryRequirements2(device.value(), &info, &reqs);

            uint32_t typeIndex = 0;
            {
                const auto typeBits = reqs.memoryRequirements.memoryTypeBits;
                const auto propFlags = static_cast<VkMemoryPropertyFlags>(VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
                const auto r = vvvv::findVkMemoryTypeIndex(memoryProperties, typeBits, propFlags);
                if (!r.has_value()) {
                    return vvvv::Error::wrap(
                        "finding VkDeviceMemory type index for output image",
                        vvvv::Error(std::format("no suitable type (typeBits: {}, propFlags: {})", typeBits, propFlags))
                    );
                }

                typeIndex = *r;
            }

            {
                const auto info = vvvv::vkStruct<VkMemoryAllocateInfo>([&](auto& v) {
                    v.allocationSize = reqs.memoryRequirements.size;
                    v.memoryTypeIndex = typeIndex;
                });

                VkDeviceMemory h = VK_NULL_HANDLE;
                const auto r = vkAllocateMemory(device.value(), &info, allocator, &h);
                if (r != VK_SUCCESS) {
                    return vvvv::Error::wrap("allocating VkDeviceMemory for output image", vvvv::vkResultError(r));
                }

                memory = vvvv::Scoped(h, { .device = device.value(), .allocator = allocator });
            }
        }
        {
            const auto infos = std::to_array({
                vvvv::vkStruct<VkBindImageMemoryInfo>([&](auto& v) {
                    v.image = image.value();
                    v.memory = memory.value();
                }),
            });

            const auto r = vkBindImageMemory2(device.value(), infos.size(), infos.data());
            if (r != VK_SUCCESS) {
                return vvvv::Error::wrap("binding VkImage memory for output image", vvvv::vkResultError(r));
            }
        }

        outputImage = vvvv::Scoped(
            vvvv::OnVkDeviceMemory(image.release(), memory.release()),
            {
                .value = {
                    .device = device.value(),
                    .allocator = allocator,
                },
                .memory = {
                    .device = device.value(),
                    .allocator = allocator,
                },
            }
        );
    }

    vvvv::Scoped<VkCommandBuffer> commandBuffer {};
    {
        const auto info = vvvv::vkStruct<VkCommandBufferAllocateInfo>([&](auto& v) {
            v.commandPool = commandPool.value();
            v.commandBufferCount = 1;
        });

        VkCommandBuffer h = VK_NULL_HANDLE;
        const auto r = vkAllocateCommandBuffers(device.value(), &info, &h);
        if (r != VK_SUCCESS) {
            return vvvv::Error::wrap("allocating VkCommandBuffer", vvvv::vkResultError(r));
        }

        commandBuffer = vvvv::Scoped(h, { .device = device.value(), .commandPool = commandPool.value() });
    }

    vvvv::Scoped<VkFence> fence {};
    {
        const auto info = vvvv::vkStruct<VkFenceCreateInfo>();

        VkFence h = VK_NULL_HANDLE;
        const auto r = vkCreateFence(device.value(), &info, allocator, &h);
        if (r != VK_SUCCESS) {
            return vvvv::Error::wrap("creating VkFence", vvvv::vkResultError(r));
        }

        fence = vvvv::Scoped(h, { .device = device.value(), .allocator = allocator });
    }

    vvvv::ScenePass scenePass {};
    {
        auto r = vvvv::CreateScenePass()
                     .with([&](auto& opts) noexcept {
                         opts.device = device.value();
                         opts.outputImage = outputImage.value().value;
                         opts.allocator = allocator;
                     })();
        if (!r.isOK()) {
            return vvvv::Error::wrap("creating ScenePass", r.error());
        }

        scenePass = std::move(r.ok());
    }

    vvvv::CapturePass capturePass {};
    {
        auto r = vvvv::CreateCapturePass()
                     .with([&](auto& opts) noexcept {
                         opts.memoryProperties = memoryProperties;
                         opts.device = device.value();
                         opts.image = outputImage.value().value;
                         opts.imageLayout = VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL;
                         opts.extent = VkExtent2D { .width = 512, .height = 512 };
                         opts.bytesPerPixel = 4;
                         opts.allocator = allocator;
                     })();
        if (!r.isOK()) {
            return vvvv::Error::wrap("creating CapturePass", r.error());
        }

        capturePass = std::move(r.ok());
    }

    constexpr size_t renderFrameCount = 10;
    for (size_t i = 0; i < renderFrameCount; ++i) {
        {
            const auto r = vkResetCommandBuffer(commandBuffer.value(), 0);
            if (r != VK_SUCCESS) {
                return vvvv::Error::wrap("resetting VkCommandBuffer", vvvv::vkResultError(r));
            }
        }
        {
            const auto fences = std::to_array({ fence.value() });

            const auto r = vkResetFences(device.value(), fences.size(), fences.data());
            if (r != VK_SUCCESS) {
                return vvvv::Error::wrap("resetting VkFence", vvvv::vkResultError(r));
            }
        }
        {
            const auto record = [&](auto commandBuffer) {
                if (i == 0) {
                    const auto barriers = std::to_array({
                        vvvv::vkStruct<VkImageMemoryBarrier2>([&](auto& v) {
                            v.srcStageMask = VK_PIPELINE_STAGE_2_NONE;
                            v.srcAccessMask = VK_ACCESS_2_NONE;
                            v.dstStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
                            v.dstAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
                            v.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
                            v.newLayout = VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL;
                            v.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
                            v.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
                            v.image = outputImage.value().value;
                            v.subresourceRange = VkImageSubresourceRange {
                                .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                                .levelCount = 1,
                                .layerCount = 1,
                            };
                        }),
                    });

                    const auto info = vvvv::vkStruct<VkDependencyInfo>([&](auto& v) {
                        v.imageMemoryBarrierCount = barriers.size();
                        v.pImageMemoryBarriers = barriers.data();
                    });

                    vkCmdPipelineBarrier2(commandBuffer, &info);
                }

                scenePass.record(commandBuffer);

                if (i == renderFrameCount - 1) {
                    capturePass.record(
                        commandBuffer,
                        VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                        VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
                        VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                        VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT
                    );
                }
            };

            const auto info = vvvv::vkStruct<VkCommandBufferBeginInfo>();

            const auto err = vvvv::withVkCommandBufferRecording(commandBuffer.value(), info, record);
            if (err.has()) {
                return vvvv::Error::wrap("recording to VkCommandBuffer", err);
            }
        }
        {
            const auto commandBuffers = std::to_array({ commandBuffer.value() });

            const auto infos = std::to_array({
                vvvv::vkStruct<VkSubmitInfo>([&](auto& v) {
                    v.commandBufferCount = commandBuffers.size();
                    v.pCommandBuffers = commandBuffers.data();
                }),
            });

            const auto r = vkQueueSubmit(queue, infos.size(), infos.data(), fence.value());
            if (r != VK_SUCCESS) {
                return vvvv::Error::wrap("submitting to VkQueue", vvvv::vkResultError(r));
            }
        }
        {
            const auto fences = std::to_array({ fence.value() });

            const auto r = vkWaitForFences(device.value(), fences.size(), fences.data(), VK_TRUE, UINT64_MAX);
            if (r != VK_SUCCESS) {
                return vvvv::Error::wrap("waiting for VkFence", vvvv::vkResultError(r));
            }
        }

        if (i == renderFrameCount - 1) {
            std::vector<std::byte> bmp {};
            {
                auto r = vvvv::BMPEncoder().encode(capturePass.pixels(), 512, 512, 4);
                if (!r.isOK()) {
                    return vvvv::Error::wrap("encoding the captured pixels to BMP", r.error());
                }

                bmp = std::move(r.ok());
            }
            {
                const auto err = vvvv::FileWriter().write("output.bmp", bmp);
                if (err.has()) {
                    return vvvv::Error::wrap("writing output.bmp", err);
                }
            }
        }
    }

    std::cout << "Completed\n";
    return vvvv::Error::none();
}
} // namespace

namespace {
VKAPI_ATTR VkBool32 VKAPI_CALL vkDebugUtilsMessengerCallback(
    const VkDebugUtilsMessageSeverityFlagBitsEXT severity,
    VkDebugUtilsMessageTypeFlagsEXT types,
    const VkDebugUtilsMessengerCallbackDataEXT* const data,
    void* const /* userData */
)
{
    std::string b {};
    b.reserve(512);

    constexpr auto severityLabelSet = std::to_array({
        std::pair { VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT, "VERBOSE" },
        std::pair { VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT, "INFO" },
        std::pair { VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT, "WARNING" },
        std::pair { VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT, "ERROR" },
    });
    for (const auto& [flag, label] : severityLabelSet) {
        if (severity == flag) {
            b += "[";
            b += label;
            b += "]";
            break;
        }
    }

    constexpr auto typeLabelSet = std::to_array({
        std::pair { VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT, "GENERAL" },
        std::pair { VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT, "VALIDATION" },
        std::pair { VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT, "PERFORMANCE" },
        std::pair { VK_DEBUG_UTILS_MESSAGE_TYPE_DEVICE_ADDRESS_BINDING_BIT_EXT, "DEVICE_ADDRESS_BINDING" },
    });
    b += "[";
    {
        bool first = true;
        for (const auto& [flag, label] : typeLabelSet) {
            if ((types & flag) != 0U) {
                if (!first) {
                    b += "|";
                    first = false;
                }
                b += label;
            }
        }
    }
    b += "]";

    if (data->pMessage != nullptr) {
        b += " ";
        b.append(data->pMessage);
    }

    b += "\n";

    std::cout << b;
    return VK_FALSE;
}
} // namespace
