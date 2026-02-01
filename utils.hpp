#pragma once

#include "glm/vec3.hpp"
#include "glm/vec4.hpp"
#include "glm/mat4x4.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/quaternion.hpp"
#include "glm/gtx/quaternion.hpp"
#include <cmath>
#include <vector>
#include <variant>
#include <functional>

// Forward declarations
class Light;
class model_t;
struct joint_t;

class Camera {
public:
    glm::vec3 position;
    glm::vec3 target;
    glm::vec3 up;
    
    Camera(glm::vec3 target = glm::vec3(0.0f), float distance = 12.0f)
        : target(target), 
          position(target + glm::vec3(0.0f, 0.0f, distance)),
          up(0.0f, 1.0f, 0.0f) {}
    
    glm::vec3 getPosition() const {
        return position;
    }
    
    glm::mat4 getViewMatrix() const {
        return glm::lookAt(position, target, up);
    }
    
    void setFromPositionAndOrientation(const glm::vec3& pos, const glm::quat& orientation) {
        extern float orbit_distance;
        extern float orbit_yaw, orbit_pitch;
        
        position = pos;
        
        // Always keep up vector as world up for consistent orbiting
        up = glm::vec3(0.0f, 1.0f, 0.0f);
        
        glm::mat3 rotation_matrix = glm::mat3_cast(orientation);
        glm::vec3 forward = -rotation_matrix[2];  // -Z axis
        
        // Use current orbit distance to maintain zoom level
        target = position + forward * orbit_distance;
        
        // Update orbit angles to match the new orientation
        // forward = (cos(pitch)*sin(yaw), -sin(pitch), -cos(pitch)*cos(yaw))
        orbit_pitch = -asin(forward.y);
        orbit_yaw = atan2(forward.x, -forward.z);
    }
};

// Type aliases for keyframe interpolation system
using Param = std::variant<int, float, glm::vec3, glm::vec4, glm::quat, glm::mat3, glm::mat4>;
using State = std::vector<Param>;

// Setter function type that applies a Param value to the actual scene parameter
using ParamSetter = std::function<void(const Param&)>;

// External references
extern Camera scene_camera;

// Declaration only - defined in inspection_kui.hpp where Light and model_t are complete types
std::vector<ParamSetter> getParamSetters();

class Light {
public:
    glm::vec4 position;  // w=0 for directional, w=1 for point light
    glm::vec4 color;
    float intensity;
    
    Light(glm::vec4 pos, float intensity, glm::vec4 col)
        : position(pos),
          color(col),
          intensity(intensity) {}
};
