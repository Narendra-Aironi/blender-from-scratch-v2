#pragma once

#include "glm/vec3.hpp"
#include "glm/vec4.hpp"
#include "glm/mat4x4.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <unordered_map>

// Forward declarations
class model_t;

// Utility helpers
glm::mat4 getWorldTransform(const model_t* node, bool exclude_scale = false);

// Used to concisely provide offset in buffers
#define BUFFER_OFFSET(offset) ((GLvoid*) (offset))

namespace csX75
{
  //! Initialize GL State
  void initGL();
 
  //!GLFW Error Callback
  void error_callback(int error, const char* description);
  //!GLFW framebuffer resize callback
  void framebuffer_size_callback(GLFWwindow* window, int width, int height);
  //!GLFW keyboard callback
  void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
  // !GLFW mouse callback for arcball controller
  void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
  // For arcball movement
  void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
  // For zoom functionality
  void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
};

// Model save/load functions
void saveModel(const model_t* root, const std::string& filename);
void loadModel(const std::string& filename, model_t* root);
