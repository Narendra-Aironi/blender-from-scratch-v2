#pragma once

#include "gl_framework.hpp"
#include "hierarchical_model.hpp"
#include "shape.hpp"
#include "kui_utils.hpp"
#include <algorithm>
#include <functional>
#include <sstream>

// Forward declarations
class Camera;
void clearInspectionNodeReference(model_t* node);

// External variables needed for modeling mode
extern Camera scene_camera;
extern model_t model_root;
extern model_t* g_body75_node;

// Modeling mode keyboard handler
void handleModelingMode(GLFWwindow* window, int key, int scancode, int action, int mods,
                       model_t* root, model_t*& curr_node, int& level,
                       glm::vec3& axis, int& curr_mode, int key_level) {
    
    shape_t* shape = nullptr;
    
    static const std::unordered_map<int, std::function<shape_t*()>> shapes = {
        {GLFW_KEY_1, []{ return new sphere_t(0.5, 1, glm::vec4(1, 1, 1, 1)); }},
        {GLFW_KEY_2, []{ return new cylinder_t(0.5, 1, 1, glm::vec4(1, 1, 1, 1)); }},
        {GLFW_KEY_3, []{ return new box_t(1, 1, glm::vec4(1, 1, 1, 1)); }},
        {GLFW_KEY_7, []{ return new board_t(1, 1, 1, glm::vec4(1, 1, 1, 1)); }}
    };
    
    // Set mode (R/T/G) - using shared function
    if (handleModeSelection(key, curr_mode)) {
        // Mode was set
    }
    // Set axis (X/Y/Z) - using shared function
    else if (handleAxisSelection(key, axis)) {
        // Axis was set
    }
    // Create shapes
    else if (shapes.count(key)) {
        shape = shapes.at(key)();
    }
    else if (key == GLFW_KEY_4) {
        float ratio = getUserInput<float>("Enter top/bottom radius ratio (0.0 = cone, 1.0 = cylinder): ");
        ratio = glm::clamp(ratio, 0.0f, 1.0f);
        shape = new cone_t(0.5, 1, 1, glm::vec4(1, 1, 1, 1), ratio);
    }
    // Delete node with 5 key
    else if (key == GLFW_KEY_5 && curr_node != root) {
        model_t* todel = curr_node;
        curr_node = curr_node->parent ? curr_node->parent : root;
        delete todel;
    }
    // Save/Load model
    else if (key == GLFW_KEY_S || key == GLFW_KEY_L) {
        std::string filename = getUserInput<std::string>(
            "Enter filename to " + std::string(key == GLFW_KEY_S ? "save" : "load") + " model (e.g., model.mod): "
        );
        if (!filename.empty()) {
            if (filename.find(".mod") == std::string::npos) filename += ".mod";
            if (key == GLFW_KEY_S) {
                saveModel(root, filename);
                std::cout << "Model saved to " << filename << std::endl;
            } else {
                loadModel(filename, root);
                curr_node = root;
                std::cout << "Model loaded from " << filename << std::endl;
            }
        } else {
            std::cout << (key == GLFW_KEY_S ? "Save" : "Load") << " cancelled - no filename provided." << std::endl;
        }
    }
    // Choose RGB color
    else if (key == GLFW_KEY_C && curr_node->shape) {
        std::string input_line = getUserInput<std::string>("Enter Color (r g b): ");
        if (input_line.empty()) { 
            std::cout << "No input provided, keeping current color." << std::endl; 
            return; 
        }
        
        std::istringstream iss(input_line);
        int r, g, b;
        if (!(iss >> r >> g >> b)) { 
            std::cout << "Invalid color format, keeping current color." << std::endl; 
            return; 
        }
        
        auto clamp = [](int v) { return std::max(0, std::min(255, v)) / 255.0f; };
        curr_node->shape->change_color(glm::vec4(clamp(r), clamp(g), clamp(b), 1.0f));
    }
    // Change tessellation level
    else if (key == GLFW_KEY_V && curr_node->shape) {
        GLuint new_level = getUserInput<GLuint>("Enter new tessellation level (0-4): ");
        
        shape_t* old_shape = curr_node->shape;
        shape_t* new_shape = nullptr;
        glm::vec4 color = old_shape->colors.empty() ? glm::vec4(1.0f) : old_shape->colors[0];
        
        switch (old_shape->shapetype) {
            case shape_t::SPHERE_SHAPE:    
                new_shape = new sphere_t(0.5f, new_level, color); 
                break;
            case shape_t::CYLINDER_SHAPE:  
                new_shape = new cylinder_t(0.5f, 1.0f, new_level, color); 
                break;
            case shape_t::CONE_SHAPE: {
                cone_t* old_cone = dynamic_cast<cone_t*>(old_shape);
                float tr = old_cone ? old_cone->top_ratio : 0.0f;
                new_shape = new cone_t(0.5f, 1.0f, new_level, color, tr);
                break;
            }
            case shape_t::BOX_SHAPE:       
                new_shape = new box_t(1.0f, new_level, color); 
                break;
            case shape_t::BOARD_SHAPE:     
                new_shape = new board_t(1.0f, 1.0f, new_level, color); 
                break;
            default: break;
        }
        
        if (new_shape) {
            new_shape->set_name(old_shape->name);
            new_shape->ka = old_shape->ka;
            new_shape->kd = old_shape->kd;
            new_shape->ks = old_shape->ks;
            new_shape->n = old_shape->n;
            
            if (old_shape->textureid != 0 && !old_shape->texturepath.empty()) {
                new_shape->addTexture(old_shape->texmap, old_shape->texturepath, 
                                     old_shape->enableLOD, old_shape->textureRepeatU, 
                                     old_shape->enableNormal, old_shape->enableDisplacement);
                if (old_shape->textureRepeatV != old_shape->textureRepeatU) {
                    new_shape->updateTextureRepeatV(old_shape->textureRepeatV);
                }
            }
            
            curr_node->shape = new_shape;
            delete old_shape;
            std::cout << "Successfully changed tessellation level to " << new_level << std::endl;
        }
    }
    // Give name to shape
    else if (key == GLFW_KEY_N && curr_node->shape) {
        std::cout << "Current name: " << curr_node->shape->name << "\n";
        std::string new_name = getUserInput<std::string>("Enter new name for the shape: ");
        if (!new_name.empty()) {
            curr_node->shape->set_name(new_name);
            std::cout << "Name changed to: " << new_name << std::endl;
        } else {
            std::cout << "No name entered, keeping current name." << std::endl;
        }
    }
    // Change material properties
    else if (key == GLFW_KEY_P && curr_node->shape) {
        std::string input_line = getUserInput<std::string>("Enter material constants ka, kd, ks and n (separated with spaces): ");
        if (input_line.empty()) { 
            std::cout << "No input provided, keeping current properties." << std::endl; 
            return; 
        }
        
        std::istringstream iss(input_line);
        float ka, kd, ks;
        unsigned int n;
        if (!(iss >> ka >> kd >> ks >> n)) { 
            std::cout << "Invalid material properties" << std::endl; 
            return; 
        }
        
        curr_node->shape->changeMaterialProperties(glm::vec4(ka), glm::vec4(kd), glm::vec4(ks), n);
    }
    // Add texture
    else if (key == GLFW_KEY_U && curr_node->shape) {
        std::string filepath = getUserInput<std::string>("Enter texture filepath: ");
        if (!filepath.empty()) {
            char mapping_type = getUserInput<char>("Choose mapping type (s=sphere, b=box): ");
            char use_normal = getUserInput<char>("Do you want to use a normal map? (y/n): ");
            char use_displacement = getUserInput<char>("Do you want to use a displacement map? (y/n): ");
            
            shape_t::texture_map map_type = (mapping_type == 'b' || mapping_type == 'B') 
                ? shape_t::BOX : shape_t::SPHERE;
            
            bool enableNormal = (use_normal == 'y' || use_normal == 'Y');
            bool enableDisplacement = (use_displacement == 'y' || use_displacement == 'Y');
            curr_node->shape->addTexture(map_type, filepath, false, 1.0f, enableNormal, enableDisplacement);
            std::cout << "Texture added with " << (map_type == shape_t::BOX ? "BOX" : "SPHERE") 
                     << " mapping (use [ ] to adjust repeat)" << std::endl;
            if (enableNormal) std::cout << "Normal map enabled" << std::endl;
            if (enableDisplacement) std::cout << "Displacement map enabled" << std::endl;
        } else {
            std::cout << "No filepath provided, texture not added." << std::endl;
        }
    }
    // Texture repeat controls
    else if (key == GLFW_KEY_RIGHT_BRACKET && curr_node->shape && curr_node->shape->enableTexture) {
        if (mods & GLFW_MOD_SHIFT) {
            float new_repeat = curr_node->shape->textureRepeatV + 1.0f;
            curr_node->shape->updateTextureRepeatV(new_repeat);
            std::cout << "Texture repeat V (vertical) increased to " << new_repeat << std::endl;
        } else {
            float new_repeat = curr_node->shape->textureRepeatU + 1.0f;
            curr_node->shape->updateTextureRepeatU(new_repeat);
            std::cout << "Texture repeat U (horizontal) increased to " << new_repeat << std::endl;
        }
    }
    else if (key == GLFW_KEY_LEFT_BRACKET && curr_node->shape && curr_node->shape->enableTexture) {
        if (mods & GLFW_MOD_SHIFT) {
            float new_repeat = std::max(1.0f, curr_node->shape->textureRepeatV - 1.0f);
            curr_node->shape->updateTextureRepeatV(new_repeat);
            std::cout << "Texture repeat V (vertical) decreased to " << new_repeat << std::endl;
        } else {
            float new_repeat = std::max(1.0f, curr_node->shape->textureRepeatU - 1.0f);
            curr_node->shape->updateTextureRepeatU(new_repeat);
            std::cout << "Texture repeat U (horizontal) decreased to " << new_repeat << std::endl;
        }
    }
    // Select node by ID - using shared function (shows full hierarchy for modeling mode)
    else if (key == GLFW_KEY_O) {
        handleObjectSelection(root, curr_node, false);
    }
    
    // Create new shape node
    if (key_level == 1 && shape) {
        auto* node = new model_t(shape, curr_node);
        
        // New shapes are created at the parent's origin (identity transform)
        node->trans = glm::mat4(1.0f);
        
        // Check if parent has scaling
        for (model_t* ancestor = curr_node; ancestor; ancestor = ancestor->parent) {
            glm::vec3 scale(glm::length(glm::vec3(ancestor->scale[0])), 
                           glm::length(glm::vec3(ancestor->scale[1])), 
                           glm::length(glm::vec3(ancestor->scale[2])));
            if (abs(scale.x - 1.0f) > 0.001f || abs(scale.y - 1.0f) > 0.001f || abs(scale.z - 1.0f) > 0.001f) {
                node->inherit_parent_scale = false;
                break;
            }
        }
        
        curr_node = node;
    }
    
    
    // Apply transformations - using shared function
    if (key_level == 4) {
        handleTransformAdjustment(key, mods, curr_mode, axis, curr_node);
    }
    
    level = key_level;
}
