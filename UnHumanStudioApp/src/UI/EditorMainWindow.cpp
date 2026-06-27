#include "EditorMainWindow.h"

#include <QApplication>
#include <QDockWidget>
#include <QMenuBar>
#include <QTreeView>
#include <QListView>
#include <QFormLayout>
#include <QLabel>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QWindow>
#include <QWidget>
#include <QCloseEvent>
#include "QtWindow.h"

#include "Core/Application.h"
#include "Core/Window.h"

EditorMainWindow::EditorMainWindow(QWindow* engineWindow, QWidget* parent)
    : QMainWindow(parent), m_EngineApp(nullptr) {
    
    setWindowTitle("UnHumanStudio - Video Editor");
    resize(1920, 1080);

    ApplyDarkTheme();
    SetupUI(engineWindow);
}

void EditorMainWindow::SetEngineApp(UHE::Application* engineApp) {
    m_EngineApp = engineApp;
    
    // Setup Engine tick timer now that we have the app
    connect(&m_EngineTimer, &QTimer::timeout, this, [this]() {
        if (m_EngineApp) {
            m_EngineApp->RunFrame();
        }
    });
    m_EngineTimer.start(16); // ~60 FPS

    // Ensure engine shuts down BEFORE Qt destroys windows
    connect(qApp, &QCoreApplication::aboutToQuit, this, [this]() {
        m_EngineTimer.stop();
        if (m_EngineApp) {
            delete m_EngineApp;
            m_EngineApp = nullptr;
        }
    });
}

EditorMainWindow::~EditorMainWindow() {
    m_EngineTimer.stop();
    // In case it wasn't deleted in closeEvent
    if (m_EngineApp) {
        delete m_EngineApp;
        m_EngineApp = nullptr;
    }
}

void EditorMainWindow::closeEvent(QCloseEvent* event) {
    m_EngineTimer.stop();
    if (m_EngineApp) {
        // Delete the engine right now to safely shut down the Vulkan Renderer
        // BEFORE Qt destroys the native window and surface.
        delete m_EngineApp;
        m_EngineApp = nullptr;
    }
    QMainWindow::closeEvent(event);
}

void EditorMainWindow::SetupUI(QWindow* engineWindow) {
    // 1. Setup Menu Bar
    QMenu* fileMenu = menuBar()->addMenu("&File");
    QAction* exitAction = fileMenu->addAction("E&xit");
    connect(exitAction, &QAction::triggered, this, &QApplication::quit);

    QMenu* viewMenu = menuBar()->addMenu("&View");

    // 2. Setup Central Widget (Vulkan Engine Viewport)
    if (engineWindow) {
        QWidget* viewport = QWidget::createWindowContainer(engineWindow, this);
        setCentralWidget(viewport);
    }

    // 3. Setup Media Bin Dock (Left)
    QDockWidget* mediaBinDock = new QDockWidget("Media Bin", this);
    mediaBinDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    QTreeView* mediaTreeView = new QTreeView(mediaBinDock);
    mediaBinDock->setWidget(mediaTreeView);
    addDockWidget(Qt::LeftDockWidgetArea, mediaBinDock);
    viewMenu->addAction(mediaBinDock->toggleViewAction());

    // 4. Setup Inspector / Properties Dock (Right)
    QDockWidget* inspectorDock = new QDockWidget("Inspector", this);
    inspectorDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    QWidget* inspectorContent = new QWidget(inspectorDock);
    QFormLayout* formLayout = new QFormLayout(inspectorContent);
    formLayout->addRow("Position X:", new QLabel("0.0", inspectorContent));
    formLayout->addRow("Position Y:", new QLabel("0.0", inspectorContent));
    formLayout->addRow("Scale:", new QLabel("1.0", inspectorContent));
    inspectorDock->setWidget(inspectorContent);
    addDockWidget(Qt::RightDockWidgetArea, inspectorDock);
    viewMenu->addAction(inspectorDock->toggleViewAction());

    // 5. Setup Timeline Dock (Bottom)
    QDockWidget* timelineDock = new QDockWidget("Timeline", this);
    timelineDock->setAllowedAreas(Qt::BottomDockWidgetArea | Qt::TopDockWidgetArea);
    QGraphicsScene* timelineScene = new QGraphicsScene(timelineDock);
    timelineScene->addText("Timeline Tracks will go here...");
    QGraphicsView* timelineView = new QGraphicsView(timelineScene, timelineDock);
    timelineDock->setWidget(timelineView);
    addDockWidget(Qt::BottomDockWidgetArea, timelineDock);
    viewMenu->addAction(timelineDock->toggleViewAction());
}

void EditorMainWindow::ApplyDarkTheme() {
    // Professional Dark Theme Palette
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(43, 43, 43));
    darkPalette.setColor(QPalette::WindowText, Qt::white);
    darkPalette.setColor(QPalette::Base, QColor(25, 25, 25));
    darkPalette.setColor(QPalette::AlternateBase, QColor(43, 43, 43));
    darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
    darkPalette.setColor(QPalette::ToolTipText, Qt::white);
    darkPalette.setColor(QPalette::Text, Qt::white);
    darkPalette.setColor(QPalette::Button, QColor(43, 43, 43));
    darkPalette.setColor(QPalette::ButtonText, Qt::white);
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::HighlightedText, Qt::black);

    this->setPalette(darkPalette);
    
    // Some basic CSS for a polished look
    this->setStyleSheet(
        "QToolTip { color: #ffffff; background-color: #2a82da; border: 1px solid white; }"
        "QMainWindow::separator { background-color: #3b3b3b; width: 4px; height: 4px; }"
        "QMainWindow::separator:hover { background-color: #2a82da; }"
        "QDockWidget::title { background: #323232; padding-left: 5px; padding-top: 2px; }"
        "QMenuBar { background-color: #2b2b2b; color: white; }"
        "QMenuBar::item:selected { background-color: #3b3b3b; }"
        "QMenu { background-color: #2b2b2b; color: white; border: 1px solid #3b3b3b; }"
        "QMenu::item:selected { background-color: #2a82da; }"
    );
}
