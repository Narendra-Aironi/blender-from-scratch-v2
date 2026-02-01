#pragma once

#include "utils.hpp"
#include "gl_framework.hpp"
#include "hierarchical_model.hpp"
#include "kui_utils.hpp"
#include <fstream>
#include <sstream>

extern bool joint_manip_mode;
extern Camera scene_camera;
extern std::string current_model_filename;

const int FPS = 30;
enum Type {
    INT,
    FLOAT,
    VEC3,
    VEC4,
    MAT3,
    MAT4,
    QUAT,
    BEZIER,
    BEZIER_QUAT
};

// Helper to collect all joints in hierarchy
inline void collectJoints(model_t* node, std::vector<joint_t*>& joints) {
    if (node->joint) joints.push_back(node->joint);
    for (auto* child : node->children) collectJoints(child, joints);
}

// Helper to collect all nodes with joints in hierarchy
inline void collectJointNodes(model_t* node, std::vector<model_t*>& nodes) {
    if (node->joint) nodes.push_back(node);
    for (auto* child : node->children) collectJointNodes(child, nodes);
}

// Helper to recursively set visibility for a node and all its children
inline void setVisibilityRecursive(model_t* node, bool visible) {
    if (!node) return;
    node->visible = visible;
    for (auto* child : node->children) {
        setVisibilityRecursive(child, visible);
    }
}

// Dynamically build the types list based on current scene
inline std::vector<Type> getParamTypes() {
    extern std::vector<Light> scene_lights;
    extern model_t model_root;
    
    std::vector<Type> types;
    
    // Time step
    types.push_back(Type::INT);
    
    // Camera position and orientation
    types.push_back(Type::BEZIER);
    types.push_back(Type::BEZIER_QUAT);
    
    // For all scene_lights
    for (int i = 0; i < scene_lights.size(); i++) {
        types.push_back(Type::INT);     // light id
        types.push_back(Type::VEC3);    // light position
        types.push_back(Type::VEC4);    // light color
        types.push_back(Type::FLOAT);   // light intensity
    }
    
    // For shapes in root (only direct children)
    for (auto* child : model_root.children) {
        if (!child->shape) continue;
        types.push_back(Type::INT);         // object state
        types.push_back(Type::INT);         // object id
        types.push_back(Type::VEC3);        // object trans
        types.push_back(Type::QUAT);        // object rot
        types.push_back(Type::VEC3);        // object scale
    }
    
    // Helper function to collect all joints
    std::vector<joint_t*> all_joints;
    collectJoints(&model_root, all_joints);
    
    // DEBUG: Print joint types generation order
    static bool debug_printed = false;
    if (!debug_printed) {
        std::cout << "\nDEBUG: Expecting joints in this order for loading:\n";
        for (int i = 0; i < all_joints.size(); i++) {
            std::cout << "  Joint " << i << ": has_2dof=" << all_joints[i]->has_2dof << "\n";
        }
        debug_printed = true;
    }
    
    // For all joints
    for (auto* joint : all_joints) {
        types.push_back(Type::INT);   // joint id
        types.push_back(Type::FLOAT); // joint angle1
        if (joint->has_2dof) {
            types.push_back(Type::FLOAT); // joint angle2
        }
    }
    
    return types;
}

void applyJointRotation(model_t* node) {
    if (!node || !node->joint) return;
    
    glm::mat4 rot1 = glm::rotate(glm::mat4(1.0f), node->joint->angle1, node->joint->axis1);
    glm::mat4 j_rot = rot1;
    
    if (node->joint->has_2dof) {
        glm::vec3 axis2_rot = glm::vec3(rot1 * glm::vec4(node->joint->axis2, 0.0f));
        j_rot = glm::rotate(rot1, node->joint->angle2, axis2_rot);
    }
    
    glm::vec3 joint_world = glm::vec3(node->joint->original_trans * 
        node->joint->original_rot * glm::vec4(node->joint->position, 1.0f));
    glm::vec3 orig_pos = glm::vec3(node->joint->original_trans[3]);
    glm::vec3 offset = glm::vec3(j_rot * glm::vec4(orig_pos - joint_world, 0.0f));
    
    node->trans = glm::translate(glm::mat4(1.0f), joint_world + offset);
    node->rot = j_rot * node->joint->original_rot;
}

