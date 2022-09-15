#include "viewer_2d.h"

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/transform.hpp>

BEGIN_EVENT_TABLE(Viewport2D, wxGLCanvas)
EVT_MOTION(Viewport2D::mouseMoved)
EVT_LEFT_DOWN(Viewport2D::mouseDown)
EVT_LEFT_UP(Viewport2D::mouseReleased)
EVT_RIGHT_DOWN(Viewport2D::rightClick)
EVT_LEAVE_WINDOW(Viewport2D::mouseLeftWindow)
EVT_SIZE(Viewport2D::resized)
EVT_KEY_DOWN(Viewport2D::keyPressed)
EVT_KEY_UP(Viewport2D::keyReleased)
EVT_MOUSEWHEEL(Viewport2D::mouseWheelMoved)
EVT_PAINT(Viewport2D::render)
END_EVENT_TABLE()


void Viewport2D::mouseMoved(wxMouseEvent& event) 
{
    event.Skip();
}
void Viewport2D::mouseDown(wxMouseEvent& event) 
{
    // m_input.bLeftMouse = true;
    event.Skip();
}
void Viewport2D::mouseWheelMoved(wxMouseEvent& event) 
{
    event.Skip();
    m_cameraZoom += 2.0f * event.GetWheelRotation() / 10.f;
    if (m_cameraZoom <= 0.0001f) m_cameraZoom = 0.0001f; // No negative zoom please
}
void Viewport2D::mouseReleased(wxMouseEvent& event)
{
    //  m_input.bLeftMouse = false;
    event.Skip();
}
void Viewport2D::rightClick(wxMouseEvent& event) {event.Skip();}
void Viewport2D::mouseLeftWindow(wxMouseEvent& event) {event.Skip();}
void Viewport2D::keyPressed(wxKeyEvent& event) 
{
    // m_input.keyboard[event.GetKeyCode()] = true;
    event.Skip();
}
void Viewport2D::keyReleased(wxKeyEvent& event) 
{
    // m_input.keyboard[event.GetKeyCode()] = false;
    event.Skip();
}

float2 f2(float x, float y)
{
    float2 res;
    res.x = x;
    res.y = y;
    return res;
}

