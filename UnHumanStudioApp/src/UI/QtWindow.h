#pragma once
#include "Core/Window.h"
#include <QWindow>
#include <QVulkanInstance>

class QtWindow : public UHE::Window {
public:
    QtWindow(const UHE::WindowProps& props);
    virtual ~QtWindow();

    void OnUpdate() override;
    u32 GetWidth() const override;
    u32 GetHeight() const override;

    void SetEventCallback(const EventCallbackFn& callback) override;
    void SetVSync(bool enabled) override;
    bool IsVSync() const override;

    void* GetNativeWindow() const override { return nullptr; } // No GLFW window!
    void* GetNativeOSWindowHandle() const override { return m_Window ? (void*)m_Window->winId() : nullptr; }
    
    std::function<void*(void*)> GetSurfaceCreateCallback() const override;
    std::vector<const char*> GetRequiredVulkanInstanceExtensions() const override;

    QWindow* GetQWindow() const { return m_Window; }
    QVulkanInstance* GetVulkanInstance() const { return m_VulkanInstance; }

private:
    QWindow* m_Window = nullptr;
    QVulkanInstance* m_VulkanInstance = nullptr;
    VkSurfaceKHR m_Surface = VK_NULL_HANDLE;
    UHE::WindowProps m_Props;
    EventCallbackFn m_EventCallback;
    bool m_VSync = false;
};
