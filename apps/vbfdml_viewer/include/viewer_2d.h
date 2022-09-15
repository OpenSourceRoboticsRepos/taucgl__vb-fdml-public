#pragma once

#include <GL/glew.h>

#include "wx/wx.h"
#include "wx/glcanvas.h"

#include "viewer_data.h"


// OpenGL representation of a polygon
struct PolygonOpenGL
{
    GLuint vao = 0, vbo = 0;
    GLuint count = 0;
    bool okay = false;
};


class Viewport2D : public wxGLCanvas
{
public:
    ViewerData* m_viewerData;

private:
    wxGLContext* m_context;
    wxGLContextAttrs m_contextAttribs;
    wxPoint m_lastMouse;
    wxTimer m_timer;
    bool m_bLeftMouse;
    int xrel, yrel; 

    GLuint m_program;
    PolygonOpenGL m_room, m_isect, m_extent, m_arrow;

    float m_cameraX, m_cameraY, m_cameraZoom;

public:
    Viewport2D(wxFrame* parent, int* args);
    virtual ~Viewport2D();

    void resized(wxSizeEvent& evt);

    int getWidth();
    int getHeight();

	void update(wxTimerEvent& evt);
    void render(wxPaintEvent& evt);

    void UpdatePolygon();
    void Home();
    
	// events
	void mouseMoved(wxMouseEvent& event);
	void mouseDown(wxMouseEvent& event);
	void mouseWheelMoved(wxMouseEvent& event);
	void mouseReleased(wxMouseEvent& event);
	void rightClick(wxMouseEvent& event);
	void mouseLeftWindow(wxMouseEvent& event);
	void keyPressed(wxKeyEvent& event);
	void keyReleased(wxKeyEvent& event);
    
	DECLARE_EVENT_TABLE()
};