#include "viewer_window.h"

ViewerWindow::ViewerWindow( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : ViewerWindowBase( parent, id, title, pos, size, style )
{
    m_selectedMeasurement = -1;

    this->m_measurementList->AppendColumn(wxT("Name"));

    m_viewerData.m_extent.Init(3);
    m_viewerData.m_extent.extent[0] = 1;
    m_viewerData.m_extent.extent[1] = 1;
    m_viewerData.m_extent.extent[2] = 3.14159265 * 2.0;
    m_viewerData.m_extent.offset[0] = 0;
    m_viewerData.m_extent.offset[1] = 0;
    m_viewerData.m_extent.offset[2] = 0;
    m_viewerData.m_n = 200;
    m_viewerData.m_bOverlapManifolds = m_overlap->GetValue();

    m_extentWidth->SetValue(std::to_string((int)m_viewerData.m_extent.extent[0]));
    m_extentHeight->SetValue(std::to_string((int)m_viewerData.m_extent.extent[1]));
    m_extentX->SetValue(std::to_string((int)m_viewerData.m_extent.offset[0]));
    m_extentY->SetValue(std::to_string((int)m_viewerData.m_extent.offset[1]));
    m_numSamples->SetValue(std::to_string(m_viewerData.m_n));
}

void ViewerWindow::OnCheckOverlap( wxCommandEvent& event ) 
{ 
    m_viewerData.m_bOverlapManifolds = m_overlap->GetValue(); 
}

void ViewerWindow::OnOpenFile( wxCommandEvent& event )
{
    wxFileDialog 
        openFileDialog(this, _("Open poly file"), "", "",
                       "poly files (*.poly)|*.poly", wxFD_OPEN|wxFD_FILE_MUST_EXIST);
    if (openFileDialog.ShowModal() == wxID_CANCEL)
        return;     // the user changed idea...
    
    m_viewerData.m_polygon.LoadFromFile(openFileDialog.GetPath().ToStdString());
    
    m_viewport2D->UpdatePolygon();
}

void ViewerWindow::RefreshMeasurementList()
{
    this->m_measurementList->DeleteAllItems();
    for (int i = 0; i < m_viewerData.m_measurements.size(); ++i)
    {
        std::string name = "d" + std::to_string(i+1);
        this->m_measurementList->AppendItem(m_measurementList->GetRootItem(), name.c_str());
    }
}

void ViewerWindow::OnNewMeasurement( wxCommandEvent& event )
{
    this->m_viewerData.m_measurements.push_back(Measurement());
    RefreshMeasurementList();
}
void ViewerWindow::OnDeleteMeasurement( wxCommandEvent& event )
{
    if (m_selectedMeasurement < 0) return;
    m_viewerData.m_measurements.erase(m_viewerData.m_measurements.begin() + m_selectedMeasurement);
    RefreshMeasurementList();
}
void ViewerWindow::OnUpdateButton( wxCommandEvent& event )
{
    if (m_viewerData.m_polygon.m_vertices.empty()) return;
    if (m_viewerData.m_measurements.empty()) return;

    m_viewerData.m_buffers.clear();
    for (int i = 0; i < m_viewerData.m_measurements.size(); i++)
    {
        VoxelBuffer result;
        result.Init(m_viewerData.m_n, 3);

        Measurement m;
        m.dist = m_viewerData.m_measurements[i].dist;
        m.rotation = m_viewerData.m_measurements[i].rotation * 3.14159265f / 180.f; // Convert degrees to radians
        
        SingleMeasurement(m_viewerData.m_polygon, m, m_viewerData.m_extent, m_viewerData.m_n, result, true);
        PolygonFilter(m_viewerData.m_polygon, m_viewerData.m_extent, result);    


        VoxelBuffer result2;
        result2.Init(m_viewerData.m_n, 3);
        DoIntersect(result, result, result2, m_viewerData.m_n,  m_useConv3D->GetValue(), true);
        PolygonFilter(m_viewerData.m_polygon, m_viewerData.m_extent, result2);
        m_viewerData.m_buffers.push_back(result2);
    }

    if (m_viewerData.m_measurements.size() >= 2)
    {
        m_viewerData.m_isect.Init(m_viewerData.m_n, 3);
        DoIntersect(m_viewerData.m_buffers[0], m_viewerData.m_buffers[1], m_viewerData.m_isect, m_viewerData.m_n, false, true);
        for (int i = 2; i < m_viewerData.m_buffers.size(); i++)
            DoIntersect(m_viewerData.m_buffers[i], m_viewerData.m_isect, m_viewerData.m_isect, m_viewerData.m_n, false, true);
    }

    m_viewerData.m_predictions.clear();
    if (m_viewerData.m_measurements.size() >= 3)
    {
        Predict(m_viewerData.m_isect, m_viewerData.m_extent, m_viewerData.m_predictions);

        for (auto pred : m_viewerData.m_predictions)
            std::cout << pred.x << " " << pred.y << " " << pred.theta << std::endl;
    }

    m_viewport2D->UpdatePolygon();
    m_viewport3D->UpdateMeshes();

    // Update intersection voxel count
    this->m_statusBar1->SetStatusText(std::to_string(m_viewerData.m_isectCnt));

}
void ViewerWindow::OnSelectMeasurement( wxTreeListEvent& event )
{
    m_measurementProperties->Clear();
    wxString name = this->m_measurementList->GetItemText(event.GetItem());

    if (!name.Length()) 
    {
        m_selectedMeasurement = -1;
        return;
    }
    
    m_selectedMeasurement = std::stoi(name.ToStdString().substr(1, std::string::npos)) - 1;
    Measurement m = m_viewerData.m_measurements[m_selectedMeasurement];
    m_measurementProperties->Append(new wxFloatProperty(wxT("Distance"), wxPG_LABEL, m.dist));
    m_measurementProperties->Append(new wxFloatProperty(wxT("Angle"), wxPG_LABEL, m.rotation));
}
void ViewerWindow::OnMeasurementChanged( wxPropertyGridEvent& event )
{
    float val = (float)event.GetPropertyValue().GetDouble();
    if (event.GetPropertyName() == wxT("Distance"))
        m_viewerData.m_measurements[m_selectedMeasurement].dist = val;
    else if (event.GetPropertyName() == wxT("Angle"))
        m_viewerData.m_measurements[m_selectedMeasurement].rotation = val;
}

void ViewerWindow::OnExtentWidth( wxCommandEvent& event )
{
    double val = std::atof(m_extentWidth->GetValue().ToStdString().c_str());
    m_viewerData.m_extent.extent[0] = val;
}
void ViewerWindow::OnExtentHeight( wxCommandEvent& event )
{
    double val = std::atof(m_extentHeight->GetValue().ToStdString().c_str());
    m_viewerData.m_extent.extent[1] = val;
}
void ViewerWindow::OnExtentX( wxCommandEvent& event )
{
    double val = std::atof(m_extentX->GetValue().ToStdString().c_str());
    m_viewerData.m_extent.offset[0] = val;
}
void ViewerWindow::OnExtentY( wxCommandEvent& event )
{
    double val = std::atof(m_extentY->GetValue().ToStdString().c_str());
    m_viewerData.m_extent.offset[1] = val;
}
void ViewerWindow::OnNumSamples( wxCommandEvent& event )
{
    int n = std::atoi(m_numSamples->GetValue().ToStdString().c_str());
    m_viewerData.m_n = n;
}
void ViewerWindow::OnHome( wxCommandEvent& event )
{
    m_viewport2D->Home();
    m_viewport3D->Home();
}