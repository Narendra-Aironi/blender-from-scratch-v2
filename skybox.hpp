#pragma once

#include <GL/glew.h>
#include "shader_util.hpp"
#include "glm/mat4x4.hpp"
#include "glm/mat3x3.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "stb_image.h"

// Skybox global variables
inline GLuint skyboxVAO, skyboxShader, skyboxTexture;
inline GLuint skyboxProjLoc, skyboxViewLoc;

// Skybox cube vertices
inline float skyboxVertices[] = {
    -1,-1,1, -1,1,1, 1,1,1, 1,1,1, 1,-1,1, -1,-1,1,  // Front
    -1,-1,-1, 1,-1,-1, 1,1,-1, 1,1,-1, -1,1,-1, -1,-1,-1,  // Back
    -1,1,-1, -1,1,1, -1,-1,1, -1,-1,1, -1,-1,-1, -1,1,-1,  // Left
    1,1,-1, 1,-1,-1, 1,-1,1, 1,-1,1, 1,1,1, 1,1,-1,  // Right
    -1,1,-1, 1,1,-1, 1,1,1, 1,1,1, -1,1,1, -1,1,-1,  // Top
    -1,-1,-1, -1,-1,1, 1,-1,1, 1,-1,1, 1,-1,-1, -1,-1,-1  // Bottom
};

inline void setupSkybox() {
    GLuint vbo;
    glGenVertexArrays(1, &skyboxVAO);
    glGenBuffers(1, &vbo);
    glBindVertexArray(skyboxVAO);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), skyboxVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
    
    skyboxShader = csX75::CreateProgramGL({
        csX75::LoadShaderGL(GL_VERTEX_SHADER, "cubemap_vshader.glsl"),
        csX75::LoadShaderGL(GL_FRAGMENT_SHADER, "cubemap_fshader.glsl")
    });
    
    skyboxProjLoc = glGetUniformLocation(skyboxShader, "projection");
    skyboxViewLoc = glGetUniformLocation(skyboxShader, "view");
    
    glUseProgram(skyboxShader);
    glUniform1i(glGetUniformLocation(skyboxShader, "skybox"), 0);
    
    glGenTextures(1, &skyboxTexture);
    glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxTexture);
    const char* faces[] = {"anime_sky/px.png", "anime_sky/nx.png", "anime_sky/py.png", 
                           "anime_sky/ny.png", "anime_sky/pz.png", "anime_sky/nz.png"};
    for (int i = 0; i < 6; i++) {
        int w, h, ch;
        unsigned char *data = stbi_load(faces[i], &w, &h, &ch, 0);
        if (data) {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
        }
        stbi_image_free(data);
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

inline void renderSkybox(const glm::mat4& view_mat, const glm::mat4& projection_mat) {
    glDepthFunc(GL_LEQUAL);
    glUseProgram(skyboxShader);
    glm::mat4 skyView = glm::mat4(glm::mat3(view_mat));
    glUniformMatrix4fv(skyboxProjLoc, 1, GL_FALSE, glm::value_ptr(projection_mat));
    glUniformMatrix4fv(skyboxViewLoc, 1, GL_FALSE, glm::value_ptr(skyView));
    glBindVertexArray(skyboxVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glDepthFunc(GL_LESS);
}
