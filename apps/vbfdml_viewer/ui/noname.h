///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 3.10.1-0-g8feb16b3)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#pragma once

#include <wx/artprov.h>
#include <wx/xrc/xmlres.h>
#include <wx/string.h>
#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/icon.h>
#include <wx/menu.h>
#include <wx/gdicmn.h>
#include <wx/font.h>
#include <wx/colour.h>
#include <wx/settings.h>
#include <wx/aui/aui.h>
#include <wx/aui/auibar.h>
#include <wx/button.h>
#include <wx/sizer.h>
#include <wx/treelist.h>
#include <wx/propgrid/propgrid.h>
#include <wx/propgrid/advprops.h>
#include <wx/statbox.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
#include <wx/checkbox.h>
#include <wx/panel.h>
#include <wx/notebook.h>
#include <wx/statusbr.h>
#include <wx/frame.h>

///////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/// Class ViewerWindowBase
///////////////////////////////////////////////////////////////////////////////
class ViewerWindowBase : public wxFrame
{
	private:

	protected:
		wxMenuBar* m_menubar1;
		wxMenu* m_menuFile;
		wxAuiToolBar* m_auiToolBar1;
		wxAuiToolBarItem* m_tool1;
		wxAuiToolBarItem* m_tool3;
		wxButton* m_buttonNewMeasurement;
		wxButton* m_buttonDeleteMeasurement;
		wxButton* m_updateButton;
		wxTreeListCtrl* m_measurementList;
		wxPropertyGrid* m_measurementProperties;
		wxStaticText* m_staticText1;
		wxTextCtrl* m_extentWidth;
		wxStaticText* m_staticText2;
		wxTextCtrl* m_extentHeight;
		wxStaticText* m_staticText7;
		wxTextCtrl* m_extentX;
		wxStaticText* m_staticText3;
		wxTextCtrl* m_extentY;
		wxStaticText* m_staticText4;
		wxTextCtrl* m_numSamples;
		wxCheckBox* m_useConv3D;
		wxNotebook* m_notebook1;
		wxStatusBar* m_statusBar1;

		// Virtual event handlers, override them in your derived class
		virtual void OnOpenFile( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnHome( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnNewMeasurement( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnDeleteMeasurement( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnUpdateButton( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnSelectMeasurement( wxTreeListEvent& event ) { event.Skip(); }
		virtual void OnMeasurementChanged( wxPropertyGridEvent& event ) { event.Skip(); }
		virtual void OnExtentWidth( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnExtentHeight( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnExtentX( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnExtentY( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnNumSamples( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCheckOverlap( wxCommandEvent& event ) { event.Skip(); }


	public:
		wxCheckBox* m_overlap;
		wxPanel* m_panel2D;
		wxPanel* m_panel3D;

		ViewerWindowBase( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("VB-FDML Viewer"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 1024,768 ), long style = wxDEFAULT_FRAME_STYLE|wxSTAY_ON_TOP|wxTAB_TRAVERSAL );

		~ViewerWindowBase();

};

