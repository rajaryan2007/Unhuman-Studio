#include "uhepch.h"
#include "GLFWWindow.h"

#ifdef UHE_PLATFORM_WINDOWS
	#define GLFW_EXPOSE_NATIVE_WIN32
#elif defined(UHE_PLATFORM_LINUX) || defined(__linux__)
	#define GLFW_EXPOSE_NATIVE_X11
#endif
#include <GLFW/glfw3native.h>

#include "Core/Log.h"
#include "Events/ApplicationEvent.h"
#include "Events/KeyEvent.h"
#include "Events/MouseEvent.h"

#include <stb_image.h>

namespace UHE {
static bool s_GLFWInitialized = false;

static void GLFWErrorCallback(int error, const char *descrioption) {
  UHE_CORE_ERROR("GLFW_ERROR({0}):{1}", error, descrioption);
}

Window *Window::Create(const WindowProps &props) {
  UHE_PROFILE_FUNCTION();
  return new GLFWWindow(props);
}
GLFWWindow::GLFWWindow(const WindowProps &props) {
  UHE_PROFILE_FUNCTION();
  Init(props);
}
GLFWWindow::~GLFWWindow() { Shutdown(); }

void GLFWWindow::Init(const WindowProps &props) {
  m_Data.Title = props.Title;
  m_Data.Width = props.Width;
  m_Data.Height = props.Height;

  UHE_CORE_INFO("CREATE WINDOW {0} : {1}, {2}", props.Title, props.Width,
               props.Height);

  if (!s_GLFWInitialized) {
    int success = glfwInit();
    UHE_CORE_ASSERT(success, "Could not initialize GLFW!");
    glfwSetErrorCallback(GLFWErrorCallback);
    s_GLFWInitialized = true;
  }

  // Tell GLFW we're using Vulkan, not OpenGL
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

  m_Window = glfwCreateWindow((int)props.Width, (int)props.Height,
                              m_Data.Title.c_str(), nullptr, nullptr);
  GLFWimage images[1];
  // font/icon loading disabled since VfsSystem is removed
  // const std::string path = UHE::FileSystem::Get().Resolve("icon/ace.jpg");
  /*
  images[0].pixels =
      stbi_load(path.c_str(), &images[0].width, &images[0].height, 0, 4);
  if (images[0].pixels) {
    glfwSetWindowIcon(m_Window, 1, images);
    stbi_image_free(images[0].pixels);
  } else {
    images[0].pixels =
        stbi_load(path.c_str(), &images[0].width, &images[0].height, 0, 4);
    if (images[0].pixels) {
      glfwSetWindowIcon(m_Window, 1, images);
      stbi_image_free(images[0].pixels);
    } else {
      UHE_CORE_WARN("Could not load window icon.");
    }
  }
  */

  glfwSetWindowUserPointer(m_Window, &m_Data);
  SetVSync(false);

  // If ImGui backend installed callbacks earlier with install_callbacks=true,
  // it saved previous callbacks and chained them. When using
  // install_callbacks=false we must forward the callbacks manually; ensure
  // backend data is initialized by setting current context.

  // set GLFW callbacks here
  glfwSetWindowSizeCallback(
      m_Window, [](GLFWwindow *window, int width, int height) {
        WindowData &data = *(WindowData *)glfwGetWindowUserPointer(window);

        WindowResizeEvent event(width, height);
        data.Width = width;
        data.Height = height;
        data.EventCallback(event);
      });
  glfwSetWindowCloseCallback(m_Window, [](GLFWwindow *window) {
    WindowData &data = *(WindowData *)glfwGetWindowUserPointer(window);
    WindowCloseEvent event;
    data.EventCallback(event);
  });
  glfwSetKeyCallback(m_Window, [](GLFWwindow *window, int key, int scancode,
                                  int action, int mods) {
    WindowData &data = *(WindowData *)glfwGetWindowUserPointer(window);
    switch (action) {
    case GLFW_PRESS: {
      KeyPressedEvent event(key, 0);
      data.EventCallback(event);
      break;
    }
    case GLFW_RELEASE: {
      KeyReleasedEvent event(key);
      data.EventCallback(event);
      break;
    }
    case GLFW_REPEAT: {
      KeyPressedEvent event(key, 1);
      data.EventCallback(event);
      break;
    }
    }
  });
  glfwSetCharCallback(m_Window, [](GLFWwindow *window, unsigned int keycode) {
    WindowData &data = *(WindowData *)glfwGetWindowUserPointer(window);

    KeyTypedEvent event(keycode);
    data.EventCallback(event);
  });

  glfwSetMouseButtonCallback(
      m_Window, [](GLFWwindow *window, int button, int action, int mods) {
        WindowData &data = *(WindowData *)glfwGetWindowUserPointer(window);

        switch (action) {
        case GLFW_PRESS: {
          MouseButtonPressedEvent event(button);
          data.EventCallback(event);
          break;
        }
        case GLFW_RELEASE: {
          MouseButtonReleasedEvent event(button);
          data.EventCallback(event);
          break;
        }
        }
      });

  glfwSetScrollCallback(
      m_Window, [](GLFWwindow *window, double xOffset, double yOffset) {
        WindowData &data = *(WindowData *)glfwGetWindowUserPointer(window);

        MouseScrolledEvent event((float)xOffset, (float)yOffset);
        data.EventCallback(event);
      });

  glfwSetCursorPosCallback(
      m_Window, [](GLFWwindow *window, double xPos, double yPos) {
        WindowData &data = *(WindowData *)glfwGetWindowUserPointer(window);

        MouseMovedEvent event((float)xPos, (float)yPos);
        data.EventCallback(event);
      });
}

void GLFWWindow::Shutdown() {
  UHE_PROFILE_FUNCTION();
  glfwDestroyWindow(m_Window);
  /*--s_GLFWindowCount;
  if(s_GLFWindowCount == 0) {
          glfwTerminate();
  }*/
}

void GLFWWindow::OnUpdate() {
  glfwPollEvents();
}

void GLFWWindow::SetVSync(bool enabled) {
  // Vulkan vsync is handled by swapchain present mode, not glfwSwapInterval
  m_Data.VSync = enabled;
}

bool GLFWWindow::IsVSync() const { return m_Data.VSync; }

void* GLFWWindow::GetNativeOSWindowHandle() const {
#ifdef UHE_PLATFORM_WINDOWS
	return (void*)glfwGetWin32Window(m_Window);
#elif defined(UHE_PLATFORM_LINUX) || defined(__linux__)
	return (void*)(uintptr_t)glfwGetX11Window(m_Window);
#else
	return nullptr;
#endif
}

std::vector<const char*> GLFWWindow::GetRequiredVulkanInstanceExtensions() const {
    u32 glfwExtensionCount = 0;
    const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
    if (!glfwExtensions) return {};
    return std::vector<const char*>(glfwExtensions, glfwExtensions + glfwExtensionCount);
}

std::function<void*(void*)> GLFWWindow::GetSurfaceCreateCallback() const {
    GLFWwindow* window = m_Window;
    return [window](void* vkInstance) -> void* {
        VkSurfaceKHR surface = VK_NULL_HANDLE;
        if (glfwCreateWindowSurface((VkInstance)vkInstance, window, nullptr, &surface) != VK_SUCCESS) {
            return nullptr;
        }
        return (void*)surface;
    };
}

} // namespace UHE
