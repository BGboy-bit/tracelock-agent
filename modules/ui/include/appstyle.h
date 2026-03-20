#ifndef APPSTYLE_H
#define APPSTYLE_H

#include <QString>

namespace AppStyle {

inline QString stylesheet()
{
    return QStringLiteral(R"(
        * {
            font-family: "Microsoft YaHei", "Segoe UI", sans-serif;
            font-size: 13px;
            color: #223047;
        }

        QMainWindow, QWidget {
            background: #f4f7fb;
        }

        QFrame#sidebar {
            background: #0f172a;
            border: none;
        }

        QLabel#appTitle {
            color: #f8fafc;
            font-size: 22px;
            font-weight: 700;
        }

        QLabel#appSubtitle {
            color: #94a3b8;
            font-size: 12px;
        }

        QListWidget#navList {
            background: transparent;
            border: none;
            outline: none;
        }

        QListWidget#navList::item {
            color: #cbd5e1;
            border-radius: 12px;
            margin: 4px 10px;
            padding: 12px 14px;
        }

        QListWidget#navList::item:selected {
            background: #2563eb;
            color: #ffffff;
        }

        QListWidget#navList::item:hover {
            background: rgba(148, 163, 184, 0.18);
        }

        QLabel#sidebarNote {
            color: #94a3b8;
            font-size: 12px;
            padding: 8px 4px;
        }

        QFrame#topBar {
            background: transparent;
        }

        QLabel#pageTitle {
            font-size: 24px;
            font-weight: 700;
            color: #0f172a;
        }

        QLabel#pageHint {
            color: #64748b;
            font-size: 12px;
        }

        QLabel#runBadge {
            background: #e2e8f0;
            color: #334155;
            border-radius: 999px;
            padding: 6px 14px;
            font-weight: 600;
        }

        QFrame#card {
            background: #ffffff;
            border: 1px solid #e2e8f0;
            border-radius: 18px;
        }

        QLabel#cardTitle {
            color: #64748b;
            font-size: 12px;
            font-weight: 600;
        }

        QLabel#cardValue {
            color: #0f172a;
            font-size: 28px;
            font-weight: 700;
        }

        QLabel#cardHint {
            color: #94a3b8;
            font-size: 12px;
        }

        QLabel#sectionTitle {
            color: #0f172a;
            font-size: 16px;
            font-weight: 700;
        }

        QLabel#mutedLabel {
            color: #64748b;
            font-size: 12px;
        }

        QLineEdit, QPlainTextEdit, QTextBrowser, QComboBox, QSpinBox {
            background: #ffffff;
            border: 1px solid #d7deea;
            border-radius: 12px;
            padding: 8px 10px;
            selection-background-color: #2563eb;
        }

        QPlainTextEdit, QTextBrowser {
            padding: 10px;
        }

        QListWidget#directoryList {
            background: #ffffff;
            border: 1px solid #d7deea;
            border-radius: 12px;
            padding: 6px;
        }

        QTableWidget {
            background: #ffffff;
            border: 1px solid #d7deea;
            border-radius: 14px;
            gridline-color: #eef2f7;
            alternate-background-color: #f8fafc;
            selection-background-color: #dbeafe;
            selection-color: #0f172a;
        }

        QHeaderView::section {
            background: #f8fafc;
            color: #475569;
            font-weight: 700;
            border: none;
            border-bottom: 1px solid #e2e8f0;
            padding: 10px 8px;
        }

        QPushButton {
            background: #eef2ff;
            color: #1e3a8a;
            border: none;
            border-radius: 12px;
            padding: 10px 16px;
            font-weight: 600;
        }

        QPushButton:hover {
            background: #dbeafe;
        }

        QPushButton#primaryButton {
            background: #2563eb;
            color: #ffffff;
        }

        QPushButton#primaryButton:hover {
            background: #1d4ed8;
        }

        QPushButton#dangerButton {
            background: #fee2e2;
            color: #b91c1c;
        }

        QPushButton#dangerButton:hover {
            background: #fecaca;
        }

        QPushButton#ghostButton {
            background: #ffffff;
            color: #334155;
            border: 1px solid #d7deea;
        }

        QPushButton#ghostButton:hover {
            background: #f8fafc;
        }

        QCheckBox {
            spacing: 8px;
        }

        QStatusBar {
            background: #ffffff;
            border-top: 1px solid #e2e8f0;
        }
    )");
}

}

#endif // APPSTYLE_H
