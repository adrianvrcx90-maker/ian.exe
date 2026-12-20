#include <QApplication>
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("VillagePilotPro");
    app.setOrganizationName("VillagePilot");

    app.setStyleSheet(R"(
        QMainWindow, QWidget {
            background-color: #151521;
            color: #e2e8f0;
            font-family: 'Segoe UI', sans-serif;
            font-size: 13px;
        }
        #Sidebar {
            background-color: #11111b;
            border-right: 1px solid #262638;
            padding: 10px 6px;
            outline: none;
        }
        #Sidebar::item {
            padding: 11px 14px;
            margin: 2px 4px;
            border-radius: 7px;
            color: #94a3b8;
            font-weight: 500;
        }
        #Sidebar::item:hover { background-color: #1e1e30; color: #f8fafc; }
        #Sidebar::item:selected {
            background-color: #3b2667;
            border: 1px solid #7c3aed;
            color: #ffffff;
            font-weight: 600;
        }
        QGroupBox {
            background-color: #1b1b29;
            border: 1px solid #2a2a3d;
            border-radius: 8px;
            margin-top: 10px;
            padding: 14px 12px 12px 12px;
            font-weight: 600;
            color: #c4b5fd;
        }
        QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px; }
        QSpinBox, QComboBox, QLineEdit, QPlainTextEdit, QTableWidget, QListWidget {
            background-color: #12121c;
            border: 1px solid #2e2e44;
            border-radius: 6px;
            padding: 5px 8px;
            color: #f1f5f9;
        }
        QSpinBox:focus, QComboBox:focus, QLineEdit:focus { border: 1px solid #7c3aed; }
        QPushButton {
            background-color: #252538;
            border: 1px solid #383854;
            border-radius: 6px;
            padding: 7px 14px;
            color: #f8fafc;
            font-weight: 600;
        }
        QPushButton:hover { background-color: #32324d; }
        #PrimaryBtn { background-color: #6d28d9; border: 1px solid #8b5cf6; color: #ffffff; }
        #PrimaryBtn:hover { background-color: #7c3aed; }
        QCheckBox::indicator {
            width: 17px; height: 17px; border-radius: 4px;
            border: 1px solid #475569; background-color: #12121c;
        }
        QCheckBox::indicator:checked { background-color: #7c3aed; border: 1px solid #a78bfa; }
        QHeaderView::section {
            background-color: #1f1f30;
            color: #cbd5e1;
            padding: 6px;
            border: none;
            border-bottom: 1px solid #33334d;
            font-weight: 600;
        }
        QProgressBar {
            background-color: #11111a;
            border: 1px solid #2e2e44;
            border-radius: 6px;
            text-align: center;
            height: 22px;
            font-weight: bold;
        }
        QProgressBar::chunk { background-color: #7c3aed; border-radius: 5px; }
        #BottomBar { background-color: #101018; border-top: 1px solid #262638; }
    )");

    MainWindow window;
    window.show();
    return app.exec();
}