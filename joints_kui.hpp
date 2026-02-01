#pragma once

#include "gl_framework.hpp"
#include "hierarchical_model.hpp"
#include "shape.hpp"
#include "kui_utils.hpp"

// External variables for joint editing
extern bool joint_edit_mode;
extern sphere_t* g_joint_sphere;
extern cylinder_t* g_joint_cyl1;
extern cylinder_t* g_joint_cyl2;
extern glm::vec3 g_je_pos;
extern glm::vec3 g_je_axis1;
extern glm::vec3 g_je_axis2;
extern bool g_je_2dof;
extern model_t* g_je_node;

// Setup joint visualization objects
void setupJointVisualization(bool need_2dof) {
    if (!g_joint_sphere) {
        g_joint_sphere = new sphere_t(0.05f, 1, glm::vec4(1, 0, 0, 1));
        g_joint_cyl1 = new cylinder_t(0.01f, 1.0f, 1, glm::vec4(0, 1, 0, 1));
    }
    if (need_2dof && !g_joint_cyl2) {
        g_joint_cyl2 = new cylinder_t(0.01f, 1.0f, 1, glm::vec4(0, 0, 1, 1));
    } else if (!need_2dof && g_joint_cyl2) {
        delete g_joint_cyl2;
        g_joint_cyl2 = nullptr;
    }
}

// Cleanup joint visualization
void cleanupJointVisualization() {
    delete g_joint_sphere;
    delete g_joint_cyl1;
    delete g_joint_cyl2;
    g_joint_sphere = nullptr;
    g_joint_cyl1 = nullptr;
    g_joint_cyl2 = nullptr;
}

// Joint edit mode keyboard handler
void handleJointEditMode(GLFWwindow* window, int key, int scancode, int action, int mods,
                        model_t* root, int& joint_id_counter) {
    
    // Enter/exit joint edit mode with Ctrl+J
    if (key == GLFW_KEY_J && (mods & GLFW_MOD_CONTROL)) {
        if (!joint_edit_mode) {
            // Enter joint edit mode
            (*root).print_tree();
            int oid = getUserInput<int>("Enter object ID to add joint to: ");
            g_je_node = (*root).find(oid);
            
            if (!g_je_node) {
                std::cout << "Object not found\n";
                return;
            }
            
            int dof = getUserInput<int>("Enter DOF (1 or 2): ");
            g_je_2dof = (dof == 2);
            
            // Initialize joint position and axes
            g_je_pos = glm::vec3(0);
            g_je_axis1 = glm::vec3(1, 0, 0);
            g_je_axis2 = glm::vec3(0, 1, 0);
            
            setupJointVisualization(g_je_2dof);
            joint_edit_mode = true;
            
            std::cout << "=== JOINT EDIT MODE ===\n";
            std::cout << "T/R: translation/rotation | X/Y/Z: select axis | +/-: adjust\n";
            std::cout << "Shift+= rotates axis2 (2DOF only) | ENTER: save | Ctrl+J: cancel\n";
        } else {
            // Cancel and exit
            joint_edit_mode = false;
            g_je_node = nullptr;
            cleanupJointVisualization();
            std::cout << "Joint edit cancelled\n";
        }
        return;
    }
    
    // Save joint when ENTER is pressed in edit mode
    if (joint_edit_mode && key == GLFW_KEY_ENTER) {
        if (!g_je_node->joint) {
            g_je_node->joint = new joint_t();
            g_je_node->joint->name = "Joint_" + std::to_string(joint_id_counter++);
            g_je_node->joint->original_trans = g_je_node->trans;
            g_je_node->joint->original_rot = g_je_node->rot;
            
            std::string jname = getUserInput<std::string>("Enter joint name: ");
            if (!jname.empty()) g_je_node->joint->name = jname;
        }
        
        g_je_node->joint->position = g_je_pos;
        g_je_node->joint->axis1 = glm::normalize(g_je_axis1);
        g_je_node->joint->axis2 = glm::normalize(g_je_axis2);
        g_je_node->joint->has_2dof = g_je_2dof;
        
        std::cout << "Joint '" << g_je_node->joint->name << "' saved!\n";
        
        joint_edit_mode = false;
        g_je_node = nullptr;
        cleanupJointVisualization();
        return;
    }
    
    // Interactive joint positioning controls
    if (joint_edit_mode) {
        static bool trans_mode = false;
        static glm::vec3 edit_axis{1, 0, 0};
        
        if (key == GLFW_KEY_T) { 
            trans_mode = true; 
            std::cout << "Translation mode\n"; 
        }
        else if (key == GLFW_KEY_R) { 
            trans_mode = false; 
            std::cout << "Rotation mode\n"; 
        }
        else if (key == GLFW_KEY_X) edit_axis = glm::vec3(1, 0, 0);
        else if (key == GLFW_KEY_Y) edit_axis = glm::vec3(0, 1, 0);
        else if (key == GLFW_KEY_Z) edit_axis = glm::vec3(0, 0, 1);
        else if (key == GLFW_KEY_EQUAL || key == GLFW_KEY_MINUS) {
            float sign = (key == GLFW_KEY_EQUAL) ? 1.0f : -1.0f;
            
            if (trans_mode) {
                g_je_pos += sign * 0.1f * edit_axis;
            } else {
                glm::mat4 rot = glm::rotate(glm::mat4(1.0f), glm::radians(5.0f * sign), edit_axis);
                if (mods & GLFW_MOD_SHIFT && g_je_2dof) {
                    g_je_axis2 = orthonormalizeSecondary(g_je_axis1, 
                        glm::vec3(rot * glm::vec4(g_je_axis2, 0.0f)));
                } else {
                    g_je_axis1 = safeNormalize(glm::vec3(rot * glm::vec4(g_je_axis1, 0.0f)), 
                        glm::vec3(1, 0, 0));
                    if (g_je_2dof) {
                        g_je_axis2 = orthonormalizeSecondary(g_je_axis1, 
                            glm::vec3(rot * glm::vec4(g_je_axis2, 0.0f)));
                    }
                }
            }
        }
    }
}
