#include "modeler.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

extern bool arcball;
extern int last_x, last_y, curr_x, curr_y;
extern float orbit_yaw, orbit_pitch, orbit_distance;
extern void updateCameraFromOrbit();

void initGL() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClearDepth(1.0f);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_DEPTH_TEST);
    
    // Enable blending for transparency support (needed for board_t with PNG alpha)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    std::vector<GLuint> shaderList {
        csX75::LoadShaderGL(GL_VERTEX_SHADER, "vshader.glsl"),
        csX75::LoadShaderGL(GL_FRAGMENT_SHADER, "fshader.glsl")
    };
    shaderProgram = csX75::CreateProgramGL(shaderList);
    glUseProgram(shaderProgram);

    vPosition = glGetAttribLocation(shaderProgram, "vPosition");
    vColor = glGetAttribLocation(shaderProgram, "vColor");
    vNormal = glGetAttribLocation(shaderProgram, "vNormal");
    uvPosition = glGetAttribLocation(shaderProgram, "uvPosition");
    vTangent = glGetAttribLocation(shaderProgram, "vTangent");
    enableTex = glGetUniformLocation(shaderProgram, "enableTex");
    enableNorm = glGetUniformLocation(shaderProgram, "enableNorm");
    enableDisp = glGetUniformLocation(shaderProgram, "enableDisp");
    dispScale = glGetUniformLocation(shaderProgram, "dispScale");
    lightsEnabledLoc = glGetUniformLocation(shaderProgram, "lightsEnabled");
    projMat = glGetUniformLocation(shaderProgram, "projMat");
    viewMat = glGetUniformLocation(shaderProgram, "viewMat");
    rotMat = glGetUniformLocation(shaderProgram, "rotMat");
    kaLoc = glGetUniformLocation(shaderProgram, "ka");
    kdLoc = glGetUniformLocation(shaderProgram, "kd");
    ksLoc = glGetUniformLocation(shaderProgram, "ks");
    nLoc = glGetUniformLocation(shaderProgram, "shininess");
    projection_mat = glm::perspective(glm::radians(45.0f), width/height, 0.1f, 1000.0f);
    glUniform1i(lightsEnabledLoc, lights_enabled ? 1 : 0);
    
    // Initialize scene lights
    scene_lights.clear();
    scene_lights.push_back(Light(glm::vec4(-0.3f, 0.55f, -0.75f, 0.0f), 0.5f, glm::vec4(1.0f)));
    scene_lights.push_back(Light(glm::vec4(0.3f, 0.55f, 0.75f, 0.0f), 0.5f, glm::vec4(1.0f)));
    // scene_lights.push_back(Light(glm::vec4(10.0f, 0.0f, 0.0f, 1.0f), 0.5f, glm::vec4(1.0f, 0.0f, 0.0f, 1.0f)));
    
    setupSkybox();
}

void updateCamera() {
    extern bool modeling_mode;
    Camera& active_camera = use_scene_camera ? scene_camera : editing_camera;
    
    if (arcball && (curr_x != last_x || curr_y != last_y)) {
        float sensitivity = 0.005f;
        
        int delta_x = curr_x - last_x;
        int delta_y = curr_y - last_y;
        
        if (modeling_mode) {
            // Modeling mode: orbit around target
            orbit_yaw += delta_x * sensitivity;
            orbit_pitch += delta_y * sensitivity;
            orbit_pitch = glm::clamp(orbit_pitch, -glm::pi<float>() / 2.1f, glm::pi<float>() / 2.1f);
            updateCameraFromOrbit();
        } else {
            // Inspection mode: look around from current position
            orbit_yaw += delta_x * sensitivity;
            orbit_pitch += delta_y * sensitivity;
            orbit_pitch = glm::clamp(orbit_pitch, -glm::pi<float>() / 2.1f, glm::pi<float>() / 2.1f);
            
            // Calculate forward direction based on yaw and pitch
            glm::vec3 forward = glm::normalize(glm::vec3(
                cos(orbit_pitch) * sin(orbit_yaw),
                -sin(orbit_pitch),
                -cos(orbit_pitch) * cos(orbit_yaw)
            ));
            
            // Update target to look in that direction from current position
            active_camera.target = active_camera.position + forward * orbit_distance;
        }
        
        last_x = curr_x;
        last_y = curr_y;
    }
}

