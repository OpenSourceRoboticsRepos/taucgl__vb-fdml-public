#include "viewer_3d.h"

BEGIN_EVENT_TABLE(Viewport3D, wxGLCanvas)
EVT_MOTION(Viewport3D::mouseMoved)
EVT_LEFT_DOWN(Viewport3D::mouseDown)
EVT_LEFT_UP(Viewport3D::mouseReleased)
EVT_RIGHT_DOWN(Viewport3D::rightClick)
EVT_LEAVE_WINDOW(Viewport3D::mouseLeftWindow)
EVT_SIZE(Viewport3D::resized)
EVT_KEY_DOWN(Viewport3D::keyPressed)
EVT_KEY_UP(Viewport3D::keyReleased)
EVT_MOUSEWHEEL(Viewport3D::mouseWheelMoved)
EVT_PAINT(Viewport3D::render)
END_EVENT_TABLE()


void Viewport3D::mouseMoved(wxMouseEvent& event) 
{
    event.Skip();
}
void Viewport3D::mouseDown(wxMouseEvent& event) 
{
    // m_input.bLeftMouse = true;
    event.Skip();
}
void Viewport3D::mouseWheelMoved(wxMouseEvent& event) 
{
    event.Skip();
    m_camera.AddZoom(event.GetWheelRotation() / 1000.f);
}
void Viewport3D::mouseReleased(wxMouseEvent& event)
{
    //  m_input.bLeftMouse = false;
    event.Skip();
}
void Viewport3D::rightClick(wxMouseEvent& event) {event.Skip();}
void Viewport3D::mouseLeftWindow(wxMouseEvent& event) {event.Skip();}
void Viewport3D::keyPressed(wxKeyEvent& event) 
{
    keyboard[event.GetKeyCode()] = true;
    // event.Skip();
}
void Viewport3D::keyReleased(wxKeyEvent& event) 
{
    keyboard[event.GetKeyCode()] = false;
    // event.Skip();
}

Viewport3D::Viewport3D(wxFrame* parent, int* args) :
    wxGLCanvas(parent, wxID_ANY, args, wxDefaultPosition, wxDefaultSize, wxFULL_REPAINT_ON_RESIZE)
    // keyboard(0)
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
    m_timer.Bind(wxEVT_TIMER, &Viewport3D::update, this);
    m_timer.Start(5);

    m_lastMouse = wxGetMousePosition();
    m_bLeftMouse = false;

    const char* vertexShaderSource = "#version 410 core\n" 
        "layout (location = 0) in vec3 aPos;\n"
        "layout (location = 1) in vec3 aNormal;\n"
        "uniform mat4 cameraProj;\n"
        "uniform mat4 cameraView;\n"
        "out vec3 normal;"
        "void main()\n"
        "{\n"
        "   gl_Position= cameraProj * cameraView * vec4(aPos, 1.0);\n"
        "   normal = normalize(aNormal);\n"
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
        "in vec3 normal;\n"
        "out vec4 FragColor;\n"
        "uniform vec3 ManifoldColor;\n"
        "void main()\n"
        "{\n"
        "   float light = dot(normalize(vec3(1.0, 1.0, 1.0)), normal) + 1.1;\n"
        "   FragColor= 0.5 * light * vec4(ManifoldColor, 1.0);\n"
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

    glPointSize(6.f);
    glEnable(GL_DEPTH_TEST);
}
 
void Viewport3D::update(wxTimerEvent& evt)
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
        m_camera.SetMoveVelocityX(0.f);
        m_camera.SetMoveVelocityY(0.f);
        m_camera.SetMoveVelocityZ(0.f);
        m_camera.SetLookVelocityX(0.f);
        m_camera.SetLookVelocityY(0.f);
    }

    if (m_bLeftMouse && IsShown())
    {
        m_camera.SetLookVelocityX((float)xrel);
        m_camera.SetLookVelocityY(-(float)yrel);

        if (keyboard['W'])
            m_camera.SetMoveVelocityY(1.f);
        else if (keyboard['S'])
            m_camera.SetMoveVelocityY(-1.f);
        else
            m_camera.SetMoveVelocityY(0.f);

        if (keyboard['D'])
            m_camera.SetMoveVelocityX(1.f);
        else if (keyboard['A'])
            m_camera.SetMoveVelocityX(-1.f);
        else
            m_camera.SetMoveVelocityX(0.f);

        if (keyboard['E'])
            m_camera.SetMoveVelocityZ(1.f);
        else if (keyboard['Q'])
            m_camera.SetMoveVelocityZ(-1.f);
        else
            m_camera.SetMoveVelocityZ(0.f);
    }
    else
    {
        m_camera.SetMoveVelocityX(0.f);
        m_camera.SetMoveVelocityY(0.f);
        m_camera.SetMoveVelocityZ(0.f);
        m_camera.SetLookVelocityX(0.f);
        m_camera.SetLookVelocityY(0.f);
        keyboard['W'] = false;
        keyboard['A'] = false;
        keyboard['S'] = false;
        keyboard['D'] = false;
        keyboard['E'] = false;
        keyboard['Q'] = false;
    }

    m_camera.Update(0.02f);
    Refresh();
}

