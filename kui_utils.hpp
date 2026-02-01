#pragma once

#include <iostream>
#include <string>
#include <limits>
#include <cmath>
#include <unordered_map>
#include "glm/vec3.hpp"
#include "glm/mat4x4.hpp"
#include "glm/gtc/matrix_transform.hpp"

// Forward declarations
class model_t;

// Helper function to get user input from terminal
template<typename T>
T getUserInput(const std::string& prompt) {
    std::cout << prompt;
    T value;
    std::cin >> value;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

// Specialization for string to use getline
template<>
inline std::string getUserInput<std::string>(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

// Safe normalize helper
inline glm::vec3 safeNormalize(const glm::vec3& v, const glm::vec3& fallback) {
    float len2 = glm::dot(v, v);
    if (len2 < 1e-6f) return fallback;
    return v / std::sqrt(len2);
}

// Orthonormalize secondary axis
inline glm::vec3 orthonormalizeSecondary(const glm::vec3& primary, const glm::vec3& secondary) {
    glm::vec3 norm_primary = safeNormalize(primary, glm::vec3(1, 0, 0));
    glm::vec3 orth = secondary - glm::dot(secondary, norm_primary) * norm_primary;
    if (glm::dot(orth, orth) < 1e-6f) {
        glm::vec3 reference = (std::abs(norm_primary.x) < 0.9f) ? glm::vec3(1, 0, 0) : glm::vec3(0, 1, 0);
        orth = glm::cross(norm_primary, reference);
        if (glm::dot(orth, orth) < 1e-6f) orth = glm::cross(norm_primary, glm::vec3(0, 0, 1));
    }
    return safeNormalize(orth, glm::vec3(0, 1, 0));
}

// Object manipulation state and functions
enum TransformMode { ROTATION, TRANSLATION, SCALING };

// Axes map
inline const std::unordered_map<int, glm::vec3>& getAxesMap() {
    static const std::unordered_map<int, glm::vec3> axes = {
        {GLFW_KEY_X, glm::vec3(1, 0, 0)},
        {GLFW_KEY_Y, glm::vec3(0, 1, 0)},
        {GLFW_KEY_Z, glm::vec3(0, 0, 1)}
    };
    return axes;
}

// Modes map
inline const std::unordered_map<int, int>& getModesMap() {
    static const std::unordered_map<int, int> modes = {
        {GLFW_KEY_R, ROTATION}, 
        {GLFW_KEY_T, TRANSLATION}, 
        {GLFW_KEY_G, SCALING}
    };
    return modes;
}

// Set transformation mode (R/T/G)
inline bool handleModeSelection(int key, int& curr_mode) {
    const auto& modes = getModesMap();
    if (modes.count(key)) {
        curr_mode = modes.at(key);
        const char* mode_names[] = {"ROTATION", "TRANSLATION", "SCALING"};
        std::cout << "Mode set to " << mode_names[curr_mode] << std::endl;
        return true;
    }
    return false;
}

// Set transformation axis (X/Y/Z)
inline bool handleAxisSelection(int key, glm::vec3& axis) {
    const auto& axes = getAxesMap();
    if (axes.count(key)) {
        axis = axes.at(key);
        const char axis_names[] = {'X', 'Y', 'Z'};
        int axis_idx = (axis.x != 0.0f) ? 0 : (axis.y != 0.0f) ? 1 : 2;
        std::cout << "Axis set to " << axis_names[axis_idx] << std::endl;
        return true;
    }
    return false;
}

// Apply transformation (+/- keys)
inline bool handleTransformAdjustment(int key, int mods, int curr_mode, const glm::vec3& axis, model_t* curr_node) {
    if (key != GLFW_KEY_EQUAL && key != GLFW_KEY_MINUS) return false;
    if (!curr_node) return false;
    
    float sign = (key == GLFW_KEY_EQUAL) ? 1.0f : -1.0f;
    float scale_step = (mods & GLFW_MOD_SHIFT) ? 10.0f : 0.1f;
    float rotate_scale = (mods & GLFW_MOD_SHIFT) ? 10.0f : 2.0f;
    
    if (curr_mode == ROTATION) {
        curr_node->rot = glm::rotate(curr_node->rot, glm::radians(1.0f * sign * rotate_scale), axis);
    }
    else if (curr_mode == TRANSLATION) {
        curr_node->trans = glm::translate(curr_node->trans, sign * rotate_scale * 0.05f * axis);
    }
    else if (curr_mode == SCALING && (mods & GLFW_MOD_CONTROL)) {
        // Uniform scaling
        curr_node->scale[0][0] += sign * scale_step;
        curr_node->scale[1][1] += sign * scale_step;
        curr_node->scale[2][2] += sign * scale_step;
    }
    else if (curr_mode == SCALING) {
        // Non-uniform scaling
        if (axis.x != 0.0f) curr_node->scale[0][0] += sign * scale_step * axis.x;
        if (axis.y != 0.0f) curr_node->scale[1][1] += sign * scale_step * axis.y;
        if (axis.z != 0.0f) curr_node->scale[2][2] += sign * scale_step * axis.z;
    }
    
    return true;
}

// Handle object selection (O key) - prints only direct children
inline bool handleObjectSelection(model_t* root, model_t*& curr_node, bool only_direct_children = false) {
    if (!root) return false;
    
    std::cout << "===================================\n";
    if (only_direct_children) {
        // Print only direct children of root
        std::cout << "Direct children of root:\n";
        for (auto* child : root->children) {
            if (child->shape) {
                std::cout << "  ID: " << child->shape->id() 
                         << " - " << child->shape->name << "\n";
            }
        }
    } else {
        // Print entire hierarchy
        root->print_tree();
    }
    
    int id = getUserInput<int>("Choose the ID of the node to select (use -1 for root): ");
    std::cout << "===================================\n";
    
    model_t* selected_node = (id == -1) ? root : root->find(id);
    if (selected_node) {
        curr_node = selected_node;
        std::cout << "Successfully selected node with ID " << id << "!\n";
        if (selected_node->shape)
            std::cout << "Selected node: " << selected_node->shape->name << "\n";
        else 
            std::cout << "Selected root node\n";
        return true;
    } else {
        std::cout << "Node with ID " << id << " not found!\n";
        return false;
    }
}