Viewport2D::Viewport2D(wxFrame* parent, int* args) :
    wxGLCanvas(parent, wxID_ANY, args, wxDefaultPosition, wxDefaultSize, wxFULL_REPAINT_ON_RESIZE)
{
    m_contextAttribs.CoreProfile().OGLVersion(4, 1).Robust().ResetIsolation().EndList();
	m_context = new wxGLContext(this, nullptr, &m_contextAttribs);
    wxGLCanvas::SetCurrent(*m_context);

    // To avoid flashing on MSW
    SetBackgroundStyle(wxBG_STYLE_CUSTOM);

    glewExperimental = true;
    glewInit();

    glEnable(GL_DEPTH_TEST);

    // ---------------------------
    //   Setup timer
    // ---------------------------
    m_timer.Bind(wxEVT_TIMER, &Viewport2D::update, this);
    m_timer.Start(5);

    m_lastMouse = wxGetMousePosition();
    m_bLeftMouse = false;

    const char* vertexShaderSource = "#version 410 core\n" 
        "layout (location = 0) in vec2 aPos;\n"
        "uniform vec2 extent;\n"
        "uniform vec2 offset;\n"
        "uniform vec2 cameraPos;\n"
        "uniform float cameraZoom;\n"
        "uniform mat4 cameraProj;\n"
        "uniform mat4 arrowModel;\n"
        "void main()\n"
        "{\n"
        "   vec4 pos = arrowModel * vec4(aPos, 0.0, 1.0);\n"
        "   gl_Position=cameraProj * vec4((pos.x * extent.x + offset.x) * cameraZoom + cameraPos.x, (pos.y * extent.y + offset.y) * cameraZoom + cameraPos.y, 0.0, 1.0);\n"
        "}\0";
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    int  success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if(!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    const char* fragmentShaderSource = "#version 410 core\n" 
        "uniform vec3 uniformColor;\n"
        "out vec4 FragColor;\n"
        "void main()\n"
        "{\n"
        "   FragColor=vec4(uniformColor, 1.0);\n"
        "}\0";
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if(!success)
    {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    m_program = glCreateProgram();
    glAttachShader(m_program, vertexShader);
    glAttachShader(m_program, fragmentShader);
    glLinkProgram(m_program);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);  

    glLineWidth(2.f);
    glPointSize(3.f);

    m_cameraX = 800.f / 2.f;
    m_cameraY = 600.f / 2.f;
    m_cameraZoom = 400.f;

    // Generate extent buffer
    float2 square[5] = {
        f2(-0.5f, -0.5f),
        f2(0.5f, -0.5f),
        f2(0.5f, 0.5f),
        f2(-0.5f, 0.5f),
        f2(-0.5f, -0.5f),
    };
    glGenVertexArrays(1, &m_extent.vao);
    glBindVertexArray(m_extent.vao);

    glGenBuffers(1, &m_extent.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_extent.vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(square), square, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float2), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    
    m_extent.count = 5;

    // Generate arrow buffer
    float eps = 0.1f;
    float2 arrow[5] = {
        f2(0.f, 0.f),
        f2(1.f, 0.f),
        f2(1.f - eps, eps),
        f2(1.f, 0.f),
        f2(1.f - eps, -eps),
    };
    glGenVertexArrays(1, &m_arrow.vao);
    glBindVertexArray(m_arrow.vao);

    glGenBuffers(1, &m_arrow.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_arrow.vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(arrow), arrow, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float2), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    
    m_arrow.count = 5;
}
 
void Viewport2D::update(wxTimerEvent& evt)
{
    wxPoint newPos = wxGetMousePosition();
    xrel = newPos.x - m_lastMouse.x;
    yrel = newPos.y - m_lastMouse.y;
    m_lastMouse = newPos;

    if (GetRect().Contains(ScreenToClient(newPos)))
    {
        // Register mouse click events only inside the viewport
        wxMouseState mouseState = wxGetMouseState();
        m_bLeftMouse = mouseState.LeftIsDown();
    }
    else
    {
        m_bLeftMouse = false;
    }

    if (m_bLeftMouse && IsShown())
    {
        m_cameraX += 1.f * xrel / 1.f;
        m_cameraY -= 1.f * yrel / 1.f;
    }

    Refresh();
}

Viewport2D::~Viewport2D()
{
	delete m_context;
}

void Viewport2D::resized(wxSizeEvent& evt)
{
//	wxGLCanvas::OnSize(evt);
	
    Refresh();
}
 
int Viewport2D::getWidth()
{
    return GetSize().x;
}
 
int Viewport2D::getHeight()
{
    return GetSize().y;
}
 
 
void Viewport2D::render( wxPaintEvent& evt )
{
    if(!IsShown()) return;
    
    wxGLCanvas::SetCurrent(*m_context);
    wxPaintDC(this); // only to be used in paint events. use wxClientDC to paint outside the paint event
	
    glViewport(0, 0, getWidth(), getHeight());
    glClearColor(
            255.f/255.f, 
            255.f/255.f, 
            255.f/255.f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 cameraProj = glm::ortho(0.f, (float)getWidth(), 0.f, (float)getHeight(), 0.1f, 10.f) *
        glm::translate(glm::vec3(0,0,-0.1f));
    

    /////////////////////////
    // Render extent square
    /////////////////////////
    glUseProgram(m_program);
    glUniform3f(glGetUniformLocation(m_program, "uniformColor"), 1.f, 0.f, 0.f);
    glUniform2f(glGetUniformLocation(m_program, "extent"), m_viewerData->m_extent.extent[0], m_viewerData->m_extent.extent[1]);
    glUniform2f(glGetUniformLocation(m_program, "offset"), m_viewerData->m_extent.offset[0], m_viewerData->m_extent.offset[1]);
    glUniform2f(glGetUniformLocation(m_program, "cameraPos"), m_cameraX, m_cameraY);
    glUniform1f(glGetUniformLocation(m_program, "cameraZoom"), m_cameraZoom);
    glUniformMatrix4fv(glGetUniformLocation(m_program, "cameraProj"), 1, GL_FALSE, glm::value_ptr(cameraProj));
    glUniformMatrix4fv(glGetUniformLocation(m_program, "arrowModel"), 1, GL_FALSE, glm::value_ptr(glm::mat4(1.f)));
    glBindVertexArray(m_extent.vao);
    glDrawArrays(GL_LINE_STRIP, 0, m_extent.count);

    /////////////////
    // Render room
    /////////////////
    if (m_room.okay)
    {
        glUseProgram(m_program);
        glUniform3f(glGetUniformLocation(m_program, "uniformColor"), 0.f, 0.f, 0.f);
        glUniform2f(glGetUniformLocation(m_program, "extent"), 1.f, 1.f);
        glUniform2f(glGetUniformLocation(m_program, "offset"), 0.f, 0.f);
        glUniform2f(glGetUniformLocation(m_program, "cameraPos"), m_cameraX, m_cameraY);
        glUniform1f(glGetUniformLocation(m_program, "cameraZoom"), m_cameraZoom);
        glUniformMatrix4fv(glGetUniformLocation(m_program, "cameraProj"), 1, GL_FALSE, glm::value_ptr(cameraProj));
        glUniformMatrix4fv(glGetUniformLocation(m_program, "arrowModel"), 1, GL_FALSE, glm::value_ptr(glm::mat4(1.f)));
        glBindVertexArray(m_room.vao);
        glDrawArrays(GL_LINE_STRIP, 0, m_room.count);
    }

    /////////////////
    // Render intersection
    /////////////////
    if (m_room.okay)
    {
        glUseProgram(m_program);
        glUniform3f(glGetUniformLocation(m_program, "uniformColor"), 0.f, 0.f, 1.f);
        glUniform2f(glGetUniformLocation(m_program, "extent"), 1.f, 1.f);
        glUniform2f(glGetUniformLocation(m_program, "offset"), 0.f, 0.f);
        glUniform2f(glGetUniformLocation(m_program, "cameraPos"), m_cameraX, m_cameraY);
        glUniform1f(glGetUniformLocation(m_program, "cameraZoom"), m_cameraZoom);
        glUniformMatrix4fv(glGetUniformLocation(m_program, "cameraProj"), 1, GL_FALSE, glm::value_ptr(cameraProj));
        glUniformMatrix4fv(glGetUniformLocation(m_program, "arrowModel"), 1, GL_FALSE, glm::value_ptr(glm::mat4(1.f)));
        glBindVertexArray(m_isect.vao);
        glDrawArrays(GL_POINTS, 0, m_isect.count);
    }

    //////////////////////
    // Render predictions
    //////////////////////
    for (auto pred : m_viewerData->m_predictions)
    {
        glm::mat4 arrowModel = glm::translate(glm::vec3(pred.x, pred.y, 0.f)) * glm::rotate(pred.theta, glm::vec3(0.f, 0.f, 1.f))  * glm::scale(glm::vec3(0.4f));

        glUseProgram(m_program);
        glUniform3f(glGetUniformLocation(m_program, "uniformColor"), 1.f, 0.5f, 0.f);
        glUniform2f(glGetUniformLocation(m_program, "extent"), 1.f, 1.f);
        glUniform2f(glGetUniformLocation(m_program, "offset"), 0.f, 0.f);
        glUniform2f(glGetUniformLocation(m_program, "cameraPos"), m_cameraX, m_cameraY);
        glUniform1f(glGetUniformLocation(m_program, "cameraZoom"), m_cameraZoom);
        glUniformMatrix4fv(glGetUniformLocation(m_program, "cameraProj"), 1, GL_FALSE, glm::value_ptr(cameraProj));
        glUniformMatrix4fv(glGetUniformLocation(m_program, "arrowModel"), 1, GL_FALSE, glm::value_ptr(arrowModel));
        glBindVertexArray(m_arrow.vao);
        glDrawArrays(GL_LINE_STRIP, 0, m_arrow.count);
    }
    
    SwapBuffers();
}

void Viewport2D::UpdatePolygon()
{
    wxGLCanvas::SetCurrent(*m_context);

    m_room.okay = false;
    glGenVertexArrays(1, &m_room.vao);
    glBindVertexArray(m_room.vao);

    glGenBuffers(1, &m_room.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_room.vbo);
    glBufferData(GL_ARRAY_BUFFER, m_viewerData->m_polygon.m_vertices.size() * sizeof(float2), &m_viewerData->m_polygon.m_vertices[0], GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float2), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    
    m_room.count = m_viewerData->m_polygon.m_vertices.size();
    m_room.okay = true;

    if (m_viewerData->m_isect.buffer)
    {
        m_isect.okay = false;
        glGenVertexArrays(1, &m_isect.vao);
        glBindVertexArray(m_isect.vao);

        std::vector<float2> data;
        for (int i = 0; i < m_viewerData->m_isect.n; i++)
        for (int j = 0; j < m_viewerData->m_isect.n; j++)
        {
            float x = ((float)(i)/(float)(m_viewerData->m_isect.n-1) - 0.5f) * m_viewerData->m_extent.extent[0] + m_viewerData->m_extent.offset[0];
            float y = ((float)(j)/(float)(m_viewerData->m_isect.n-1) - 0.5f) * m_viewerData->m_extent.extent[1] + m_viewerData->m_extent.offset[1];
            for (int k = 0; k < m_viewerData->m_isect.n; k++)
                if (m_viewerData->m_isect.buffer[i + j * m_viewerData->m_isect.n + k * m_viewerData->m_isect.n * m_viewerData->m_isect.n] > 0.5f)
                {
                    data.push_back(f2(x,y));
                    break;
                }
        }

        glGenBuffers(1, &m_isect.vbo);
        glBindBuffer(GL_ARRAY_BUFFER, m_isect.vbo);
        glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float2), &data[0], GL_STATIC_DRAW);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float2), (void*)0);
        glEnableVertexAttribArray(0);
        glBindVertexArray(0);

        m_isect.count = data.size();
        m_isect.okay = true;
    }
}

void Viewport2D::Home()
{
    m_cameraX = 800.f / 2.f;
    m_cameraY = 600.f / 2.f;
    m_cameraZoom = 400.f;
}