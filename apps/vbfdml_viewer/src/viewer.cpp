#include <wx/wxprec.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif

#include "viewer_data.h"
#include "viewer_2d.h"
#include "viewer_window.h"

class ViewerApp : public wxApp
{
public:
    ViewerData m_viewerData;

    virtual bool OnInit();
};

wxIMPLEMENT_APP(ViewerApp);

bool ViewerApp::OnInit()
{
    ViewerWindow* window = new ViewerWindow(nullptr);

    // General OpenGL arguments
    int args[] = {WX_GL_RGBA, WX_GL_DOUBLEBUFFER, WX_GL_DEPTH_SIZE, 16, 0};

    wxBoxSizer* sizer2D = new wxBoxSizer(wxHORIZONTAL);
    Viewport2D* viewport2D = new Viewport2D((wxFrame*)window->m_panel2D, args);
    viewport2D->m_viewerData = &window->m_viewerData;
    sizer2D->Add(viewport2D, 1, wxEXPAND);
    window->m_panel2D->SetSizer(sizer2D);
    window->m_panel2D->SetAutoLayout(true);
    window->m_viewport2D = viewport2D;

    wxBoxSizer* sizer3D = new wxBoxSizer(wxHORIZONTAL);
    Viewport3D* viewport3D = new Viewport3D((wxFrame*)window->m_panel3D, args);
    viewport3D->m_viewerData = &window->m_viewerData;
    sizer3D->Add(viewport3D, 1, wxEXPAND);
    window->m_panel3D->SetSizer(sizer3D);
    window->m_panel3D->SetAutoLayout(true);
    window->m_viewport3D = viewport3D;

    window->Show(true);
    window->Maximize(true);

    return true;
}
