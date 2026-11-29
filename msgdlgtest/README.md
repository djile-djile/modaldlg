# Message Dialog Demo App (`msgdlgtest`)

Interactive demonstration application for the **`MsgDlg`** custom modal dialog library.

![Message Dialog Test App](screenshots/demoapp.png)

## How It Works

* **Interactive Preview:** Click on any of the 8 dialog preview images inside the main window to launch the live modal dialog and test its behavior, buttons, checkboxes, or text input.
* **Live Code Inspection:** Selecting a dialog also displays the exact C++ source code snippet showing how to initialize and handle that specific dialog type in your own application.
* **Self-Contained:** All preview images and dialog icons are embedded into the executable via `xxd` during compilation.

## Building & Running

Make sure you have **wxWidgets** development headers, **`xxd`**, and **`make`** installed:

```bash
make
./bin/msgdlgtest
```

### Running the Portable AppImage (Linux)

Download the `.AppImage` file from the [Releases](../../../releases) page, make it executable, and run it:

```bash
chmod +x MsgDemo-x86_64.AppImage
./msgdlgtest-x86_64.AppImage
```

## License

Licensed under the **MIT License** — Copyright (c) 2026 Srdjan Vulic (@djile-djile).
