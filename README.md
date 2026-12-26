# Basic C++ GUI Calculator

## Requirements
- Windows
- MinGW-w64 / MSYS2 UCRT64 with `g++`
- VS Code or another text editor

## Files
- `main.cpp`: calculator interface and calculation logic
- `build.bat`: compiles and starts the calculator

## Run
Open a terminal in this folder and run:

```bat
build.bat
```

Or compile manually:

```bash
g++ main.cpp -o Calculator.exe -mwindows -lgdi32 -luser32
```

Then run:

```powershell
.\Calculator.exe
```

## GUI technology used
This project uses the **Win32 API (Windows API)** to create a native Windows desktop graphical user interface.

- `WinMain()` starts the Windows GUI program.
- `CreateWindowA()` creates the main window, display, and buttons.
- `WM_COMMAND` is used to receive button-click notifications.
- `WindowProcedure()` handles messages sent by Windows.

GUI means Graphical User Interface. It is the visual part of an application that lets a person interact using windows, buttons, and a display. GUI is not itself an app or a programming language.
