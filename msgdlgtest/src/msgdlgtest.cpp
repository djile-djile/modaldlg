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

# include "msgdlgtest.hpp"
# include "msgdlg.hpp"

# include "info_data.h"
# include "info_h_data.h"
# include "info_with_a_checkbox_data.h"
# include "info_with_a_checkbox_h_data.h"
# include "exclamation_mark_data.h"
# include "exclamation_mark_h_data.h"
# include "error_data.h"
# include "error_h_data.h"
# include "create_new_data.h"
# include "create_new_h_data.h"
# include "search_data.h"
# include "search_h_data.h"
# include "question_mark_with_a_checkbox_data.h"
# include "question_mark_with_a_checkbox_h_data.h"
# include "question_mark_data.h"
# include "question_mark_h_data.h"

MsgDlgTest::MsgDlgTest() : wxFrame(NULL, wxID_ANY, "Message Dialog Demo App", wxPoint(100, 50), wxSize(700, 380),
                                    wxDEFAULT_FRAME_STYLE & ~(wxMINIMIZE_BOX | wxMAXIMIZE_BOX | wxRESIZE_BORDER))
{
    CreateStatusBar();

    this->SetBackgroundColour(wxColour("#5f5f62"));
    wxPanel *app_panel = new wxPanel(this, wxID_ANY);
    wxBoxSizer *app_sizer = new wxBoxSizer(wxVERTICAL);

    // first row buttons
    wxPanel* hpanel1 = new wxPanel(app_panel, wxID_ANY, wxDefaultPosition, wxSize(-1, 140));
    hpanel1->SetBackgroundColour(wxTransparentColour);
    wxBoxSizer* hpanel1_sizer = new wxBoxSizer(wxHORIZONTAL);

    // info message dialog
    wxMemoryInputStream mis_info_h_msg(res_info_h_png, res_info_h_png_len);
    wxBitmap bmp_info_h_msg((wxImage(mis_info_h_msg)));
    wxMemoryInputStream mis_info_msg(res_info_png, res_info_png_len);
    wxBitmap bmp_info_msg((wxImage(mis_info_msg)));
    wxBitmapButton* btn_info_msg = new wxBitmapButton(hpanel1, wxID_ANY, bmp_info_msg, wxDefaultPosition, wxDefaultSize, wxNO_BORDER | wxBU_NOTEXT);
    btn_info_msg->SetBitmapFocus(bmp_info_msg);
    btn_info_msg->SetBackgroundColour(wxTransparentColour);
    btn_info_msg->SetCursor(wxCURSOR_HAND);
    btn_info_msg->SetToolTip("Click to show an info message dialog");
    btn_info_msg->SetBitmapHover(bmp_info_h_msg);
    btn_info_msg->Bind(wxEVT_BUTTON, [this](wxCommandEvent& event)
    {
        this->GetStatusBar()->SetStatusText("");
        this->GetStatusBar()->Update();
        MsgDlg msgi(this, wxString::FromUTF8("Info message dialog. 🔊"),
                    wxString::FromUTF8("This is a dialog with an info message. Click the \"OK\" button "
                            "to quit this dijalog."), 'i', m_msgdlg_answer);
        msgi.ShowModal(); 
    });

    // info message dialog with a checkbox
    wxMemoryInputStream mis_info_wcbh_msg(res_info_with_a_checkbox_h_png, res_info_with_a_checkbox_h_png_len);
    wxBitmap bmp_info_wcbh_msg((wxImage(mis_info_wcbh_msg)));
    wxMemoryInputStream mis_info_wcb_msg(res_info_with_a_checkbox_png, res_info_with_a_checkbox_png_len);
    wxBitmap bmp_info_wcb_msg((wxImage(mis_info_wcb_msg)));
    wxBitmapButton* btn_info_wcb_msg = new wxBitmapButton(hpanel1, wxID_ANY, bmp_info_wcb_msg, wxDefaultPosition, wxDefaultSize, wxNO_BORDER | wxBU_NOTEXT);
    btn_info_wcb_msg->SetBitmapFocus(bmp_info_wcb_msg);
    btn_info_wcb_msg->SetBackgroundColour(wxTransparentColour);
    btn_info_wcb_msg->SetCursor(wxCURSOR_HAND);
    btn_info_wcb_msg->SetToolTip("Click to show the info message dialog with a checkbox");
    btn_info_wcb_msg->SetBitmapHover(bmp_info_wcbh_msg);
    btn_info_wcb_msg->Bind(wxEVT_BUTTON, [this](wxCommandEvent& event)
    {
        this->GetStatusBar()->SetStatusText("");
        this->GetStatusBar()->Update();
        m_msgdlg_answer = "ALL";
        this->showInfoWithCheckbox();
    });

    // message dialog with en exclamation mark
    wxMemoryInputStream mis_exclh_msg(res_exclamation_mark_h_png, res_exclamation_mark_h_png_len);
    wxBitmap bmp_exclh_msg((wxImage(mis_exclh_msg)));
    wxMemoryInputStream mis_excl_msg(res_exclamation_mark_png, res_exclamation_mark_png_len);
    wxBitmap bmp_excl_msg((wxImage(mis_excl_msg)));
    wxBitmapButton* btn_excl_msg = new wxBitmapButton(hpanel1, wxID_ANY, bmp_excl_msg, wxDefaultPosition, wxDefaultSize, wxNO_BORDER | wxBU_NOTEXT);
    btn_excl_msg->SetBitmapFocus(bmp_excl_msg);
    btn_excl_msg->SetBackgroundColour(wxTransparentColour);
    btn_excl_msg->SetCursor(wxCURSOR_HAND);
    btn_excl_msg->SetToolTip("Click to show an exclamation mark dialog");
    btn_excl_msg->SetBitmapHover(bmp_exclh_msg);
    btn_excl_msg->Bind(wxEVT_BUTTON, [this](wxCommandEvent& event)
    {
        this->GetStatusBar()->SetStatusText("");
        this->GetStatusBar()->Update();
        MsgDlg msgexcl(this, wxString::FromUTF8("Exclamation mark dialog.❗"),
                    wxString::FromUTF8("Nothing to worry about, this is just an example dialog with an exclamation mark. "
                        "Click the \"OK\" button to quit this dijalog."), '!', m_msgdlg_answer);
        msgexcl.ShowModal(); 
    });

    // error message dialog with en cross mark
    wxMemoryInputStream mis_errorh_msg(res_error_h_png, res_error_h_png_len);
    wxBitmap bmp_errorh_msg((wxImage(mis_errorh_msg)));
    wxMemoryInputStream mis_error_msg(res_error_png, res_error_png_len);
    wxBitmap bmp_error_msg((wxImage(mis_error_msg)));
    wxBitmapButton* btn_error_msg = new wxBitmapButton(hpanel1, wxID_ANY, bmp_error_msg, wxDefaultPosition, wxDefaultSize, wxNO_BORDER | wxBU_NOTEXT);
    btn_error_msg->SetBitmapFocus(bmp_error_msg);
    btn_error_msg->SetBackgroundColour(wxTransparentColour);
    btn_error_msg->SetCursor(wxCURSOR_HAND);
    btn_error_msg->SetToolTip("Click to show an error message dialog");
    btn_error_msg->SetBitmapHover(bmp_errorh_msg);
    btn_error_msg->Bind(wxEVT_BUTTON, [this](wxCommandEvent& event)
    {
        this->GetStatusBar()->SetStatusText("");
        this->GetStatusBar()->Update();

        MsgDlg msgerror(this, wxString::FromUTF8("Error message dialog. ❌"),
                    wxString::FromUTF8("Don't panic, this is just an example of what the error message dialog looks like. "
                        "Click the \"OK\" button to quit this dijalog."), 'x', m_msgdlg_answer);
        msgerror.ShowModal(); 
    });
    
    // second row buttons
    wxPanel* hpanel2 = new wxPanel(app_panel, wxID_ANY, wxDefaultPosition, wxSize(-1, 140));
    hpanel2->SetBackgroundColour(wxTransparentColour);
    wxBoxSizer* hpanel2_sizer = new wxBoxSizer(wxHORIZONTAL);

    // create new dialog
    wxMemoryInputStream mis_newh_msg(res_create_new_h_png, res_create_new_h_png_len);
    wxBitmap bmp_newh_msg((wxImage(mis_newh_msg)));
    wxMemoryInputStream mis_new_msg(res_create_new_png, res_create_new_png_len);
    wxBitmap bmp_new_msg((wxImage(mis_new_msg)));
    wxBitmapButton* btn_new_msg = new wxBitmapButton(hpanel2, wxID_ANY, bmp_new_msg, wxDefaultPosition, wxDefaultSize, wxNO_BORDER | wxBU_NOTEXT);
    btn_new_msg->SetBitmapFocus(bmp_new_msg);
    btn_new_msg->SetBackgroundColour(wxTransparentColour);
    btn_new_msg->SetCursor(wxCURSOR_HAND);
    btn_new_msg->SetToolTip("Click to show a text input dialog");
    btn_new_msg->SetBitmapHover(bmp_newh_msg);
    btn_new_msg->Bind(wxEVT_BUTTON, [this](wxCommandEvent& event)
    {
        this->GetStatusBar()->SetStatusText("");
        this->GetStatusBar()->Update();
        this->showCreateNewDialog();
    });

    // search dialog
    wxMemoryInputStream mis_search_h_msg(res_search_h_png, res_search_h_png_len);
    wxBitmap bmp_search_h_msg((wxImage(mis_search_h_msg)));
    wxMemoryInputStream mis_search_msg(res_search_png, res_search_png_len);
    wxBitmap bmp_search_msg((wxImage(mis_search_msg)));
    wxBitmapButton* btn_search_msg = new wxBitmapButton(hpanel2, wxID_ANY, bmp_search_msg, wxDefaultPosition, wxDefaultSize, wxNO_BORDER | wxBU_NOTEXT);
    btn_search_msg->SetBitmapFocus(bmp_search_msg);
    btn_search_msg->SetBackgroundColour(wxTransparentColour);
    btn_search_msg->SetCursor(wxCURSOR_HAND);
    btn_search_msg->SetToolTip("Click to show a real-time streaming dialog");
    btn_search_msg->SetBitmapHover(bmp_search_h_msg);
    btn_search_msg->Bind(wxEVT_BUTTON, [this](wxCommandEvent& event)
    {
        this->GetStatusBar()->SetStatusText("");
        this->GetStatusBar()->Update();
        this->showSearchDialog();
    });

    // question dialog with a checkbox
    wxMemoryInputStream mis_qwch_msg(res_question_mark_with_a_checkbox_h_png, res_question_mark_with_a_checkbox_h_png_len);
    wxBitmap bmp_qwch_msg((wxImage(mis_qwch_msg)));
    wxMemoryInputStream mis_qwc_msg(res_question_mark_with_a_checkbox_png, res_question_mark_with_a_checkbox_png_len);
    wxBitmap bmp_qwc_msg((wxImage(mis_qwc_msg)));
    wxBitmapButton* btn_qwc_msg = new wxBitmapButton(hpanel2, wxID_ANY, bmp_qwc_msg, wxDefaultPosition, wxDefaultSize, wxNO_BORDER | wxBU_NOTEXT);
    btn_qwc_msg->SetBitmapFocus(bmp_qwc_msg);
    btn_qwc_msg->SetBackgroundColour(wxTransparentColour);
    btn_qwc_msg->SetCursor(wxCURSOR_HAND);
    btn_qwc_msg->SetToolTip("Click to show a question dialog with a checkbox");
    btn_qwc_msg->SetBitmapHover(bmp_qwch_msg);
    btn_qwc_msg->Bind(wxEVT_BUTTON, [this](wxCommandEvent& event)
    {
        this->GetStatusBar()->SetStatusText("");
        this->GetStatusBar()->Update();
        this->showQuestionWithCheckbox();
    });

    // question dialog
    wxMemoryInputStream mis_qh_msg(res_question_mark_h_png, res_question_mark_h_png_len);
    wxBitmap bmp_qh_msg((wxImage(mis_qh_msg)));
    wxMemoryInputStream mis_q_msg(res_question_mark_png, res_question_mark_png_len);
    wxBitmap bmp_q_msg((wxImage(mis_q_msg)));
    wxBitmapButton* btn_q_msg = new wxBitmapButton(hpanel2, wxID_ANY, bmp_q_msg, wxDefaultPosition, wxDefaultSize, wxNO_BORDER | wxBU_NOTEXT);
    btn_q_msg->SetBitmapFocus(bmp_q_msg);
    btn_q_msg->SetBackgroundColour(wxTransparentColour);
    btn_q_msg->SetCursor(wxCURSOR_HAND);
    btn_q_msg->SetToolTip("Click to demonstrate a question dialog (also lets you quit the app).");
    btn_q_msg->SetBitmapHover(bmp_qh_msg);
    btn_q_msg->Bind(wxEVT_BUTTON, [this](wxCommandEvent& event)
    {
        this->GetStatusBar()->SetStatusText("");
        this->GetStatusBar()->Update();
        wxCloseEvent dummy;
        this->onClose(dummy);
    });

    hpanel1_sizer->Add(btn_info_msg, 0, wxALIGN_CENTER_VERTICAL | wxALL, 5);
    hpanel1_sizer->Add(btn_info_wcb_msg, 0, wxALIGN_CENTER_VERTICAL | wxALL, 5);
    hpanel1_sizer->Add(btn_excl_msg, 0, wxALIGN_CENTER_VERTICAL | wxALL, 5);
    hpanel1_sizer->Add(btn_error_msg, 0, wxALIGN_CENTER_VERTICAL | wxALL, 5);
    
    hpanel2_sizer->Add(btn_new_msg, 0, wxALIGN_CENTER_VERTICAL | wxALL, 5);
    hpanel2_sizer->Add(btn_search_msg, 0, wxALIGN_CENTER_VERTICAL | wxALL, 5);
    hpanel2_sizer->Add(btn_qwc_msg, 0, wxALIGN_CENTER_VERTICAL | wxALL, 5);
    hpanel2_sizer->Add(btn_q_msg, 0, wxALIGN_CENTER_VERTICAL | wxALL, 5);

    hpanel1->SetSizer(hpanel1_sizer);
    hpanel2->SetSizer(hpanel2_sizer);


    app_sizer->Add(hpanel1, 0, wxEXPAND | wxALL, 10);
    app_sizer->Add(hpanel2, 0, wxEXPAND | wxALL, 10);
    app_panel->SetSizer(app_sizer);
    app_panel->Layout();
    this->Layout();

    Bind(wxEVT_CLOSE_WINDOW, &MsgDlgTest::onClose, this);
}

