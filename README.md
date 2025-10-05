# QtQuick Calculator

A simple calculator app built with **Qt Quick** and **C++**.

## Purpose
The goal of this project is to **explore Qt Quick and QML–C++ integration**, not to implement calculator logic.  
The computation core (`CalcCore`) was **AI-generated** and serves only as a placeholder for demonstrating UI-to-C++ communication.

## Features
- QML UI using `GridLayout` and `ColumnLayout`
- C++ backend exposed to QML via `QML_ELEMENT` and `Q_PROPERTY`
- Button grid powered by a `QAbstractListModel`
- Real-time property binding and signal/slot connection between QML and C++

## Structure
- **ICalcCore / CalcCore** – Interface and demo arithmetic engine  
- **CalcModel** – QML-exposed adapter for `CalcCore`  
- **CalcButtonModel** – Model providing button labels and operations  
- **QML** – Layout, display panel, and button panel

## Build
Requires **Qt 6.2+**

```bash
mkdir build && cd build
cmake ..
cmake --build .
