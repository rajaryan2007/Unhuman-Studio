#pragma once

#include "Core/Window.h"

#include <GLFW/glfw3.h>

namespace UHE {
	class GLFWWindow :public Window
	{
	public:
		GLFWWindow(const WindowProps& props);
		virtual ~GLFWWindow();

		void OnUpdate() override;

		inline unsigned int GetWidth() const override { return m_Data.Width; }
		inline unsigned int GetHeight() const override { return m_Data.Height; }
		

		//Window attributes
		inline void SetEventCallback(const EventCallbackFn& callback) override { m_Data.EventCallback = callback; }
		void SetVSync(bool enabled) override;
		bool IsVSync() const override;

		inline virtual void* GetNativeWindow() const override { return m_Window; }
		virtual void* GetNativeOSWindowHandle() const override;

		// Vulkan integration
		std::vector<const char*> GetRequiredVulkanInstanceExtensions() const override;
		std::function<void*(void*)> GetSurfaceCreateCallback() const override;

	private:
		virtual void Init(const WindowProps& props);
		virtual void Shutdown();	
	private:
		GLFWwindow* m_Window;
		struct WindowData
		{
			std::string Title;
			unsigned int Width, Height;
			bool VSync;
			EventCallbackFn EventCallback;
		};
		WindowData m_Data;
	};


}

