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

# ifndef msgdlgtest_hpp
# define msgdlgtest_hpp

# include <wx/wx.h>
# include <wx/mstream.h>
# include <wx/bmpbuttn.h>

class MsgDlgTest : public wxFrame
{
    public:
        MsgDlgTest();
        ~MsgDlgTest();
    private:
        void onClose(wxCloseEvent& event);
        void showInfoWithCheckbox();
        void showCreateNewDialog();
        void showSearchDialog();
        void showQuestionWithCheckbox();
        wxString m_msgdlg_answer = "";
        wxString string_to_search = "";
};

class MDTApp : public wxApp
{
    public:
        virtual bool OnInit();
};

# endif