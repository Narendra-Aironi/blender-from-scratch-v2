#pragma once

#include <vector>
#include <stack>
#include <GL/glew.h>
#include "utils.hpp"
#include "gl_framework.hpp"
#include "shader_util.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "shape.hpp"
#include "hierarchical_model.hpp"
#include "skybox.hpp"

inline float width = 1280.0f, height = 720.0f;
inline Camera scene_camera;
inline Camera editing_camera;
inline bool use_scene_camera = true;  // true = scene_camera, false = editing_camera
inline bool wireframe_mode = false;
inline bool lights_enabled = true;
inline bool modeling_mode = false;
inline bool joint_edit_mode = false;
inline bool joint_manip_mode = false;

inline sphere_t* g_joint_sphere = nullptr;
inline cylinder_t* g_joint_cyl1 = nullptr;
inline cylinder_t* g_joint_cyl2 = nullptr;
inline glm::vec3 g_je_pos{0};
inline glm::vec3 g_je_axis1{1, 0, 0};
inline glm::vec3 g_je_axis2{0, 1, 0};
inline bool g_je_2dof = false;
inline model_t* g_je_node = nullptr;
inline model_t* g_body75_node = nullptr;

inline bool show_trajectory = false;
inline std::vector<cylinder_t*> g_trajectory_cylinders;

inline GLuint shaderProgram;
inline GLuint vPosition, vColor, vNormal, uvPosition, vTangent;
inline GLint enableTex, enableNorm, enableDisp, dispScale;
inline float displacement_scale = 0.1f;

inline glm::mat4 view_mat, projection_mat;
inline GLuint projMat, viewMat, rotMat;
inline GLuint kaLoc, kdLoc, ksLoc, nLoc;
inline GLint lightsEnabledLoc;

inline std::vector<Light> scene_lights;
inline model_t model_root;
inline std::stack<glm::mat4> matrixStack;
inline std::string current_model_filename = "";
