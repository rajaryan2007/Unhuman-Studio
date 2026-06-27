#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QWindow>
#include <QTimer>
#include <memory>

#include "Core/Log.h"
#include "Core/Application.h"
#include "Core/Window.h"

#include "UI/EditorMainWindow.h"
#include "UI/QtWindow.h"

// Custom Application class for the editor
class EditorApp : public UHE::Application {
public:
    EditorApp(UHE::Window* window) : UHE::Application("UnHumanStudio Editor", window) {}
    ~EditorApp() = default;
};

int main(int argc, char *argv[]) {
    // Force Qt to use X11/XCB backend instead of Wayland.
    // Wayland natively forbids embedding foreign windows, which we need for GLFW -> Qt bridging.
    

    // Initialize Engine Core
    UHE::Log::Init();
    UHE_CORE_INFO("UnHumanStudio Editor Starting...");

    // Initialize Qt Application
    QApplication app(argc, argv);

    // Create the QtWindow natively using Wayland/Vulkan
    auto* qtWindow = new QtWindow(UHE::WindowProps("UnHumanStudio App", 1920, 1080));

    // Create the Main Editor Window with the QWindow BEFORE initializing the engine!
    // This allows QWidget::createWindowContainer to reparent the QWindow and create its native resources
    auto mainWindow = std::make_unique<EditorMainWindow>(qtWindow->GetQWindow());
    
    // Show the window first to force Qt to realize the native window.
    // If we initialize Vulkan before this, createWindowContainer will destroy the surface when it reparents/shows!
    mainWindow->show();

    // Now that the native window is stable, initialize the UHS Engine and Vulkan!
    EditorApp* engineApp = new EditorApp(qtWindow);
    mainWindow->SetEngineApp(engineApp);

    // Run Qt's event loop
    return app.exec();
}