void handleJointMode(int key, int mods, model_t* root, model_t*& curr_node, model_t*& saved_curr_node) {
    if (key == GLFW_KEY_J) {
        (*root).print_joints();
        int jid = getUserInput<int>("Enter joint ID (or -1 to cancel): ");
        if (jid == -1) {
            // User wants to exit joint manipulation
            if (joint_manip_mode) {
                joint_manip_mode = false;
                if (saved_curr_node) curr_node = saved_curr_node;
                saved_curr_node = nullptr;
                std::cout << "Exited joint manipulation\n";
            }
            return;
        }
        
        model_t* jnode = (*root).find_joint(jid);
        if (jnode && jnode->joint) {
            if (!joint_manip_mode) {
                joint_manip_mode = true;
                saved_curr_node = curr_node;
            }
            // DO NOT modify original_trans/original_rot here!
            // They must remain at their initial values from the model file
            // so that saved joint angles are relative to the same base configuration
            // when loading the animation later.
            
            curr_node = jnode;
            std::cout << "Rotating joint '" << jnode->joint->name << "' (angle1=" << jnode->joint->angle1 
                     << ", angle2=" << jnode->joint->angle2 << ") - +/- for axis1"
                     << (jnode->joint->has_2dof ? ", Shift++/- for axis2" : "")
                     << ", J to select another joint\n";
        } else {
            std::cout << "Joint not found\n";
        }
        return;
    }
    
    if (joint_manip_mode && curr_node->joint && (key == GLFW_KEY_EQUAL || key == GLFW_KEY_MINUS)) {
        float delta = glm::radians((key == GLFW_KEY_EQUAL ? 5.0f : -5.0f));
        if (mods & GLFW_MOD_SHIFT && curr_node->joint->has_2dof) {
            curr_node->joint->angle2 += delta;
        } else {
            curr_node->joint->angle1 += delta;
        }
        applyJointRotation(curr_node);
    }
}

// Returns a list of setter functions that bind State parameters to actual scene objects
inline std::vector<ParamSetter> getParamSetters() {
    extern std::vector<Light> scene_lights;
    extern model_t model_root;
    extern Camera scene_camera;
    
    std::vector<ParamSetter> setters;
    
    // Time step (do nothing)
    setters.push_back([](const Param& p) {});
    
    // Camera position (store temporarily)
    static glm::vec3 temp_position;
    setters.push_back([](const Param& p) {
        temp_position = std::get<glm::vec3>(p);
    });
    
    // Camera orientation (apply with position)
    setters.push_back([](const Param& p) {
        glm::quat orientation = std::get<glm::quat>(p);
        scene_camera.setFromPositionAndOrientation(temp_position, orientation);
    });
    
    // For all scene_lights
    for (int i = 0; i < scene_lights.size(); i++) {
        // Light ID (do nothing)
        setters.push_back([i](const Param& p) {});
        
        // Light position
        setters.push_back([i](const Param& p) {
            glm::vec3 pos = std::get<glm::vec3>(p);
            scene_lights[i].position = glm::vec4(pos, scene_lights[i].position.w);
        });
        
        // Light color
        setters.push_back([i](const Param& p) {
            scene_lights[i].color = std::get<glm::vec4>(p);
        });
        
        // Light intensity
        setters.push_back([i](const Param& p) {
            scene_lights[i].intensity = std::get<float>(p);
        });
    }
    
    // For shapes in root (only direct children)
    for (auto* child : model_root.children) {
        if (!child->shape) continue;
        
        // Object state (visible or not) - recursively set for children too
        setters.push_back([child](const Param& p) {
            bool visible = (std::get<int>(p) != 0);
            setVisibilityRecursive(child, visible);
        });
        
        // Object ID (do nothing)
        setters.push_back([child](const Param& p) {});
        
        // Object translation
        setters.push_back([child](const Param& p) {
            glm::vec3 translation = std::get<glm::vec3>(p);
            child->trans = glm::translate(glm::mat4(1.0f), translation);
        });
        
        // Object rotation (quaternion)
        setters.push_back([child](const Param& p) {
            glm::quat rotation = std::get<glm::quat>(p);
            child->rot = glm::mat4_cast(rotation);
        });
        
        // Object scale
        setters.push_back([child](const Param& p) {
            glm::vec3 scale_vec = std::get<glm::vec3>(p);
            child->scale = glm::scale(glm::mat4(1.0f), scale_vec);
        });
    }
    
    // Helper function to collect all joints in hierarchy
    std::vector<joint_t*> all_joints;
    collectJoints(&model_root, all_joints);
    
    // For all joints in the entire hierarchy
    for (auto* joint : all_joints) {
        // Joint ID (do nothing)
        setters.push_back([](const Param& p) {});
        
        // Joint angle1
        setters.push_back([joint](const Param& p) {
            joint->angle1 = std::get<float>(p);
        });
        
        // Joint angle2 (only if has_2dof)
        if (joint->has_2dof) {
            setters.push_back([joint](const Param& p) {
                joint->angle2 = std::get<float>(p);
            });
        }
    }
    
    return setters;
}