Viewport3D::~Viewport3D()
{
	delete m_context;
}

void Viewport3D::resized(wxSizeEvent& evt)
{
//	wxGLCanvas::OnSize(evt);
	
    Refresh();
}
 
int Viewport3D::getWidth()
{
    return GetSize().x;
}
 
int Viewport3D::getHeight()
{
    return GetSize().y;
}
 
 
void Viewport3D::render( wxPaintEvent& evt )
{
    if(!IsShown()) return;
    
    wxGLCanvas::SetCurrent(*m_context);
    wxPaintDC(this); // only to be used in paint events. use wxClientDC to paint outside the paint event
	
    glViewport(0, 0, getWidth(), getHeight());
    glClearColor(
            150.f/255.f, 
            150.f/255.f, 
            150.f/255.f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    for (int i_d = 0; i_d < m_pointClouds.size(); i_d++)
    {
        glUseProgram(m_program);
        glUniformMatrix4fv(glGetUniformLocation(m_program, "cameraProj"), 1, GL_FALSE, glm::value_ptr(m_camera.GetProjectionMatrix((float)getWidth() / (float)getHeight())));
        glUniformMatrix4fv(glGetUniformLocation(m_program, "cameraView"), 1, GL_FALSE, glm::value_ptr(m_camera.GetViewMatrix()));
        if (!m_viewerData->m_bOverlapManifolds)
            SetManifoldColor(MANIFOLD_GRAY);
        else
            SetManifoldColor((ManifoldColor)i_d);
        glBindVertexArray(m_pointClouds[i_d].vao);
        glDrawArrays(GL_POINTS, 0, m_pointClouds[i_d].count);
    }

    if (m_isectCloud.okay)
    {
        glUseProgram(m_program);
        glUniformMatrix4fv(glGetUniformLocation(m_program, "cameraProj"), 1, GL_FALSE, glm::value_ptr(m_camera.GetProjectionMatrix((float)getWidth() / (float)getHeight())));
        glUniformMatrix4fv(glGetUniformLocation(m_program, "cameraView"), 1, GL_FALSE, glm::value_ptr(m_camera.GetViewMatrix()));
        if (!m_viewerData->m_bOverlapManifolds)
            SetManifoldColor(MANIFOLD_GRAY);
        else
            SetManifoldColor(MANIFOLD_PURPLE);
        glBindVertexArray(m_isectCloud.vao);
        glPointSize(24.f);
        glDrawArrays(GL_POINTS, 0, m_isectCloud.count);
        glPointSize(6.f);
    }
    
    SwapBuffers();
}

void Viewport3D::SetManifoldColor(ManifoldColor colorId)
{
    switch (colorId)
    {
        case MANIFOLD_GRAY:
            glUniform3f(glGetUniformLocation(m_program, "ManifoldColor"), 0.8f, 0.8f, 0.8f); break;
        case MANIFOLD_RED:
            // glUniform3f(glGetUniformLocation(m_program, "ManifoldColor"), 0.8f, 0.0f, 0.0f); break;
            glUniform3f(glGetUniformLocation(m_program, "ManifoldColor"), 243/255.f, 126/255.f, 118/255.f); break;
        case MANIFOLD_BLUE:
            // glUniform3f(glGetUniformLocation(m_program, "ManifoldColor"), 0.0f, 0.0f, 0.8f); break;
            glUniform3f(glGetUniformLocation(m_program, "ManifoldColor"), 169/255.f, 214/255.f, 238/255.f); break;
        case MANIFOLD_GREEN:
            glUniform3f(glGetUniformLocation(m_program, "ManifoldColor"), 0.0f, 0.8f, 0.0f); break;
        case MANIFOLD_YELLOW:
            glUniform3f(glGetUniformLocation(m_program, "ManifoldColor"), 0.8f, 0.8f, 0.0f); break;
        case MANIFOLD_PURPLE:
            glUniform3f(glGetUniformLocation(m_program, "ManifoldColor"), 0.8f, 0.0f, 0.8f); break;
        default:
            glUniform3f(glGetUniformLocation(m_program, "ManifoldColor"), 0.8f, 0.8f, 0.8f); break;
    }
}

void Viewport3D::UpdateMeshes()
{
    wxGLCanvas::SetCurrent(*m_context);

    m_pointClouds.clear();

    for (int i_d = 0; i_d < m_viewerData->m_measurements.size(); i_d++)
    {
            PointCloudOpenGL pc;

            // Generate the buffer data
            float6* data = new float6[m_viewerData->m_n * m_viewerData->m_n * m_viewerData->m_n * 36];
            int cnt = 0;
            for (int i = 0; i < m_viewerData->m_n; i++)
                for (int j = 0; j < m_viewerData->m_n; j++)
                    for (int k = 0; k < m_viewerData->m_n; k++)
                        if (m_viewerData->m_buffers[i_d].buffer[i + j * m_viewerData->m_n + k * m_viewerData->m_n * m_viewerData->m_n] > 0)
                        {
                            // If we want to overlap manifolds, and there is an intersection - skip voxels in the intersection..
                            if (
                                m_viewerData->m_bOverlapManifolds &&
                                m_viewerData->m_isect.buffer &&
                                (m_viewerData->m_isect.buffer[i + j * m_viewerData->m_n + k * m_viewerData->m_n * m_viewerData->m_n] > 0)
                            )
                                continue;

                            float6 pt;
                            if (!m_viewerData->m_bOverlapManifolds)
                                pt.x = (-0.5f + (float)(i)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[0] + m_viewerData->m_extent.offset[0] + i_d * (m_viewerData->m_extent.extent[0] * 1.0f + 0.1f);
                            else
                                pt.x = (-0.5f + (float)(i)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[0] + m_viewerData->m_extent.offset[0];
                            pt.y = (-0.5f + (float)(j)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[1] + m_viewerData->m_extent.offset[1];
                            pt.z = (-0.5f + (float)(k)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[2] + m_viewerData->m_extent.offset[2];
                            pt.nx = (-0.5f + (float)(i)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[0] + m_viewerData->m_extent.offset[0] + 0.01f;
                            pt.ny = (-0.5f + (float)(j)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[1] + m_viewerData->m_extent.offset[1] + 0.01f;
                            pt.nz = (-0.5f + (float)(k)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[2] + m_viewerData->m_extent.offset[2] + 0.01f;
                            data[cnt++] = pt;                           
                        }  


            glGenVertexArrays(1, &pc.vao);
            glBindVertexArray(pc.vao);

            glGenBuffers(1, &pc.vbo);
            glBindBuffer(GL_ARRAY_BUFFER, pc.vbo);
            glBufferData(GL_ARRAY_BUFFER, cnt * sizeof(float6), data, GL_STATIC_DRAW);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float6), (void*)0);
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float6), (void*)offsetof(float6, nx));
            glEnableVertexAttribArray(0);
            glEnableVertexAttribArray(1);
            glBindVertexArray(0);
            
            pc.count = cnt;
            pc.okay = true;

            m_pointClouds.push_back(pc);
    }


    //////////////////
    // ISECT
    //////////////////
    // Generate the buffer data
    if (!m_viewerData->m_isect.buffer) return;
    float6* data = new float6[m_viewerData->m_n * m_viewerData->m_n * m_viewerData->m_n * 36];
    int cnt = 0;
    for (int i = 0; i < m_viewerData->m_n; i++)
        for (int j = 0; j < m_viewerData->m_n; j++)
            for (int k = 0; k < m_viewerData->m_n; k++)
                if (m_viewerData->m_isect.buffer[i + j * m_viewerData->m_n + k * m_viewerData->m_n * m_viewerData->m_n] > 0)
                {
                    float6 pt;
                    if (!m_viewerData->m_bOverlapManifolds)
                        pt.x = (-0.5f + (float)(i)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[0] + m_viewerData->m_extent.offset[0] - 2 * (m_viewerData->m_extent.extent[0] * 1.0f + 0.1f);
                    else
                        pt.x = (-0.5f + (float)(i)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[0] + m_viewerData->m_extent.offset[0];
                    pt.y = (-0.5f + (float)(j)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[1] + m_viewerData->m_extent.offset[1];
                    pt.z = (-0.5f + (float)(k)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[2] + m_viewerData->m_extent.offset[2];
                    pt.nx = (-0.5f + (float)(i)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[0] + m_viewerData->m_extent.offset[0] + 0.01f;
                    pt.ny = (-0.5f + (float)(j)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[1] + m_viewerData->m_extent.offset[1] + 0.01f; 
                    pt.nz = (-0.5f + (float)(k)/(float)(m_viewerData->m_n-1)) * m_viewerData->m_extent.extent[2] + m_viewerData->m_extent.offset[2] + 0.01f;
                    data[cnt++] = pt;                          
                }  


    glGenVertexArrays(1, &m_isectCloud.vao);
    glBindVertexArray(m_isectCloud.vao);

    glGenBuffers(1, &m_isectCloud.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_isectCloud.vbo);
    glBufferData(GL_ARRAY_BUFFER, cnt * sizeof(float6), data, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float6), (void*)0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float6), (void*)offsetof(float6, nx));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    std::cout << cnt << std::endl;
    
    m_isectCloud.count = cnt;
    m_isectCloud.okay = true;
    this->m_viewerData->m_isectCnt = cnt;
}


void Viewport3D::Home()
{
    m_camera.Home();
}

void Camera3D::Home()
{
    m_forward = glm::vec3(0.f, 0.f, -1.f);
    m_up = glm::vec3(0.f, 1.f, 0.f);
    m_right = glm::vec3(1.f, 0.f, 0.f);
    m_rotation.y = glm::radians(-90.f);
    m_moveVelocity = glm::vec3(0.f);
    m_lookVelocity = glm::vec2(0.f);
    m_position = glm::vec3(0.f);
    m_zoom = 1.f;
}

Camera3D::Camera3D()
{
    this->Home();
}

void Camera3D::Update(float deltaTime)
{
    m_position += (float)deltaTime * CAMERA_WALK_SPEED * m_moveVelocity.y * m_forward;
    m_position += (float)deltaTime * CAMERA_WALK_SPEED * m_moveVelocity.x * m_right;
    m_position += (float)deltaTime * CAMERA_WALK_SPEED * m_moveVelocity.z * m_up;
    m_rotation.y += (CAMERA_LOOK_SENSITIVITY * m_lookVelocity.x);
    m_rotation.x += (CAMERA_LOOK_SENSITIVITY * m_lookVelocity.y);

    // Clamp pitch value
    if (m_rotation.x > glm::radians(89.f))
        m_rotation.x = glm::radians(89.f);
    if (m_rotation.x < glm::radians(-89.f))
        m_rotation.x = glm::radians(-89.f);

    // Update forward vector
    m_forward.x = cos(m_rotation.y) * cos(m_rotation.x);
    m_forward.y = sin(m_rotation.x);
    m_forward.z = sin(m_rotation.y) * cos(m_rotation.x);
    m_forward = glm::normalize(m_forward);

    // Update right vector, which forward x world up
    m_right = glm::cross(m_forward, glm::vec3(0.f, 1.f, 0.f));
    m_right = glm::normalize(m_right);

    // Finally update the camera up vector
    m_up = glm::cross(m_right, m_forward);
}

glm::mat4 Camera3D::GetViewMatrix() const
{
    return glm::lookAt(m_position, m_position + m_forward, m_up);
}
glm::mat4 Camera3D::GetProjectionMatrix(float aspectRatio) const
{
    return glm::perspective(glm::radians(45.f), aspectRatio, 0.1f, 100.f);
}
glm::vec3 Camera3D::GetForward() const
{
    return m_forward;
}
glm::vec3 Camera3D::GetRight() const
{
    return m_right;
}
glm::vec3 Camera3D::GetUp() const
{
    return m_up;
}

void Camera3D::SetMoveVelocityX(float x)
{
    m_moveVelocity.x = x;
}
void Camera3D::SetMoveVelocityY(float y)
{
    m_moveVelocity.y = y;
}
void Camera3D::SetMoveVelocityZ(float z)
{
    m_moveVelocity.z = z;
}
void Camera3D::SetLookVelocityX(float x)
{
    m_lookVelocity.x = x;
}
void Camera3D::SetLookVelocityY(float y)
{
    m_lookVelocity.y = y;
}

void Camera3D::AddZoom(float val)
{
    m_zoom += val;
}
float Camera3D::GetZoom() const
{
    return m_zoom;
}