#include "QtWindow.h"
#include <QGuiApplication>
#include <stdexcept>
#include "Core/Log.h"

QtWindow::QtWindow(const UHE::WindowProps& props) : m_Props(props) {
    m_VulkanInstance = new QVulkanInstance();
    m_Window = new QWindow();
    m_Window->setSurfaceType(QSurface::VulkanSurface);
    m_Window->setVulkanInstance(m_VulkanInstance);
    m_Window->resize(m_Props.Width, m_Props.Height);
    m_Window->setTitle(QString::fromStdString(m_Props.Title));
}

std::function<void*(void*)> QtWindow::GetSurfaceCreateCallback() const {
    return [this](void* vkInstance) -> void* {
        if (!vkInstance) return nullptr;

        // Cast away constness to modify members inside the lambda, or make members mutable,
        // or just capture by copy of pointers, but 'this' is const inside const method.
        // It's safer to do const_cast on 'this' since we are initializing.
        auto self = const_cast<QtWindow*>(this);

        if (self->m_Surface == VK_NULL_HANDLE) {
            self->m_VulkanInstance->setVkInstance((VkInstance)vkInstance);
            if (!self->m_VulkanInstance->create()) {
                qWarning("QVulkanInstance::create() failed!");
            }
            
            // The native window was already created when mainWindow->show() was called.
            // Just get the surface!
            self->m_Surface = self->m_VulkanInstance->surfaceForWindow(self->m_Window);
            if (self->m_Surface == VK_NULL_HANDLE) {
                qWarning("QVulkanInstance::surfaceForWindow() returned VK_NULL_HANDLE!");
            }
        }
        return (void*)self->m_Surface;
    };
}

std::vector<const char*> QtWindow::GetRequiredVulkanInstanceExtensions() const {
    std::vector<const char*> extensions = {"VK_KHR_surface"};
    QString platform = QGuiApplication::platformName();
    if (platform.contains("wayland")) {
        extensions.push_back("VK_KHR_wayland_surface");
    } else if (platform.contains("xcb")) {
        extensions.push_back("VK_KHR_xcb_surface");
    } else if (platform.contains("windows")) {
        extensions.push_back("VK_KHR_win32_surface");
    } else if (platform.contains("cocoa")) {
        extensions.push_back("VK_EXT_metal_surface");
    }
    return extensions;
}

QtWindow::~QtWindow() {
    // Note: The surface is manually destroyed in VulkanDevice::CleanupVulkan()
    // Detach the vulkan instance from the window so QWindow doesn't try to double-free the surface
    if (m_Window) {
        m_Window->setVulkanInstance(nullptr);
    }
    delete m_Window;
    delete m_VulkanInstance;
}

void QtWindow::OnUpdate() {
    // Handled by Qt event loop
}

u32 QtWindow::GetWidth() const {
    return m_Window ? m_Window->width() : 0;
}

u32 QtWindow::GetHeight() const {
    return m_Window ? m_Window->height() : 0;
}

void QtWindow::SetEventCallback(const EventCallbackFn& callback) {
    m_EventCallback = callback;
}

void QtWindow::SetVSync(bool enabled) {
    m_VSync = enabled;
}

bool QtWindow::IsVSync() const {
    return m_VSync;
}
