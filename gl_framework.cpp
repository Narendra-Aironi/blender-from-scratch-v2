#include "gl_framework.hpp"
#include "hierarchical_model.hpp"
#include "shape.hpp"
#include "kui_utils.hpp"
#include "modeler.hpp"  // For Camera class and extern declarations
#include "utils.hpp"  // For State and Param types
#include "modeling_kui.hpp"
#include "joints_kui.hpp"
#include "inspection_kui.hpp"
#include "animate_kui.hpp"
#include <algorithm>
#include <functional>
#include <limits>
#include <sstream>
#include <vector>
#include <cmath>

model_t* root = &model_root;
bool animate_mode = false;

int last_x, last_y, curr_x, curr_y;
bool arcball = false;
int joint_id_counter = 0;  // Global joint ID counter for creating new joints

// Orbit camera state (yaw, pitch, distance computed here for controls)
float orbit_yaw = 0.0f;
float orbit_pitch = 0.0f;
float orbit_distance = 12.0f;

// Update camera position based on orbit parameters
void updateCameraFromOrbit() {
    Camera& active_camera = use_scene_camera ? scene_camera : editing_camera;
    active_camera.position = active_camera.target + glm::vec3(
        -orbit_distance * cos(orbit_pitch) * sin(orbit_yaw),
        orbit_distance * sin(orbit_pitch),
        orbit_distance * cos(orbit_pitch) * cos(orbit_yaw)
    );
}

// Calculate world transform of a node (optionally excluding scale)
glm::mat4 getWorldTransform(const model_t* node, bool exclude_scale) {
    if (!node) return glm::mat4(1.0f);
    
    glm::mat4 parent_transform = getWorldTransform(node->parent, exclude_scale);
    glm::mat4 local = node->trans * node->rot * (exclude_scale ? glm::mat4(1.0f) : node->scale);
    
    if (exclude_scale || (!node->inherit_parent_scale && node->parent)) {
        return removeScale(parent_transform) * local;
    }
    return parent_transform * local;
}

namespace csX75 {

    //!GLFW Error Callback
    void error_callback(int error, const char * description) {
        std::cerr << description << std::endl;
    }

    //!GLFW framebuffer resize callback
    void framebuffer_size_callback(GLFWwindow * window, int w, int h) {
        //!Resize the viewport to fit the window size - draw to entire window
        glViewport(0, 0, w, h);
        // Update width and height for other calculations
        width = static_cast<float>(w);
        height = static_cast<float>(h);
        // Update projection matrix with new aspect ratio
        projection_mat = glm::perspective(glm::radians(45.0f), width/height, 0.1f, 1000.0f);
        glUniformMatrix4fv(projMat, 1, GL_FALSE, glm::value_ptr(projection_mat));
    }