// Upload lights to shader
void uploadLightsToShader() {
    glUseProgram(shaderProgram);
    
    int count = std::min(static_cast<int>(scene_lights.size()), 8);
    glUniform1i(glGetUniformLocation(shaderProgram, "lightCount"), count);
    
    for (int i = 0; i < count; i++) {
        std::string base = "lights[" + std::to_string(i) + "].";
        glUniform4fv(glGetUniformLocation(shaderProgram, (base + "position").c_str()), 1, glm::value_ptr(scene_lights[i].position));
        glUniform4fv(glGetUniformLocation(shaderProgram, (base + "color").c_str()), 1, glm::value_ptr(scene_lights[i].color));
        glUniform1f(glGetUniformLocation(shaderProgram, (base + "intensity").c_str()), scene_lights[i].intensity);
    }
}

void renderGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Ensure main shader program is active for model rendering
    glUseProgram(shaderProgram);

    if (wireframe_mode) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    
    // Get view matrix from camera
    Camera& active_camera = use_scene_camera ? scene_camera : editing_camera;
    view_mat = active_camera.getViewMatrix();
    
    glUniformMatrix4fv(projMat, 1, GL_FALSE, glm::value_ptr(projection_mat));
    glUniformMatrix4fv(viewMat, 1, GL_FALSE, glm::value_ptr(view_mat));
    glUniform1f(dispScale, displacement_scale);  // Set displacement scale (adjustable with 9/0 keys)
    glUniform1i(lightsEnabledLoc, lights_enabled ? 1 : 0);
    
    // Upload lights to shader
    uploadLightsToShader();
}

// Recursively renders each node in the hierarchy tree using a stack.
void renderModel(model_t* node) {
    if (!node) return;

    glm::mat4 parent_transform = matrixStack.empty() ? glm::mat4(1.0f) : matrixStack.top();
    glm::mat4 current_transform = ((!node->inherit_parent_scale && node->parent) ? removeScale(parent_transform) : parent_transform) 
                                   * node->trans * node->rot * node->scale;
    
    matrixStack.push(current_transform);
    glUniformMatrix4fv(rotMat, 1, GL_FALSE, glm::value_ptr(current_transform));
    
    if (node->shape && node->visible) node->shape->draw();
    for (model_t* child : node->children) renderModel(child);
    
    matrixStack.pop();
}

void renderJointVisuals(sphere_t* sph, cylinder_t* cyl1, cylinder_t* cyl2,
                        const glm::vec3& pos_local, const glm::vec3& ax1_local,
                        const glm::vec3& ax2_local, bool two_dof, const model_t* node) {
    // Determine world transforms for the node whose joint is being edited
    glm::mat4 node_world = glm::mat4(1.0f);
    glm::mat4 node_world_no_scale = glm::mat4(1.0f);
    if (node) {
        node_world = getWorldTransform(node, false);
        node_world_no_scale = getWorldTransform(node, true);
    }
    
    glm::vec3 pos_world = glm::vec3(node_world * glm::vec4(pos_local, 1.0f));
    auto toWorldDir = [&](const glm::vec3& local_axis) {
        glm::vec3 world_axis = glm::vec3(node_world_no_scale * glm::vec4(local_axis, 0.0f));
        float len = glm::length(world_axis);
        return len > 0.0f ? (world_axis / len) : glm::vec3(0.0f, 1.0f, 0.0f);
    };
    glm::vec3 ax1_world = toWorldDir(ax1_local);
    glm::vec3 ax2_world = toWorldDir(ax2_local);
    
    auto makeTransform = [&](const glm::vec3& axis_world) {
        glm::vec3 up(0, 1, 0);
        glm::vec3 norm_axis = axis_world;
        glm::mat4 rot = glm::mat4(1.0f);
        if (glm::length(glm::cross(up, norm_axis)) > 0.001f) {
            glm::vec3 rot_axis = glm::normalize(glm::cross(up, norm_axis));
            float angle = acos(glm::clamp(glm::dot(up, norm_axis), -1.0f, 1.0f));
            rot = glm::rotate(glm::mat4(1.0f), angle, rot_axis);
        } else if (glm::dot(up, norm_axis) < 0.0f) {
            // Axis aligned opposite to up vector
            rot = glm::rotate(glm::mat4(1.0f), glm::pi<float>(), glm::vec3(1, 0, 0));
        }
        return glm::translate(glm::mat4(1.0f), pos_world) * rot;
    };
    
    if (sph) {
        glm::mat4 sphere_trans = glm::translate(glm::mat4(1.0f), pos_world);
        glUniformMatrix4fv(rotMat, 1, GL_FALSE, glm::value_ptr(sphere_trans));
        sph->draw();
    }
    
    if (cyl1) {
        glm::mat4 cyl1_trans = makeTransform(ax1_world);
        glUniformMatrix4fv(rotMat, 1, GL_FALSE, glm::value_ptr(cyl1_trans));
        cyl1->draw();
    }
    
    if (two_dof && cyl2) {
        glm::mat4 cyl2_trans = makeTransform(ax2_world);
        glUniformMatrix4fv(rotMat, 1, GL_FALSE, glm::value_ptr(cyl2_trans));
        cyl2->draw();
    }
}

