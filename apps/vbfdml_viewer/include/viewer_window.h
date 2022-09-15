#pragma once 

#include "noname.h"
#include "viewer_data.h"
#include "viewer_2d.h"
#include "viewer_3d.h"

#include <wx/filedlg.h>

#include <marching_voxels.h>

class ViewerWindow : public ViewerWindowBase
{
public:
    ViewerWindow( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("VB-FDML Viewer"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 1024,768 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

    ViewerData m_viewerData;
    Viewport2D* m_viewport2D;
    Viewport3D* m_viewport3D;

protected:
    int m_selectedMeasurement;

    void RefreshMeasurementList();

    virtual void OnOpenFile( wxCommandEvent& event );
    virtual void OnHome( wxCommandEvent& event );
    virtual void OnNewMeasurement( wxCommandEvent& event );
    virtual void OnDeleteMeasurement( wxCommandEvent& event );
    virtual void OnUpdateButton( wxCommandEvent& event );
    virtual void OnSelectMeasurement( wxTreeListEvent& event );
    virtual void OnMeasurementChanged( wxPropertyGridEvent& event );
    virtual void OnExtentWidth( wxCommandEvent& event );
    virtual void OnExtentHeight( wxCommandEvent& event );
    virtual void OnExtentX( wxCommandEvent& event );
    virtual void OnExtentY( wxCommandEvent& event );
    virtual void OnNumSamples( wxCommandEvent& event );
    virtual void OnCheckOverlap( wxCommandEvent& event );
};