    //!GLFW keyboard callback
    void key_callback(GLFWwindow * window, int key, int scancode, int action, int mods) {
        if (action != GLFW_PRESS && action != GLFW_REPEAT) return;
        
        // Camera translation in camera space with arrow keys and PageUp/PageDown
        float move_speed = (mods & GLFW_MOD_SHIFT) ? 5.0f : 1.0f;
        
        // Calculate camera-space axes based on current orbit angles
        glm::vec3 forward = glm::normalize(glm::vec3(
            cos(orbit_pitch) * sin(orbit_yaw),
            -sin(orbit_pitch),
            -cos(orbit_pitch) * cos(orbit_yaw)
        ));
        glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0.0f, 1.0f, 0.0f)));
        glm::vec3 up = glm::normalize(glm::cross(right, forward));
        
        Camera& active_camera = use_scene_camera ? scene_camera : editing_camera;
        
        // Camera movement depends on mode
        if (modeling_mode) {
            // Modeling mode: arrow keys pan target, pageup/down move forward/back
            if (key == GLFW_KEY_LEFT) {
                active_camera.target -= right * move_speed;
                updateCameraFromOrbit();
            }
            else if (key == GLFW_KEY_RIGHT) {
                active_camera.target += right * move_speed;
                updateCameraFromOrbit();
            }
            else if (key == GLFW_KEY_UP) {
                active_camera.target += up * move_speed;
                updateCameraFromOrbit();
            }
            else if (key == GLFW_KEY_DOWN) {
                active_camera.target -= up * move_speed;
                updateCameraFromOrbit();
            }
            else if (key == GLFW_KEY_PAGE_UP) {
                active_camera.target += forward * move_speed;
                updateCameraFromOrbit();
            }
            else if (key == GLFW_KEY_PAGE_DOWN) {
                active_camera.target -= forward * move_speed;
                updateCameraFromOrbit();
            }
        } else {
            // Inspection mode: arrow keys move position, up/down = forward/back, pageup/down = up/down
            if (key == GLFW_KEY_LEFT) {
                active_camera.position -= right * move_speed;
                active_camera.target -= right * move_speed;
            }
            else if (key == GLFW_KEY_RIGHT) {
                active_camera.position += right * move_speed;
                active_camera.target += right * move_speed;
            }
            else if (key == GLFW_KEY_UP) {
                active_camera.position += forward * move_speed;
                active_camera.target += forward * move_speed;
            }
            else if (key == GLFW_KEY_DOWN) {
                active_camera.position -= forward * move_speed;
                active_camera.target -= forward * move_speed;
            }
            else if (key == GLFW_KEY_PAGE_UP) {
                active_camera.position += up * move_speed;
                active_camera.target += up * move_speed;
            }
            else if (key == GLFW_KEY_PAGE_DOWN) {
                active_camera.position -= up * move_speed;
                active_camera.target -= up * move_speed;
            }
        }
        
        if (action != GLFW_PRESS && key != GLFW_KEY_SPACE) return;
        
        // Reset rotation only, keep translation
        if (key == GLFW_KEY_H) {
            orbit_yaw = 0.0f;
            orbit_pitch = 0.0f;
            updateCameraFromOrbit();
            std::cout << "Camera rotation reset" << std::endl;
        }

        if (key == GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(window, GLFW_TRUE);

        // Wireframe toggle (available in all modes)
        if (key == GLFW_KEY_W) {
            wireframe_mode = !wireframe_mode;
            if (wireframe_mode) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            else glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            return;
        }
        
        // Lights toggle (available in all modes)
        if (key == GLFW_KEY_TAB) {
            lights_enabled = !lights_enabled;
            std::cout << (lights_enabled ? "Lights enabled" : "Lights disabled") << std::endl;
            return;
        }

        // Mode switching
        if (key == GLFW_KEY_M) {
            modeling_mode = true;
            animate_mode = false;
            std::cout << "Switched to MODELING mode - all editing features enabled" << std::endl;
            return;
        }
        else if (key == GLFW_KEY_I) {
            modeling_mode = false;
            animate_mode = false;
            std::cout << "Switched to INSPECTION mode - only camera, view controls, and joint manipulation enabled" << std::endl;
            return;
        }
        else if (key == GLFW_KEY_A) {
            modeling_mode = false;
            animate_mode = true;
            std::cout << "Switched to ANIMATE mode - press P to play, R to record" << std::endl;
            return;
        }
        
        // Camera switching (K key)
        if (key == GLFW_KEY_K) {
            use_scene_camera = !use_scene_camera;
            std::cout << "Switched to " << (use_scene_camera ? "SCENE CAMERA" : "EDITING CAMERA") << std::endl;
            return;
        }

        static model_t* curr_node = root;
        static model_t* saved_curr_node = nullptr;
        static int level = 0;
        static glm::vec3 axis;
        static int curr_mode = 0; // 0=ROTATION, 1=TRANSLATION, 2=SCALING
        
        // === ANIMATE MODE ===
        if (animate_mode) {
            handleAnimateMode(window, key, mods);
            return;
        }
        
        // === INSPECTION MODE (with joint manipulation) ===
        if (!modeling_mode) {
            handleInspectionMode(window, key, mods, root, curr_node, saved_curr_node);
            return;
        }
        
        // Find key level in hierarchy (only for modeling mode)
        std::unordered_map<int, std::vector<int>> kui {
            {0, {GLFW_KEY_M, GLFW_KEY_I, GLFW_KEY_ESCAPE, GLFW_KEY_S, GLFW_KEY_J}},
            {1, {GLFW_KEY_1, GLFW_KEY_2, GLFW_KEY_3, GLFW_KEY_4, GLFW_KEY_5, GLFW_KEY_7, GLFW_KEY_L, GLFW_KEY_O}},
            {2, {GLFW_KEY_R, GLFW_KEY_T, GLFW_KEY_G, GLFW_KEY_C, GLFW_KEY_N, GLFW_KEY_V, GLFW_KEY_P, GLFW_KEY_U}},
            {3, {GLFW_KEY_X, GLFW_KEY_Y, GLFW_KEY_Z, GLFW_KEY_RIGHT_BRACKET, GLFW_KEY_LEFT_BRACKET, GLFW_KEY_ENTER}},
            {4, {GLFW_KEY_EQUAL, GLFW_KEY_MINUS}}
        };
        
        int key_level = -1;
        for (const auto &kv : kui) {
            int i = kv.first;
            const auto &vec = kv.second;
            if (std::find(vec.begin(), vec.end(), key) != vec.end()) {
                key_level = i;
                break;
            }
        }
        if (key_level == -1) return;
        
        // === JOINT EDIT MODE (Ctrl+J) - works in modeling mode ===
        if (modeling_mode && joint_edit_mode) {
            handleJointEditMode(window, key, scancode, action, mods, root, joint_id_counter);
            return;
        }
        
        // Enter joint edit mode (Ctrl+J) - only in modeling mode
        if (modeling_mode && key == GLFW_KEY_J && (mods & GLFW_MOD_CONTROL)) {
            handleJointEditMode(window, key, scancode, action, mods, root, joint_id_counter);
            return;
        }
        
        // === MODELING MODE ===
        if (modeling_mode) {
            handleModelingMode(window, key, scancode, action, mods, root, curr_node, level, axis, curr_mode, key_level);
            return;
        }
    }

    void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
        if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
            arcball = true;
            double x, y;
            glfwGetCursorPos(window, &x, &y);
            last_x = curr_x = static_cast<int>(x);
            last_y = curr_y = static_cast<int>(y);
        } else arcball = false;
    }

    void cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
        if (arcball) {
            curr_x = static_cast<int>(xpos);
            curr_y = static_cast<int>(ypos);
        }
    }

    void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
        // Zoom by adjusting orbit distance
        float zoom_factor = 0.5f;
        orbit_distance -= static_cast<float>(yoffset) * zoom_factor;
        orbit_distance = glm::max(0.1f, orbit_distance);
        updateCameraFromOrbit();
    }
};


