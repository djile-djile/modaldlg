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

/*
char msg_flag:
    'i', 'I':   button OK (INFO MESSAGE),
    'x', 'X':   button OK (ERROR MESAGE),
    '!':        button OK (WARNINGS EXCLAMATION),
    '?':        buttons YES, NO (QUESTION),
    '*':        button CLOSE (SEARCH),
    ':':        buttons YES, NO (QUESTION REPLACEMENT, for example paste a new file over the existing one or deleting
                more then one item. If checked m_out_value = "ALL"),
    '~':        button OK (INFO with a checkbox to avoid the message box appearing for each item.
                If checked m_out_value = "ALL"),
    '+':        buttons CANCEL, OK (CREATE NEW FOLDER)
*/
# ifndef msgdlg_hpp
# define msgdlg_hpp

# include <wx/wx.h>
# include <wx/statline.h>

class MsgDlg : public wxDialog
{
    public:
        enum
        {
            ID_MY_OK_BUTTON = wxID_HIGHEST + 100,
            ID_INPUT_TEXT_CTRL,
            ID_MY_CLOSE_BUTTON,
            ID_CHECK_ALL
        };
        MsgDlg(wxWindow* parent, const wxString& title, const wxString& message,
                char msg_flag, wxString& out_value);

    private:
        void onOK(wxCommandEvent& event);
        void onYes(wxCommandEvent& event);
        void onNo(wxCommandEvent& event);
        void onTextChanged(wxCommandEvent& event);
        wxCheckBox* check_all;
        wxTextCtrl* inputTextCtrl;
        wxString& m_out_value;
        char m_msg_flag;
};

# endif