void camTrajectoryModelling(std::string filename, int key, int mods, bool& animation_loaded) {
    static std::vector<std::pair<glm::vec3, glm::quat>> control_points;

    if (key == GLFW_KEY_C && (mods & GLFW_MOD_SHIFT)) {
        // Read the last timestep from the file
        int last_time_step = -FPS;
        std::ifstream check_file(filename);
        std::string line;
        while (std::getline(check_file, line)) std::stringstream(line) >> last_time_step;
        check_file.close();
        
        std::ofstream outfile(filename, std::ios::app);
        if (outfile.is_open()) {
            int time_step = last_time_step + FPS;
            for (auto& cp : control_points) {
                outfile << time_step << " " << cp.first.x << " " << cp.first.y << " " << cp.first.z << " "
                        << cp.second.w << " " << cp.second.x << " " << cp.second.y << " " << cp.second.z << "\n";
                time_step += FPS;
            }
            outfile.close();
            std::cout << "Saved " << control_points.size() << " control points to " << filename << std::endl;
            animation_loaded = false;  // Force reload on next spacebar press
            control_points.clear();
        }
    } else if (key == GLFW_KEY_C) {
        glm::vec3 position = scene_camera.getPosition();
        glm::quat orientation = glm::conjugate(glm::quat_cast(scene_camera.getViewMatrix()));
        control_points.push_back({position, orientation});
        std::cout << "Saved control point\n";
    }
}

std::vector<State> getStates(std::string filename, std::vector<Type>& types) {
    std::vector<State> states;
    std::ifstream infile(filename);
    std::string line;
    State prev_state;
    
    while (std::getline(infile, line)) {
        State state;
        std::stringstream ss(line);
        
        // Read as many parameters as exist in the file
        for (int i = 0; i < types.size(); i++) {
            bool success = false;
            if (types[i] == Type::INT) {
                int temp; 
                if (ss >> temp) {state.push_back(temp); success = true;}
            } else if (types[i] == Type::FLOAT) {
                float temp; 
                if (ss >> temp) {state.push_back(temp); success = true;}
            } else if (types[i] == Type::VEC3) {
                glm::vec3 temp; 
                if (ss >> temp.x >> temp.y >> temp.z) {state.push_back(temp); success = true;}
            } else if (types[i] == Type::VEC4) {
                glm::vec4 temp; 
                if (ss >> temp.x >> temp.y >> temp.z >> temp.w) {state.push_back(temp); success = true;}
            } else if (types[i] == Type::QUAT) {
                glm::quat temp; 
                if (ss >> temp.w >> temp.x >> temp.y >> temp.z) {state.push_back(temp); success = true;}
            } else if (types[i] == Type::MAT3) {
                glm::mat3 temp;
                bool read_ok = true;
                for (int r = 0; r < 3 && read_ok; r++)
                    for (int c = 0; c < 3 && read_ok; c++)
                        if (!(ss >> temp[c][r])) read_ok = false;
                if (read_ok) {state.push_back(temp); success = true;}
            } else if (types[i] == Type::MAT4) {
                glm::mat4 temp;
                bool read_ok = true;
                for (int r = 0; r < 4 && read_ok; r++)
                    for (int c = 0; c < 4 && read_ok; c++)
                        if (!(ss >> temp[c][r])) read_ok = false;
                if (read_ok) {state.push_back(temp); success = true;}
            } else if (types[i] == Type::BEZIER) {
                glm::vec3 temp; 
                if (ss >> temp.x >> temp.y >> temp.z) {state.push_back(temp); success = true;}
            } else if (types[i] == Type::BEZIER_QUAT) {
                glm::quat temp; 
                if (ss >> temp.w >> temp.x >> temp.y >> temp.z) {state.push_back(temp); success = true;}
            }
            
            // If reading failed, stop reading this line (data doesn't exist)
            if (!success) {
                break;
            }
        }
        
        states.push_back(state);
        prev_state = state;
    }
    infile.close();
    return states;
}

