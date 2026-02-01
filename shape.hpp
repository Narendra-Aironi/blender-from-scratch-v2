
#pragma once

#include <vector>
#include "glm/vec3.hpp"
#include "glm/vec4.hpp"
#include "glm/mat4x4.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "gl_framework.hpp"
#include "shader_util.hpp"
#include "stb_image.h"

extern GLuint vPosition, vColor, vNormal, uvPosition;
extern GLint enableTex;
extern GLint enableNorm;
extern GLint enableDisp;
extern GLuint kaLoc, kdLoc, ksLoc, nLoc;
extern GLuint shaderProgram;

class shape_t {
// Shape types: Useful in printing tree information
public:
    enum type_enum {
        SPHERE_SHAPE,
        CYLINDER_SHAPE,
        BOX_SHAPE,
        CONE_SHAPE,
        BOARD_SHAPE
    };
    enum texture_map {
        SPHERE,
        CYLINDER,
        BOX
    };
protected:
    static int id_counter;
    int shape_id;
    GLuint vao, vbo, ibo; // One vao and vbo for each shape. Not efficient, but since the user builds the model in real time, this is the only viable option. Optional: While saving the model, save it with lesser number of VAOs, so that subsequent uses of the model is fast.

    template <typename T> // STL containers only
    constexpr size_t size(const T &container) {
        return container.size() * sizeof(typename T::value_type);
    }

public:
    GLuint level; // Between 0 and 4 (inclusive)
    std::string name;
    shape_t::type_enum shapetype;
    std::vector<glm::vec4> vertices;
    std::vector<GLuint> indices;
    std::vector<glm::vec4> colors;
    std::vector<glm::vec4> normals;
    std::vector<glm::vec2> texels;
    std::vector<glm::vec3> tangents;
    GLuint textureid;
    GLuint normalid;
    GLuint displacementid;

    glm::vec4 ka, kd, ks; // Ambient, Diffuse and specular reflections
    GLuint n; // Shininess
    // Above constants are used only when texture is not provided

    std::string texturepath; // Path where the texture maps are stored
    std::string normalpath; // Path where the normal map is stored
    std::string displacementpath; // Path where the displacement/height map is stored
    texture_map texmap; // Type of uv mapping (BOX requires 6 textures, one for each face)
    bool enableLOD; // When object is farther, only the color map is textured, as you get closer normal and height maps are also used
    float textureRepeatU; // Number of times to repeat the texture horizontally
    float textureRepeatV; // Number of times to repeat the texture vertically

    bool enableTexture = false;
    bool enableNormal = false;
    bool enableDisplacement = false;

    shape_t(GLuint level);

    void updateBuffer();

    virtual void draw() const;
    
    int id() const {return shape_id;}
    void set_name(std::string inp) {name = inp;}
    void change_color(glm::vec4 color) {
        colors.assign(vertices.size(), color);
        updateBuffer();
    }
    
    void changeMaterialProperties(glm::vec4 ka, glm::vec4 kd, glm::vec4 ks, GLuint n);
    void addTexture(texture_map texmap, std::string texture, bool enableLOD, float repeat = 1.0f, bool enableNormalMap = false, bool enableDisplacementMap = false);
    void updateTextureRepeatU(float repeatU);
    void updateTextureRepeatV(float repeatV);
};

class sphere_t : public shape_t {
private:
    float radius;
public:
    sphere_t(float radius, GLuint level, glm::vec4 color);
};

class cylinder_t : public shape_t {
private:
    float radius, height;
public:
    cylinder_t(float radius, float height, GLuint level, glm::vec4 color);
};

class box_t : public shape_t {
private:
    float side;
public:
    box_t(float side, GLuint level, glm::vec4 color);
};

class cone_t : public shape_t {
public:
    float radius, height, top_ratio;
    cone_t(float radius, float height, GLuint level, glm::vec4 color, float top_ratio = 0.0f);
};

class board_t : public shape_t {
public:
    float width, height;
    board_t(float width, float height, GLuint level, glm::vec4 color);
};