MsgDlgTest::~MsgDlgTest() {}

void MsgDlgTest::onClose(wxCloseEvent& event)
{
    if (event.CanVeto())
    {
        MsgDlg msg_dlg (this,
                wxString::FromUTF8("Quit button asks for confirmation"), 
                wxString::FromUTF8("Are you sure you want to exit this application?"), 
                '?', m_msgdlg_answer);
        
        int answer_result = msg_dlg.ShowModal();

        if (answer_result == wxID_NO)
        {
            event.Veto();
            return;
        }
        else if (answer_result == wxID_YES)
        {
            this->Destroy();
        }
    }
}

void MsgDlgTest::showInfoWithCheckbox()
{
    while (m_msgdlg_answer == "ALL")
    {    
        MsgDlg msgwcb(this, wxString::FromUTF8("Info message dialog with a checkbox. 🔊✔"),
                    wxString::FromUTF8("Uncheck \"Show message for each item\" to avoid seeing this dialog again."), '~', m_msgdlg_answer);
        msgwcb.ShowModal();
    }
}

void MsgDlgTest::showCreateNewDialog()
{
        MsgDlg msgnew(this, wxString::FromUTF8("Text input dialog...📂"),
                    wxString::FromUTF8("An example of a text input dialog to create new directory or something. "
                        "If you like, enter some text and click \"OK\" or click \"CANCEL\" to close the dialog."), '+', m_msgdlg_answer);
        if (msgnew.ShowModal() != wxID_CANCEL)
        {
            wxString status_text = "You entered: \"" + m_msgdlg_answer + "\"";
            this->GetStatusBar()->SetStatusText(wxString::Format("%s", status_text));
            this->GetStatusBar()->Update();
        }
}