template<typename T>
std::vector<std::vector<T>> bezierInterpolate(std::vector<State>& states, std::vector<Type>& types, Type target_type) {
    std::vector<int> idx;
    for (int i = 0; i < types.size(); i++) if (types[i] == target_type) idx.push_back(i);
    std::vector<std::vector<T>> control_points_arr(idx.size());

    for (State& state : states) {
        for (int arr_idx = 0; arr_idx < idx.size(); arr_idx++) {
            int param_idx = idx[arr_idx];
            // Only add control point if the parameter exists in this state
            if (param_idx < state.size()) {
                control_points_arr[arr_idx].push_back(std::get<T>(state[param_idx]));
            }
        }
    }

    std::vector<std::vector<T>> interpolated_points_arr;
    for (auto& control_points : control_points_arr) {
        std::vector<T> interpolated_points;
        int n = control_points.size();
        
        // Skip if we don't have enough control points
        if (n < 2) {
            interpolated_points_arr.push_back(interpolated_points);
            continue;
        }
        
        for (int i = 0; i < FPS * (n - 1); i++) {
            float t = float(i) / (FPS * (n - 1));
            std::vector<T> point = control_points;
            for (int j = 0; j < n-1; j++) {
                for (int k = 0; k < n-j-1; k++) {
                    if constexpr (std::is_same_v<T, glm::quat>) {
                        point[k] = glm::slerp(point[k], point[k+1], t);
                    } else {
                        point[k] = glm::mix(point[k], point[k+1], t);
                    }
                }
            }
            interpolated_points.push_back(point[0]);
        }
        interpolated_points_arr.push_back(interpolated_points);
    }
    return interpolated_points_arr;
}