// Helper to write vec3/vec4/mat4
namespace {
    void writeVec3(std::ostream& out, const glm::vec3& v) { out << v.x << " " << v.y << " " << v.z; }
    void writeVec4(std::ostream& out, const glm::vec4& v) { out << v.x << " " << v.y << " " << v.z << " " << v.w; }
    void writeMat4(std::ostream& out, const glm::mat4& m) { 
        for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) out << " " << m[i][j]; 
    }
    void readMat4(std::istringstream& iss, glm::mat4& m) {
        for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) iss >> m[i][j];
    }
}

// Save model recursively
void saveModelRecursive(const model_t* node, std::ostream& out, int indent = 0) {
    std::string ind(indent, ' ');
    
    // Object header
    if (node->shape) {
        const char* types[] = {"SPHERE", "CYLINDER", "BOX", "CONE", "BOARD"};
        out << ind << "object " << node->shape->name << " " << node->shape->level << " " << types[node->shape->shapetype] << "\n";
        
        // Color params
        glm::vec4 color = node->shape->colors.empty() ? glm::vec4(1.0f) : node->shape->colors[0];
        out << ind << "params "; writeVec4(out, color);
        if (node->shape->shapetype == shape_t::CONE_SHAPE) {
            if (cone_t* cone = dynamic_cast<cone_t*>(node->shape)) out << " " << cone->top_ratio;
        }
        out << "\n";
        
        // Material
        out << ind << "material "; writeVec4(out, node->shape->ka); out << " ";
        writeVec4(out, node->shape->kd); out << " "; writeVec4(out, node->shape->ks); 
        out << " " << node->shape->n << "\n";
        
        // Texture
        if (node->shape->enableTexture) {
            out << ind << "texture " << node->shape->texturepath << " " << node->shape->texmap << " " 
                << node->shape->textureRepeatU << " " << node->shape->textureRepeatV << " " 
                << node->shape->enableNormal << " " << node->shape->enableDisplacement << "\n";
        }
    } else {
        out << ind << "object root 0 ROOT\n";
    }
    
    // Transform
    out << ind << "transform"; writeMat4(out, node->trans); writeMat4(out, node->rot); 
    writeMat4(out, node->scale); out << "\n";
    out << ind << "inherit_parent_scale " << node->inherit_parent_scale << "\n";
    
    // Joint
    if (node->joint) {
        out << ind << "joint " << node->joint->name << " ";
        writeVec3(out, node->joint->position); out << " ";
        writeVec3(out, safeNormalize(node->joint->axis1, glm::vec3(1, 0, 0))); out << " ";
        writeVec3(out, orthonormalizeSecondary(node->joint->axis1, node->joint->axis2)); 
        out << " " << node->joint->has_2dof << "\n";
        out << ind << "joint_orig_trans"; writeMat4(out, node->joint->original_trans); out << "\n";
        out << ind << "joint_orig_rot"; writeMat4(out, node->joint->original_rot); out << "\n";
        out << ind << "joint_angles " << node->joint->angle1 << " " << node->joint->angle2 << "\n";
    }
    
    for (auto* child : node->children) saveModelRecursive(child, out, indent + 2);
    out << ind << "endobject\n";
}

