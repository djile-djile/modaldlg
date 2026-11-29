/*
* Copyright (c) 2026 Srdjan Vulic (@djile-djile)
* SPDX-License-Identifier: MIT
*
* Permission is hereby granted, free of charge, to any person obtaining a copy
* of this software and associated documentation files (the "Software"), to deal
* in the Software without restriction, including without limitation the rights
* to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
* copies of the Software, and to permit persons to whom the Software is
* furnished to do so, subject to the following conditions:
* 
* The above copyright notice and this permission notice shall be included in all
* copies or substantial portions of the Software.
* 
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
* IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
* FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
* AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
* LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
* OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
* SOFTWARE.
*/

# include <stdlib.h> // Required for setenv
# include <signal.h>
# include "msgdlgtest.hpp"

bool MDTApp::OnInit()
{
    wxInitAllImageHandlers(); // if used: png, jpg and gif
    MsgDlgTest *frame = new MsgDlgTest();
    frame->Show(true);
    return true;
}

// A macro that does NOT generate a main function
wxIMPLEMENT_APP_NO_MAIN(MDTApp);

// main function in which the X11 environment is inserted at the very start
int main(int argc, char** argv)
{
    // Force X11 compatibility layer (XWayland) on Fedora
    setenv("GDK_BACKEND", "x11", 0);

    // This tells Linux not to kill the client if the network crashes while sending large files
    signal(SIGPIPE, SIG_IGN); 

    // Starting a wxWidgets application
    return wxEntry(argc, argv);
}