std::vector<State> interpolate(std::vector<State>& states, std::vector<Type>& types) {
    std::vector<State> interpolatedStates;

    std::vector<int> bezier_idx;
    for (int i = 0; i < types.size(); i++) if (types[i] == BEZIER) bezier_idx.push_back(i);
    auto bezier_interpolated_points_arr = bezierInterpolate<glm::vec3>(states, types, Type::BEZIER);
    
    std::vector<int> bezier_quat_idx;
    for (int i = 0; i < types.size(); i++) if (types[i] == BEZIER_QUAT) bezier_quat_idx.push_back(i);
    auto bezier_quat_interpolated_arr = bezierInterpolate<glm::quat>(states, types, Type::BEZIER_QUAT);

    State  prev_state = states[0];
    for (int i = 1; i < states.size(); i++) {
        State& curr_state = states[i];
        for (int j = 0; j < FPS; j++) {
            State interpolatedState;
            float t = float(j) / FPS;
            
            // Only interpolate parameters that exist in the states
            int max_params = std::min(curr_state.size(), prev_state.size());
            for (int k = 0; k < max_params; k++) {
                if (types[k] == Type::INT) {
                    interpolatedState.push_back(prev_state[k]);
                } else if (types[k] == Type::FLOAT) {
                    float prev_val = std::get<float>(prev_state[k]);
                    float curr_val = std::get<float>(curr_state[k]);
                    interpolatedState.push_back(glm::mix(prev_val, curr_val, t));
                } else if (types[k] == Type::VEC3) {
                    glm::vec3 prev_vec = std::get<glm::vec3>(prev_state[k]);
                    glm::vec3 curr_vec = std::get<glm::vec3>(curr_state[k]);
                    interpolatedState.push_back(glm::mix(prev_vec, curr_vec, t));
                } else if (types[k] == Type::VEC4) {
                    glm::vec4 prev_vec = std::get<glm::vec4>(prev_state[k]);
                    glm::vec4 curr_vec = std::get<glm::vec4>(curr_state[k]);
                    interpolatedState.push_back(glm::mix(prev_vec, curr_vec, t));
                } else if (types[k] == Type::QUAT) {
                    glm::quat prev_quat = std::get<glm::quat>(prev_state[k]);
                    glm::quat curr_quat = std::get<glm::quat>(curr_state[k]);
                    interpolatedState.push_back(glm::slerp(prev_quat, curr_quat, t));
                } else if (types[k] == Type::BEZIER) {
                    int tru_idx = -1;
                    for (int b = 0; b < bezier_idx.size(); b++) if (bezier_idx[b] == k) tru_idx = b;
                    if (tru_idx >= 0 && tru_idx < bezier_interpolated_points_arr.size() && 
                        j + FPS * (i - 1) < bezier_interpolated_points_arr[tru_idx].size()) {
                        interpolatedState.push_back(bezier_interpolated_points_arr[tru_idx][j + FPS * (i - 1)]);
                    } else {
                        // Fallback to linear interpolation
                        glm::vec3 prev_vec = std::get<glm::vec3>(prev_state[k]);
                        glm::vec3 curr_vec = std::get<glm::vec3>(curr_state[k]);
                        interpolatedState.push_back(glm::mix(prev_vec, curr_vec, t));
                    }
                } else if (types[k] == Type::BEZIER_QUAT) {
                    int tru_idx = -1;
                    for (int b = 0; b < bezier_quat_idx.size(); b++) if (bezier_quat_idx[b] == k) tru_idx = b;
                    if (tru_idx >= 0 && tru_idx < bezier_quat_interpolated_arr.size() && 
                        j + FPS * (i - 1) < bezier_quat_interpolated_arr[tru_idx].size()) {
                        interpolatedState.push_back(bezier_quat_interpolated_arr[tru_idx][j + FPS * (i - 1)]);
                    } else {
                        // Fallback to slerp
                        glm::quat prev_quat = std::get<glm::quat>(prev_state[k]);
                        glm::quat curr_quat = std::get<glm::quat>(curr_state[k]);
                        interpolatedState.push_back(glm::slerp(prev_quat, curr_quat, t));
                    }
                }
            }
            interpolatedStates.push_back(interpolatedState);
        } 
        prev_state = curr_state;
    }
    return interpolatedStates;
}

void setState(State& state) {
    extern model_t model_root;
    auto setters = getParamSetters();
    
    // Only apply parameters that exist in the state
    // This allows camera-only keyframes to work without requiring all parameters
    int params_to_apply = std::min(state.size(), setters.size());
    
    for (int i = 0; i < params_to_apply; i++) {
        Param& param = state[i];
        try {
            setters[i](param);
        } catch (const std::bad_variant_access& e) {
            std::cerr << "ERROR at parameter " << i << ": " << e.what() << "\n";
        }
    }
    
    // DEBUG: Removed verbose per-frame output - see S key save handler for joint order verification

    // Apply joint rotations after setting all joint angles
    std::vector<model_t*> joint_nodes;
    collectJointNodes(&model_root, joint_nodes);
    for (auto* node : joint_nodes) {
        applyJointRotation(node);
    }
}

// Global trajectory states for rendering
inline std::vector<State> g_interpolated_trajectory_states;

