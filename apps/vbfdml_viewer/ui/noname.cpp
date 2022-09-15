///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 3.10.1-0-g8feb16b3)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "noname.h"

///////////////////////////////////////////////////////////////////////////

ViewerWindowBase::ViewerWindowBase( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );
	this->SetBackgroundColour( wxSystemSettings::GetColour( wxSYS_COLOUR_MENU ) );

	m_menubar1 = new wxMenuBar( 0 );
	m_menuFile = new wxMenu();
	wxMenuItem* m_menuItemOpen;
	m_menuItemOpen = new wxMenuItem( m_menuFile, wxID_ANY, wxString( wxT("Open...") ) , wxEmptyString, wxITEM_NORMAL );
	m_menuFile->Append( m_menuItemOpen );

	m_menubar1->Append( m_menuFile, wxT("File") );

	this->SetMenuBar( m_menubar1 );

	wxBoxSizer* bSizer1;
	bSizer1 = new wxBoxSizer( wxVERTICAL );

	m_auiToolBar1 = new wxAuiToolBar( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxAUI_TB_HORZ_LAYOUT|wxAUI_TB_PLAIN_BACKGROUND );
	m_tool1 = m_auiToolBar1->AddTool( wxID_ANY, wxT("Open"), wxBitmap( wxT("open.bmp"), wxBITMAP_TYPE_ANY ), wxNullBitmap, wxITEM_NORMAL, wxEmptyString, wxEmptyString, NULL );

	m_tool3 = m_auiToolBar1->AddTool( wxID_ANY, wxT("tool"), wxBitmap( wxT("home.bmp"), wxBITMAP_TYPE_ANY ), wxNullBitmap, wxITEM_NORMAL, wxEmptyString, wxEmptyString, NULL );

	m_auiToolBar1->Realize();

	bSizer1->Add( m_auiToolBar1, 0, wxALL, 5 );

	wxBoxSizer* bSizer41;
	bSizer41 = new wxBoxSizer( wxHORIZONTAL );

	wxBoxSizer* bSizer2;
	bSizer2 = new wxBoxSizer( wxVERTICAL );

	wxStaticBoxSizer* sbSizer2;
	sbSizer2 = new wxStaticBoxSizer( new wxStaticBox( this, wxID_ANY, wxT("Measurements") ), wxVERTICAL );

	wxBoxSizer* bSizer4;
	bSizer4 = new wxBoxSizer( wxHORIZONTAL );

	m_buttonNewMeasurement = new wxButton( sbSizer2->GetStaticBox(), wxID_ANY, wxT("New"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer4->Add( m_buttonNewMeasurement, 1, wxALL|wxEXPAND, 5 );

	m_buttonDeleteMeasurement = new wxButton( sbSizer2->GetStaticBox(), wxID_ANY, wxT("Delete"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer4->Add( m_buttonDeleteMeasurement, 1, wxALL|wxEXPAND, 5 );


	sbSizer2->Add( bSizer4, 1, wxEXPAND, 5 );

	m_updateButton = new wxButton( sbSizer2->GetStaticBox(), wxID_ANY, wxT("Update"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizer2->Add( m_updateButton, 1, wxALL|wxEXPAND, 5 );

	m_measurementList = new wxTreeListCtrl( sbSizer2->GetStaticBox(), wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTL_DEFAULT_STYLE );

	sbSizer2->Add( m_measurementList, 6, wxEXPAND | wxALL, 5 );

	m_measurementProperties = new wxPropertyGrid(sbSizer2->GetStaticBox(), wxID_ANY, wxDefaultPosition, wxDefaultSize, wxPG_DEFAULT_STYLE);
	sbSizer2->Add( m_measurementProperties, 5, wxALL|wxEXPAND, 5 );


	bSizer2->Add( sbSizer2, 2, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizer21;
	sbSizer21 = new wxStaticBoxSizer( new wxStaticBox( this, wxID_ANY, wxT("Settings") ), wxVERTICAL );

	wxFlexGridSizer* fgSizer1;
	fgSizer1 = new wxFlexGridSizer( 0, 2, 0, 0 );
	fgSizer1->AddGrowableCol( 1 );
	fgSizer1->SetFlexibleDirection( wxBOTH );
	fgSizer1->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );

	m_staticText1 = new wxStaticText( sbSizer21->GetStaticBox(), wxID_ANY, wxT("Extent Width:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText1->Wrap( -1 );
	fgSizer1->Add( m_staticText1, 1, wxALL|wxEXPAND, 5 );

	m_extentWidth = new wxTextCtrl( sbSizer21->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER );
	fgSizer1->Add( m_extentWidth, 4, wxALL|wxEXPAND, 5 );

	m_staticText2 = new wxStaticText( sbSizer21->GetStaticBox(), wxID_ANY, wxT("Extent Height:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText2->Wrap( -1 );
	fgSizer1->Add( m_staticText2, 1, wxALL|wxEXPAND, 5 );

	m_extentHeight = new wxTextCtrl( sbSizer21->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER );
	fgSizer1->Add( m_extentHeight, 4, wxALL|wxEXPAND, 5 );

	m_staticText7 = new wxStaticText( sbSizer21->GetStaticBox(), wxID_ANY, wxT("Extent X:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText7->Wrap( -1 );
	fgSizer1->Add( m_staticText7, 0, wxALL, 5 );

	m_extentX = new wxTextCtrl( sbSizer21->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER );
	fgSizer1->Add( m_extentX, 1, wxALL|wxEXPAND, 5 );

	m_staticText3 = new wxStaticText( sbSizer21->GetStaticBox(), wxID_ANY, wxT("Extent Y:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText3->Wrap( -1 );
	fgSizer1->Add( m_staticText3, 1, wxALL|wxEXPAND, 5 );

	m_extentY = new wxTextCtrl( sbSizer21->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER );
	fgSizer1->Add( m_extentY, 4, wxALL|wxEXPAND, 5 );

	m_staticText4 = new wxStaticText( sbSizer21->GetStaticBox(), wxID_ANY, wxT("Num Samples:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText4->Wrap( -1 );
	fgSizer1->Add( m_staticText4, 1, wxALL|wxEXPAND, 5 );

	m_numSamples = new wxTextCtrl( sbSizer21->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER );
	fgSizer1->Add( m_numSamples, 4, wxALL|wxEXPAND, 5 );


	sbSizer21->Add( fgSizer1, 1, wxEXPAND, 5 );

	m_useConv3D = new wxCheckBox( sbSizer21->GetStaticBox(), wxID_ANY, wxT("Use Conv3D"), wxDefaultPosition, wxDefaultSize, 0 );
	m_useConv3D->SetValue(true);
	sbSizer21->Add( m_useConv3D, 0, wxALL|wxEXPAND, 5 );

	m_overlap = new wxCheckBox( sbSizer21->GetStaticBox(), wxID_ANY, wxT("Overlap Manifolds"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizer21->Add( m_overlap, 0, wxALL, 5 );


	bSizer2->Add( sbSizer21, 1, wxEXPAND, 5 );


	bSizer41->Add( bSizer2, 1, wxEXPAND, 5 );

	m_notebook1 = new wxNotebook( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );
	m_panel2D = new wxPanel( m_notebook1, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	m_notebook1->AddPage( m_panel2D, wxT("2D"), true );
	m_panel3D = new wxPanel( m_notebook1, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	m_notebook1->AddPage( m_panel3D, wxT("3D"), false );

	bSizer41->Add( m_notebook1, 4, wxEXPAND | wxALL, 5 );


	bSizer1->Add( bSizer41, 1, wxEXPAND, 5 );


	this->SetSizer( bSizer1 );
	this->Layout();
	m_statusBar1 = this->CreateStatusBar( 1, wxSTB_SIZEGRIP, wxID_ANY );

	this->Centre( wxBOTH );

	// Connect Events
	m_menuFile->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( ViewerWindowBase::OnOpenFile ), this, m_menuItemOpen->GetId());
	this->Connect( m_tool1->GetId(), wxEVT_COMMAND_TOOL_CLICKED, wxCommandEventHandler( ViewerWindowBase::OnOpenFile ) );
	this->Connect( m_tool3->GetId(), wxEVT_COMMAND_TOOL_CLICKED, wxCommandEventHandler( ViewerWindowBase::OnHome ) );
	m_buttonNewMeasurement->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ViewerWindowBase::OnNewMeasurement ), NULL, this );
	m_buttonDeleteMeasurement->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ViewerWindowBase::OnDeleteMeasurement ), NULL, this );
	m_updateButton->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ViewerWindowBase::OnUpdateButton ), NULL, this );
	m_measurementList->Connect( wxEVT_TREELIST_SELECTION_CHANGED, wxTreeListEventHandler( ViewerWindowBase::OnSelectMeasurement ), NULL, this );
	m_measurementProperties->Connect( wxEVT_PG_CHANGED, wxPropertyGridEventHandler( ViewerWindowBase::OnMeasurementChanged ), NULL, this );
	m_extentWidth->Connect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( ViewerWindowBase::OnExtentWidth ), NULL, this );
	m_extentHeight->Connect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( ViewerWindowBase::OnExtentHeight ), NULL, this );
	m_extentX->Connect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( ViewerWindowBase::OnExtentX ), NULL, this );
	m_extentY->Connect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( ViewerWindowBase::OnExtentY ), NULL, this );
	m_numSamples->Connect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( ViewerWindowBase::OnNumSamples ), NULL, this );
	m_overlap->Connect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler( ViewerWindowBase::OnCheckOverlap ), NULL, this );
}

ViewerWindowBase::~ViewerWindowBase()
{
	// Disconnect Events
	this->Disconnect( m_tool1->GetId(), wxEVT_COMMAND_TOOL_CLICKED, wxCommandEventHandler( ViewerWindowBase::OnOpenFile ) );
	this->Disconnect( m_tool3->GetId(), wxEVT_COMMAND_TOOL_CLICKED, wxCommandEventHandler( ViewerWindowBase::OnHome ) );
	m_buttonNewMeasurement->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ViewerWindowBase::OnNewMeasurement ), NULL, this );
	m_buttonDeleteMeasurement->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ViewerWindowBase::OnDeleteMeasurement ), NULL, this );
	m_updateButton->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ViewerWindowBase::OnUpdateButton ), NULL, this );
	m_measurementList->Disconnect( wxEVT_TREELIST_SELECTION_CHANGED, wxTreeListEventHandler( ViewerWindowBase::OnSelectMeasurement ), NULL, this );
	m_measurementProperties->Disconnect( wxEVT_PG_CHANGED, wxPropertyGridEventHandler( ViewerWindowBase::OnMeasurementChanged ), NULL, this );
	m_extentWidth->Disconnect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( ViewerWindowBase::OnExtentWidth ), NULL, this );
	m_extentHeight->Disconnect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( ViewerWindowBase::OnExtentHeight ), NULL, this );
	m_extentX->Disconnect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( ViewerWindowBase::OnExtentX ), NULL, this );
	m_extentY->Disconnect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( ViewerWindowBase::OnExtentY ), NULL, this );
	m_numSamples->Disconnect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( ViewerWindowBase::OnNumSamples ), NULL, this );
	m_overlap->Disconnect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler( ViewerWindowBase::OnCheckOverlap ), NULL, this );

}