void saveModel(const model_t* root, const std::string& filename) {
    std::ofstream out(filename);
    if (out) saveModelRecursive(root, out);
    else std::cerr << "Error opening file: " << filename << std::endl;
}
    
// Load model from .mod file
void loadModel(const std::string& filename, model_t* root) {
    std::ifstream in(filename);
    if (!in) { std::cerr << "Cannot open file: " << filename << std::endl; return; }
    
    // Extract base filename without "models/" prefix and extension
    std::string base_name = filename;
    if (base_name.substr(0, 7) == "models/") {
        base_name = base_name.substr(7);  // Remove "models/" prefix
    }
    size_t last_dot = base_name.find_last_of('.');
    if (last_dot != std::string::npos) {
        base_name = base_name.substr(0, last_dot);  // Remove extension
    }
    current_model_filename = base_name;
    
    for (auto* child : root->children) delete child;
    root->children.clear();
    g_body75_node = nullptr;
    
    std::stack<model_t*> stack;
    stack.push(root);
    std::string line, word;
    
    while (std::getline(in, line)) {
        line.erase(0, line.find_first_not_of(" \t"));
        std::istringstream iss(line);
        if (!(iss >> word)) continue;
        
        if (word == "object") {
            std::string name, type;
            int level;
            iss >> name >> level >> type;
            if (type == "ROOT") continue;
            
            // Read params line
            glm::vec4 color(0.7f, 0.7f, 0.7f, 1.0f);
            float top_ratio = 0.0f;
            std::streampos pos = in.tellg();
            if (std::getline(in, line)) {
                line.erase(0, line.find_first_not_of(" \t"));
                std::istringstream piss(line);
                std::string pword;
                if (piss >> pword && pword == "params") {
                    piss >> color.r >> color.g >> color.b >> color.a;
                    if (type == "CONE") piss >> top_ratio;
                } else {
                    in.seekg(pos);
                }
            }
            
            // Create shape
            shape_t* shape = nullptr;
            if (type == "SPHERE") shape = new sphere_t(0.5f, level, color);
            else if (type == "CYLINDER") shape = new cylinder_t(0.5f, 1.0f, level, color);
            else if (type == "BOX") shape = new box_t(1.0f, level, color);
            else if (type == "CONE") shape = new cone_t(0.5f, 1.0f, level, color, top_ratio);
            else if (type == "BOARD") shape = new board_t(1.0f, 1.0f, level, color);
            
            if (shape) {
                shape->set_name(name);
                model_t* new_node = new model_t(shape, stack.top());
                stack.push(new_node);
                if (name == "Body75") g_body75_node = new_node;
            }
        }
        else if (word == "material" && stack.top()->shape) {
            iss >> stack.top()->shape->ka.x >> stack.top()->shape->ka.y >> stack.top()->shape->ka.z >> stack.top()->shape->ka.w
                >> stack.top()->shape->kd.x >> stack.top()->shape->kd.y >> stack.top()->shape->kd.z >> stack.top()->shape->kd.w
                >> stack.top()->shape->ks.x >> stack.top()->shape->ks.y >> stack.top()->shape->ks.z >> stack.top()->shape->ks.w
                >> stack.top()->shape->n;
        }
        else if (word == "texture") {
            std::string texpath;
            int texmap;
            float repeatU = 1.0f, repeatV = 1.0f;
            bool enableNorm = false, enableDisp = false;
            iss >> texpath >> texmap >> repeatU >> repeatV >> enableNorm >> enableDisp;
            stack.top()->shape->addTexture(static_cast<shape_t::texture_map>(texmap), texpath, 
                                          false, repeatU, enableNorm, enableDisp);
            if (repeatV != repeatU) stack.top()->shape->updateTextureRepeatV(repeatV);
        }
        else if (word == "transform") {
            readMat4(iss, stack.top()->trans);
            readMat4(iss, stack.top()->rot);
            readMat4(iss, stack.top()->scale);
        }
        else if (word == "inherit_parent_scale") {
            iss >> stack.top()->inherit_parent_scale;
        }
        else if (word == "joint") {
            std::string jname;
            glm::vec3 pos, axis1, axis2;
            bool has_2dof;
            iss >> jname >> pos.x >> pos.y >> pos.z 
                >> axis1.x >> axis1.y >> axis1.z >> axis2.x >> axis2.y >> axis2.z >> has_2dof;
            
            stack.top()->joint = new joint_t();
            stack.top()->joint->name = jname;
            stack.top()->joint->position = pos;
            stack.top()->joint->axis1 = safeNormalize(axis1, glm::vec3(1, 0, 0));
            stack.top()->joint->axis2 = orthonormalizeSecondary(stack.top()->joint->axis1, axis2);
            stack.top()->joint->has_2dof = has_2dof;
        }
        else if (word == "joint_orig_trans" && stack.top()->joint) {
            readMat4(iss, stack.top()->joint->original_trans);
        }
        else if (word == "joint_orig_rot" && stack.top()->joint) {
            readMat4(iss, stack.top()->joint->original_rot);
        }
        else if (word == "joint_angles" && stack.top()->joint) {
            iss >> stack.top()->joint->angle1 >> stack.top()->joint->angle2;
        }
        else if (word == "endobject") {
            if (stack.top()->shape) stack.top()->shape->updateBuffer();
            if (stack.size() > 1) stack.pop();
        }
    }
}