void renderTrajectory(const std::vector<cylinder_t*>& cylinders, const std::vector<State>& states) {
    auto makeTransform = [](const glm::vec3& position, const glm::vec3& forward) {
        glm::vec3 up(0, 1, 0);
        glm::mat4 rot = glm::mat4(1.0f);
        if (glm::length(glm::cross(up, forward)) > 0.001f) {
            glm::vec3 rot_axis = glm::normalize(glm::cross(up, forward));
            float angle = acos(glm::clamp(glm::dot(up, forward), -1.0f, 1.0f));
            rot = glm::rotate(glm::mat4(1.0f), angle, rot_axis);
        } else if (glm::dot(up, forward) < 0.0f) {
            rot = glm::rotate(glm::mat4(1.0f), glm::pi<float>(), glm::vec3(1, 0, 0));
        }
        return glm::translate(glm::mat4(1.0f), position) * rot;
    };
    
    for (size_t i = 0; i < cylinders.size() && i < states.size(); i++) {
        if (states[i].size() >= 3) {
            glm::vec3 position = std::get<glm::vec3>(states[i][1]);
            glm::quat orientation = std::get<glm::quat>(states[i][2]);
            glm::mat3 rot_matrix = glm::mat3_cast(orientation);
            glm::vec3 forward = -rot_matrix[2];
            
            glm::mat4 transform = makeTransform(position, forward);
            glUniformMatrix4fv(rotMat, 1, GL_FALSE, glm::value_ptr(transform));
            cylinders[i]->draw();
        }
    }
}

int main(int argc, char** argv) {

    // Boilerplate to set up the window, and user input handling
    GLFWwindow* window;
    glfwSetErrorCallback(csX75::error_callback);

    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); 
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); 
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); 

    window = glfwCreateWindow(1280, 720, "Modeler", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }
  
    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;
    GLenum err = glewInit();
    if (GLEW_OK != err) {
        std::cerr<<"GLEW Init Failed : %s"<<std::endl;
    }
    glfwSetKeyCallback(window, csX75::key_callback);
    glfwSetMouseButtonCallback(window, csX75::mouse_button_callback);
    glfwSetCursorPosCallback(window, csX75::cursor_position_callback);
    glfwSetScrollCallback(window, csX75::scroll_callback);
    glfwSetFramebufferSizeCallback(window, csX75::framebuffer_size_callback);

    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);

    initGL();

    while (glfwWindowShouldClose(window) == 0) {
        // Call animation timer callback
        extern void animateTimerCallback(GLFWwindow*);
        animateTimerCallback(window);
        
        updateCamera();
        renderGL();

        matrixStack.push(glm::mat4(1.0f));
        
        renderModel(&model_root);
        
        if (joint_edit_mode && g_joint_sphere) {
            renderJointVisuals(g_joint_sphere, g_joint_cyl1, g_joint_cyl2, g_je_pos, g_je_axis1, g_je_axis2, g_je_2dof, g_je_node);
        }
        
        if (show_trajectory && !g_trajectory_cylinders.empty()) {
            extern std::vector<State> g_interpolated_trajectory_states;
            renderTrajectory(g_trajectory_cylinders, g_interpolated_trajectory_states);
        }
        
        matrixStack = std::stack<glm::mat4>();
        
        renderSkybox(view_mat, projection_mat);
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    // Clean up heap-allocated variables
    auto cleanup = [](model_t& root) {
        while (!root.children.empty()) delete root.children.back();
        delete root.shape;
        root.shape = nullptr;
    };
    cleanup(model_root);
    
    glfwTerminate();
    return 0;
}
