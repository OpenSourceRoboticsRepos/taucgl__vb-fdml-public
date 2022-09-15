#pragma once

#include <iostream>

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/transform.hpp>


#include "wx/wx.h"
#include "wx/glcanvas.h"

#include "viewer_data.h"

#define CAMERA_WALK_SPEED 2.2f
#define CAMERA_LOOK_SENSITIVITY 0.005f

enum ManifoldColor
{
    MANIFOLD_GRAY = -1,
    MANIFOLD_RED = 0,
    MANIFOLD_BLUE = 1,
    MANIFOLD_GREEN = 2,
    MANIFOLD_YELLOW = 3,
    MANIFOLD_PURPLE = 100,
};

struct float3
{
    float x, y, z;
};
struct float6
{
    float x, y, z;
    float nx, ny, nz;
};

// OpenGL representation of a mesh
struct PointCloudOpenGL
{
    GLuint vao = 0, vbo = 0;
    GLuint count = 0;
    bool okay = false;
};

class Camera3D
{
public:
    Camera3D();

    void Update(float deltaTime);

    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetProjectionMatrix(float aspectRatio) const;
    glm::vec3 GetForward() const;
    glm::vec3 GetRight() const;
    glm::vec3 GetUp() const;

    void SetMoveVelocityX(float x);
    void SetMoveVelocityY(float y);
    void SetMoveVelocityZ(float z);
    void SetLookVelocityX(float x);
    void SetLookVelocityY(float y);

    void AddZoom(float val);
    float GetZoom() const;

    void Home();

protected:
    glm::vec3 m_forward, m_up, m_right, m_rotation, m_position;
    glm::vec3 m_moveVelocity;
    glm::vec2 m_lookVelocity;
    float m_zoom;
};

class Viewport3D : public wxGLCanvas
{
public:
    ViewerData* m_viewerData;

private:
    wxGLContext* m_context;
    wxGLContextAttrs m_contextAttribs;
    wxPoint m_lastMouse;
    wxTimer m_timer;
    bool m_bLeftMouse;
    bool keyboard[255];
    int xrel, yrel;

    GLuint m_program;
    std::vector<PointCloudOpenGL> m_pointClouds;
    PointCloudOpenGL m_isectCloud;

    Camera3D m_camera;

    void SetManifoldColor(ManifoldColor colorId);

public:
    Viewport3D(wxFrame* parent, int* args);
    virtual ~Viewport3D();

    void resized(wxSizeEvent& evt);

    int getWidth();
    int getHeight();

	void update(wxTimerEvent& evt);
    void render(wxPaintEvent& evt);

    void UpdateMeshes();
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