void MsgDlgTest::showSearchDialog()
{
    MsgDlg msg_dlg(this, wxString::FromUTF8("Real-time streaming dialog 🔎"),
                    "Demonstrates real-time text streaming from a dialog to the main window "
                    "(e.g., for finding a term or a table row). "
                    "Watch the status bar of the main window as you type.\n"
                    "Type some text:", '*', m_msgdlg_answer);

    // no ID is specified at the end of the Bind so any wxEVT_TEXT that comes from the dialog is caught 
    msg_dlg.Bind(wxEVT_TEXT, [this](wxCommandEvent& event)
    {
        // Takes a string directly from the event sent by the dialog
        string_to_search = event.GetString();

        this->GetStatusBar()->SetStatusText(wxString::Format("%s", string_to_search));
        this->GetStatusBar()->Update();
    });

    msg_dlg.ShowModal();
}

void MsgDlgTest::showQuestionWithCheckbox()
{
    wxString status_text = "";
    MsgDlg msgqcb(this, wxString::FromUTF8("Question dialog with a checkbox. ❓✔"),
                wxString::FromUTF8("Check \"Apply to all\" to apply (\"YES\") or skip (\"NO\") "
                    "this action for all remaining items. Leave it unchecked to confirm or cancel "
                    "each item individually, such as when copying or deleting multiple files."), ':', m_msgdlg_answer);
    if (msgqcb.ShowModal() != wxID_NO)
    {
        if (m_msgdlg_answer == "ALL")
        {
            status_text = "You have chosen to perform the current action on all selected items.";
            this->GetStatusBar()->SetStatusText(wxString::Format("%s", status_text));
            this->GetStatusBar()->Update();
        }
        else
        {
            status_text = "You have chosen to confirm or skip this action for each item individually.";
            this->GetStatusBar()->SetStatusText(wxString::Format("%s", status_text));
            this->GetStatusBar()->Update();
        }
    }
    else
    {
        if (m_msgdlg_answer == "ALL")
        {
            status_text = "You have chosen to skip this action entirely.";
            this->GetStatusBar()->SetStatusText(wxString::Format("%s", status_text));
            this->GetStatusBar()->Update();
        }
        else
        {
            status_text = "You have chosen to skip this action for the selected item.";
            this->GetStatusBar()->SetStatusText(wxString::Format("%s", status_text));
            this->GetStatusBar()->Update();

        }
    }
}