void handleInspectionMode(GLFWwindow* window, int key, int mods,
                         model_t* root, model_t*& curr_node, model_t*& saved_curr_node) {
    // Static variables for object manipulation
    static glm::vec3 obj_axis = glm::vec3(1, 0, 0);
    static int obj_mode = TRANSLATION;  // Default to translation mode
    
    std::string base_name = current_model_filename.empty() ? "default" : current_model_filename;
    std::string filename = "animation/" + base_name + ".key";

    // Load and interpolate states once (static so it persists between calls)
    static std::vector<State> interpolatedStates;
    static int curr_frame = 0;
    static bool animation_loaded = false;

    // Joint Manipulation: J to rotate a joint
    handleJointMode(key, mods,root, curr_node, saved_curr_node);
    camTrajectoryModelling(filename, key, mods, animation_loaded);
    
    // Object manipulation: O to select, T/R/G for mode, X/Y/Z for axis, +/- to adjust
    // Only allow object manipulation when NOT in joint manipulation mode
    if (!joint_manip_mode) {
        if (key == GLFW_KEY_O) {
            // Show only direct children of root for inspection mode
            handleObjectSelection(root, curr_node, true);
        }
        // Set transformation mode (R/T/G)
        else if (handleModeSelection(key, obj_mode)) {
            // Mode was set
        }
        // Set transformation axis (X/Y/Z)
        else if (handleAxisSelection(key, obj_axis)) {
            // Axis was set
        }
        // Apply transformation (+/- keys)
        else if (handleTransformAdjustment(key, mods, obj_mode, obj_axis, curr_node)) {
            // Transformation was applied
        }
    }
    
    // Toggle object visibility with D key
    if (key == GLFW_KEY_D) {
        std::cout << "\n=== Objects (Direct Children of Root) ===\n";
        std::vector<model_t*> objects;
        for (auto* child : root->children) {
            if (child->shape) {
                objects.push_back(child);
                std::cout << "  ID: " << child->shape->id() 
                         << ", Name: " << child->shape->name
                         << ", Status: " << (child->visible ? "Visible" : "Hidden") << "\n";
            }
        }
        
        if (objects.empty()) {
            std::cout << "No objects to toggle.\n";
            return;
        }
        
        int obj_id = getUserInput<int>("Enter object ID to toggle visibility (or -1 to cancel): ");
        if (obj_id == -1) {
            std::cout << "Cancelled.\n";
            return;
        }
        
        model_t* obj_node = root->find(obj_id);
        if (obj_node && obj_node->shape) {
            // Check if it's a direct child of root
            bool is_direct_child = false;
            for (auto* child : root->children) {
                if (child == obj_node) {
                    is_direct_child = true;
                    break;
                }
            }
            
            if (is_direct_child) {
                bool new_visibility = !obj_node->visible;
                setVisibilityRecursive(obj_node, new_visibility);
                std::cout << "Object '" << obj_node->shape->name << "' and its children are now " 
                         << (new_visibility ? "visible" : "hidden") << "\n";
            } else {
                std::cout << "Object is not a direct child of root. Only direct children can be toggled.\n";
            }
        } else {
            std::cout << "Object not found.\n";
        }
    }
    
    // Edit scene lights with I key
    if (key == GLFW_KEY_H) {
        extern std::vector<Light> scene_lights;
        
        std::cout << "\n=== Scene Lights ===\n";
        for (int i = 0; i < scene_lights.size(); i++) {
            glm::vec3 pos = glm::vec3(scene_lights[i].position);
            std::cout << "  ID: " << i 
                     << ", Position: (" << pos.x << ", " << pos.y << ", " << pos.z << ")"
                     << ", Color: (" << scene_lights[i].color.r << ", " << scene_lights[i].color.g 
                     << ", " << scene_lights[i].color.b << ", " << scene_lights[i].color.a << ")"
                     << ", Intensity: " << scene_lights[i].intensity << "\n";
        }
        
        if (scene_lights.empty()) {
            std::cout << "No lights in the scene.\n";
            return;
        }
        
        int light_id = getUserInput<int>("Enter light ID to edit (or -1 to cancel): ");
        if (light_id == -1) {
            std::cout << "Cancelled.\n";
            return;
        }
        
        if (light_id < 0 || light_id >= scene_lights.size()) {
            std::cout << "Invalid light ID.\n";
            return;
        }
        
        Light& light = scene_lights[light_id];
        
        // Edit position
        std::cout << "Current position: (" << light.position.x << ", " << light.position.y << ", " << light.position.z << ")\n";
        std::cout << "Enter new position (x y z) or press Enter to keep current: ";
        std::string pos_input;
        std::getline(std::cin, pos_input);
        if (!pos_input.empty()) {
            std::stringstream ss(pos_input);
            float x, y, z;
            if (ss >> x >> y >> z) {
                light.position = glm::vec4(x, y, z, light.position.w);
                std::cout << "Position updated.\n";
            } else {
                std::cout << "Invalid input, position unchanged.\n";
            }
        } else {
            std::cout << "Position unchanged.\n";
        }
        
        // Edit color
        std::cout << "Current color: (" << light.color.r << ", " << light.color.g << ", " << light.color.b << ", " << light.color.a << ")\n";
        std::cout << "Enter new color (r g b a) or press Enter to keep current: ";
        std::string color_input;
        std::getline(std::cin, color_input);
        if (!color_input.empty()) {
            std::stringstream ss(color_input);
            float r, g, b, a;
            if (ss >> r >> g >> b >> a) {
                light.color = glm::vec4(r, g, b, a);
                std::cout << "Color updated.\n";
            } else {
                std::cout << "Invalid input, color unchanged.\n";
            }
        } else {
            std::cout << "Color unchanged.\n";
        }
        
        // Edit intensity
        std::cout << "Current intensity: " << light.intensity << "\n";
        std::cout << "Enter new intensity or press Enter to keep current: ";
        std::string intensity_input;
        std::getline(std::cin, intensity_input);
        if (!intensity_input.empty()) {
            std::stringstream ss(intensity_input);
            float intensity;
            if (ss >> intensity) {
                light.intensity = intensity;
                std::cout << "Intensity updated.\n";
            } else {
                std::cout << "Invalid input, intensity unchanged.\n";
            }
        } else {
            std::cout << "Intensity unchanged.\n";
        }
        
        std::cout << "Light " << light_id << " updated successfully.\n";
    }
    
    // Toggle trajectory visualization with T key
    if (key == GLFW_KEY_V) {
        extern bool show_trajectory;
        extern std::vector<cylinder_t*> g_trajectory_cylinders;
        
        show_trajectory = !show_trajectory;
        
        if (show_trajectory) {
            // Load animation if not loaded
            if (!animation_loaded) {
                std::vector<Type> types = getParamTypes();
                auto states = getStates(filename, types);
                interpolatedStates = interpolate(states, types);
                animation_loaded = true;
            }
            
            // Store states globally for rendering
            g_interpolated_trajectory_states = interpolatedStates;
            
            // Create cylinders for trajectory
            for (const auto& state : interpolatedStates) {
                if (state.size() >= 3) {
                    cylinder_t* cyl = new cylinder_t(0.02f, 0.5f, 1, glm::vec4(0, 0, 1, 1));
                    g_trajectory_cylinders.push_back(cyl);
                }
            }
            std::cout << "Trajectory visualization enabled (" << g_trajectory_cylinders.size() << " points)\n";
        } else {
            // Delete cylinders
            for (auto* cyl : g_trajectory_cylinders) delete cyl;
            g_trajectory_cylinders.clear();
            g_interpolated_trajectory_states.clear();
            std::cout << "Trajectory visualization disabled\n";
        }
    }
    
    // Navigate through frames with SPACE/TAB and SHIFT+SPACE/TAB, CTRL+SPACE for fast forward (only works with scene_camera)
    if ((key == GLFW_KEY_SPACE || key == GLFW_KEY_TAB) && use_scene_camera) {
        // Load animation on first SPACE/TAB press
        if (!animation_loaded) {
            std::vector<Type> types = getParamTypes();
            auto states = getStates(filename, types);
            interpolatedStates = interpolate(states, types);
            curr_frame = 0;
            animation_loaded = true;
            std::cout << "Loaded " << interpolatedStates.size() << " interpolated frames from " << filename << "\n";
        }
        
        bool backward = (mods & GLFW_MOD_SHIFT);
        int speed = (mods & GLFW_MOD_CONTROL) ? (FPS / 6) : (FPS / 30);  // FPS/30 for normal (1 at 30fps, 2 at 60fps), FPS/6 for fast mode
        if (!interpolatedStates.empty()) {
            if (backward && curr_frame > 0) {
                curr_frame -= speed;
                if (curr_frame < 0) curr_frame = 0;
            } else if (!backward && curr_frame < static_cast<int>(interpolatedStates.size()) - 1) {
                curr_frame += speed;
                if (curr_frame >= static_cast<int>(interpolatedStates.size())) curr_frame = interpolatedStates.size() - 1;
            }
            setState(interpolatedStates[curr_frame]);
            std::cout << "Frame " << curr_frame << " / " << interpolatedStates.size() << "\n";
        }
    }

    // Save current NON-CAMERA parameters to first incomplete keyframe with S key
    if (key == GLFW_KEY_S) {
        // Read all lines first
        std::vector<std::string> lines;
        std::ifstream infile(filename);
        if (infile.is_open()) {
            std::string line;
            while (std::getline(infile, line)) {
                lines.push_back(line);
            }
            infile.close();
        }
        
        if (lines.empty()) {
            std::cout << "No keyframes found. Please create camera trajectory first with C/Shift+C.\n";
            return;
        }
        
        // Find first line that has only camera parameters (8 values: 1 timestep + 3 pos + 4 quat)
        int target_line = -1;
        for (int i = 0; i < lines.size(); i++) {
            std::stringstream ss(lines[i]);
            int count = 0;
            std::string token;
            while (ss >> token) count++;
            
            if (count == 8) {  // Only has camera data
                target_line = i;
                break;
            }
        }
        
        if (target_line == -1) {
            std::cout << "No incomplete keyframes found. All keyframes already have full parameters.\n";
            return;
        }
        
        // Extract non-camera parameters from current scene state
        extern std::vector<Light> scene_lights;
        extern model_t model_root;
        
        std::stringstream params;
        
        // For all scene_lights
        for (int i = 0; i < scene_lights.size(); i++) {
            params << " " << i; // light id
            params << " " << glm::vec3(scene_lights[i].position).x << " " 
                   << glm::vec3(scene_lights[i].position).y << " " 
                   << glm::vec3(scene_lights[i].position).z;
            params << " " << scene_lights[i].color.x << " " << scene_lights[i].color.y << " " 
                   << scene_lights[i].color.z << " " << scene_lights[i].color.w;
            params << " " << scene_lights[i].intensity;
        }
        
        // For shapes in root
        for (auto* child : model_root.children) {
            if (!child->shape) continue;
            params << " " << (child->visible ? 1 : 0); // object state (visible=1, hidden=0)
            params << " " << child->shape->id();
            
            glm::vec3 translation(child->trans[3]);
            params << " " << translation.x << " " << translation.y << " " << translation.z;
            
            glm::quat rotation = glm::quat_cast(child->rot);
            params << " " << rotation.w << " " << rotation.x << " " << rotation.y << " " << rotation.z;
            
            glm::vec3 scale(child->scale[0][0], child->scale[1][1], child->scale[2][2]);
            params << " " << scale.x << " " << scale.y << " " << scale.z;
        }
        
    // For all joints
    std::vector<joint_t*> all_joints;
    collectJoints(&model_root, all_joints);
    
    // DEBUG: Print joint collection order
    std::cout << "\nDEBUG: Saving joints in this order:\n";
    for (int i = 0; i < all_joints.size(); i++) {
        std::cout << "  Joint " << i << ": name='" << all_joints[i]->name << "' has_2dof=" << all_joints[i]->has_2dof 
                  << " angle1=" << all_joints[i]->angle1 
                  << " angle2=" << all_joints[i]->angle2 << "\n";
    }
    
    int joint_id = 0;
    for (auto* joint : all_joints) {
        params << " " << joint_id++;
        params << " " << joint->angle1;
        if (joint->has_2dof) {
            params << " " << joint->angle2;
        }
    }        // Append parameters to the target line
        lines[target_line] += params.str();
        
        // Write back all lines
        std::ofstream outfile(filename);
        if (outfile.is_open()) {
            for (const auto& line : lines) {
                outfile << line << "\n";
            }
            outfile.close();
            animation_loaded = false;  // Force reload
            std::cout << "Added scene parameters to keyframe " << target_line << "\n";
        }
    }

    if (key == GLFW_KEY_L) {
        std::string filename = getUserInput<std::string>("Enter filename to load model (e.g., model.mod): ");
        if (!filename.empty()) {
            if (filename.find(".mod") == std::string::npos) filename += ".mod";
            loadModel(filename, root);
            curr_node = root;
            // Reset animation state since we loaded a new model
            animation_loaded = false;
            interpolatedStates.clear();
            curr_frame = 0;
            std::cout << "Model loaded from " << filename << std::endl;
        } else {
            std::cout << "Load cancelled - no filename provided." << std::endl;
        }
    }
}

