#pragma once

#include <QMainWindow>
#include <QTimer>
#include <QPointer>

namespace UHE {
    class Application;
}

class EditorMainWindow : public QMainWindow {

public:
    explicit EditorMainWindow(QWindow* engineWindow, QWidget* parent = nullptr);
    ~EditorMainWindow() override;

    void SetEngineApp(UHE::Application* engineApp);

protected:
    void closeEvent(QCloseEvent* event) override;

private:
    void SetupUI(QWindow* engineWindow);
    void ApplyDarkTheme();

    UHE::Application* m_EngineApp;
    QTimer m_EngineTimer;
};
