#pragma once

#include "shape.hpp"
#include <stack>
#include <algorithm>
#include <iostream>

inline glm::mat4 removeScale(const glm::mat4& transform) {
    glm::mat4 result = transform;
    glm::vec3 scale(glm::length(glm::vec3(transform[0])), glm::length(glm::vec3(transform[1])), glm::length(glm::vec3(transform[2])));
    if (scale.x > 0.001f) result[0] /= scale.x;
    if (scale.y > 0.001f) result[1] /= scale.y;
    if (scale.z > 0.001f) result[2] /= scale.z;
    return result;
}

struct joint_t {
    std::string name;
    glm::vec3 position;
    glm::vec3 axis1;
    glm::vec3 axis2;
    bool has_2dof;
    float angle1 = 0.0f;
    float angle2 = 0.0f;
    glm::mat4 original_trans;
    glm::mat4 original_rot;
    
    joint_t() : name{"Joint"}, position{0.0f}, axis1{1, 0, 0}, axis2{0, 1, 0}, 
        has_2dof{false}, original_trans{glm::mat4(1.0f)}, original_rot{glm::mat4(1.0f)} {}
};

class model_t {
public:
    shape_t* shape;
    std::vector<model_t*> children;
    model_t* parent;
    glm::mat4 trans, rot, scale;
    bool inherit_parent_scale;
    joint_t* joint;
    bool visible;
    
    model_t(shape_t* shape, model_t* parent) : shape{shape}, parent{parent}, 
        trans{glm::mat4(1.0f)}, rot{glm::mat4(1.0f)}, scale{glm::mat4(1.0f)}, 
        inherit_parent_scale{true}, joint{nullptr}, visible{true} {
        if (parent) parent->add_child(this);
    }
    model_t(shape_t* shape) : model_t(shape, nullptr) {}
    model_t() : model_t(nullptr, nullptr) {}

    ~model_t() {
        if (parent) {
            auto it = std::find(parent->children.begin(), parent->children.end(), this);
            if (it != parent->children.end()) parent->children.erase(it);
        }
        delete shape;
        delete joint;
    }

    void add_child(model_t* child) {children.push_back(child);}
    
    // Recursively find the pointer to the shape with given id
    model_t* find(int id) {
        if (shape && shape->id() == id) return this;
        for (auto& child : children) {
            model_t* found = child->find(id);
            if (found) return found;
        }
        return nullptr;
    }
    
    void print_tree(int depth = 0) const {
        std::string indent(depth * 2, ' ');
        if (shape) {
            glm::vec4 c = shape->colors[0];
            std::cout << indent << "ID: " << shape->id() << ", Name: " << shape->name
                     << ", Type: " << shape->shapetype << ", Color: (" << c.r << ", " << c.g << ", " << c.b << ", " << c.a << ")";
            if (joint) std::cout << " [Has Joint: " << joint->name << "]";
            std::cout << "\n";
        } else std::cout << indent << "Root Node\n";
        
        for (const auto& child : children) child->print_tree(depth + 1);
    }
    
    void print_joints(int joint_id = 0) const {
        print_joints_impl(0);
    }
    
    int print_joints_impl(int joint_id) const {
        int current_id = joint_id;
        if (joint) {
            std::cout << "  Joint ID: " << current_id << ", Name: " << joint->name
                     << ", DOF: " << (joint->has_2dof ? 2 : 1) 
                     << ", Angles: (" << joint->angle1 << ", " << joint->angle2 << ")\n";
            current_id++;
        }
        for (const auto& child : children) {
            current_id = child->print_joints_impl(current_id);
        }
        return current_id;
    }
    
    model_t* find_joint(int jid) {
        return find_joint_impl(jid, 0).first;
    }
    
private:
    std::pair<model_t*, int> find_joint_impl(int target_id, int current_id) {
        if (joint) {
            if (current_id == target_id) return {this, current_id + 1};
            current_id++;
        }
        for (auto& child : children) {
            auto result = child->find_joint_impl(target_id, current_id);
            if (result.first) return result;
            current_id = result.second;
        }
        return {nullptr, current_id};
    }
public:
};
