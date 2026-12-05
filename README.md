# Custom Modal Message Dialogs (`MsgDlg`) for wxWidgets

A lightweight, self-contained C++ custom modal dialog component built with **wxWidgets**. All icons and graphical resources are embedded directly into the binary at compile time using `xxd`, meaning no external image files or `res/` folders are required at runtime.

![Message Dialog Test App](msgdlgtest/screenshots/demoapp.png)

---

## Features

* **8 Distinct Dialog Modes:** Controlled via a single character flag (`msg_flag`).
* **Zero Runtime Asset Dependencies:** All icons are converted to C arrays via `xxd` during compilation.
* **Return Value & State Support:** Easily retrieve user input text or "Apply to all" checkbox states via `out_value`.
* **Interactive Demo Included:** Full source code and a portable test application (`msgdlgtest`) included.

---

## Supported Dialog Flags (`msg_flag`)

| Flag | Dialog Type | Buttons | Description & `out_value` Behavior | Preview |
| :--- | :--- | :--- | :--- | :---: |
| `'i'` / `'I'` | **Info** | `OK` | Standard informational message. | ![Info](screenshots/info_dlg.png) |
| `'x'` / `'X'` | **Error** | `OK` | Error notification dialog. | ![Error](screenshots/error_dlg.png) |
| `'!'` | **Warning** | `OK` | Exclamation / warning message. | ![Warning](screenshots/warning_dlg.png) |
| `'?'` | **Question** | `YES`, `NO` | Standard confirmation prompt. | ![Question](screenshots/question_dlg.png) |
| `'*'` | **Search** | `CLOSE` | Search notification / status dialog. | ![Search](screenshots/search_dlg.png) |
| `':'` | **Replace / Batch** | `YES`, `NO` | Confirmation with a checkbox (e.g. overwrite/delete multiple items). Sets `out_value = "ALL"` if checked. | ![Replace](screenshots/question_with_check.png) |
| `'~'` | **Info (Batch)** | `OK` | Info message with a checkbox to skip future prompts. Sets `out_value = "ALL"` if checked. | ![Info All](screenshots/info_with_check.png) |
| `'+'` | **New Folder / Input** | `CANCEL`, `OK` | Text input prompt. Returns entered text in `out_value`. | ![Input](screenshots/new_dlg.png) |

---

## Usage Example

Include `msgdlg.hpp` in your project and instantiate `MsgDlg`:

```cpp
#include "msgdlg.hpp"

void MyFrame::ShowDialogs()
{
    wxString out_value;

    // 1. Simple Info Dialog
    MsgDlg infoDlg(this, "Information", "Operation completed successfully.", 'i', out_value);
    infoDlg.ShowModal();

    // 2. Batch Question Dialog (with "ALL" checkbox)
    MsgDlg replaceDlg(this, "Confirm Replace", "File already exists. Overwrite?", ':', out_value);
    if (replaceDlg.ShowModal() == wxID_YES) // or MsgDlg::ID_MY_OK_BUTTON depending on your ID setup
    {
        if (out_value == "ALL")
        {
            // Apply to all remaining items
        }
    }

    // 3. Input Dialog (e.g., Create New Folder)
    MsgDlg inputDlg(this, "New Folder", "Enter folder name:", '+', out_value);
    if (inputDlg.ShowModal() == wxID_OK)
    {
        wxString folderName = out_value;
    }
}
```
The source code of the demo application (msgdlgtest/src/msgdlgtest.cpp) provides an example of how to use each of the eight dialogs.

---

## Building from Source

### Prerequisites
* **C++ Compiler** (`g++` with C++11 or newer)
* **wxWidgets** development libraries (e.g., `wxGTK-devel` on Fedora/RHEL or `libwxgtk3.2-dev` on Debian/Ubuntu)
* **gtk-3.0** (installed gtk3-devel)
* **`xxd`** (usually included with `vim-common` or `xxd` package)
* **`make`**

### Compile the Object File / Library
```bash
make
```
This will convert the images in `res/` using `xxd` and compile the object files into `obj/`, ready to be linked into your own wxWidgets projects.

### Compiling using a terminal
To avoid "res_" in the image name "wxMemoryInputStream mis(res_image_png, res_image_png_len);", first go into the "res" folder or use cd in "modaldlg" folder, as in the example:<br>
```bash
(cd res && xxd -i image.png) > include/image_data.h
```
Now you can write:<br>
wxMemoryInputStream mis(image_png, image_png_len);

Add `pkg-config --cflags gtk+-3.0` to the compile command:<br>
```bash
g++ -c src/msgdlg.cpp -Iinclude `wx-config --cxxflags` `pkg-config --cflags gtk+-3.0` -o obj/msgdlg.o
```
Don't forget to create an "obj" directory before compiling.<br>

### Build the Demo Application
```bash
cd msgdlgtest
make
./bin/msgdlgtest
```

### Running the Portable AppImage (Linux)
Download the `.AppImage` file from the [Releases](../../releases) page, make it executable, and run it:
```bash
chmod +x MsgDemo-x86_64.AppImage
./MsgDemo-x86_64.AppImage
```

---

## License

This project is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.
