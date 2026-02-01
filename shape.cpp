#include "shape.hpp"
#include <cfloat>

// Declare extern variables from modeler.hpp
extern GLuint vTangent;

// Helper variable to assign unique id to each shape
int shape_t::id_counter = 0;

// Common code in rendering calls of all shapes
void shape_t::updateBuffer() {
    stbi_set_flip_vertically_on_load(true);
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ibo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);

    size_t v = size(vertices);
    size_t c = size(colors);
    size_t n = size(normals);
    size_t uv = enableTexture ? size(texels) : 0;
    size_t t = (enableNormal && !tangents.empty()) ? tangents.size() * sizeof(glm::vec3) : 0;

    glBufferData(GL_ARRAY_BUFFER, v + c + n + uv + t, NULL, GL_STATIC_DRAW);
    glBufferSubData(GL_ARRAY_BUFFER, 0, v, vertices.data());
    glBufferSubData(GL_ARRAY_BUFFER, v, c, colors.data());
    glBufferSubData(GL_ARRAY_BUFFER, v+c, n, normals.data());
    if (enableTexture) glBufferSubData(GL_ARRAY_BUFFER, v+c+n, uv, texels.data());
    if (enableNormal && !tangents.empty()) glBufferSubData(GL_ARRAY_BUFFER, v+c+n+uv, t, tangents.data());

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size(indices), indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(vPosition);
    glVertexAttribPointer(vPosition, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));
    glEnableVertexAttribArray(vColor);
    glVertexAttribPointer(vColor, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(v));
    glEnableVertexAttribArray(vNormal);
    glVertexAttribPointer(vNormal, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(v + c));

    if (enableTexture) {
        glEnableVertexAttribArray(uvPosition);
        glVertexAttribPointer(uvPosition, 2, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(v + c + n));
    }
    
    if (enableNormal && !tangents.empty()) {
        glEnableVertexAttribArray(vTangent);
        glVertexAttribPointer(vTangent, 3, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(v + c + n + uv));
    }

    if (enableTexture) {
        glGenTextures(1, &textureid);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureid);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);  // Allow wrapping/repeating
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);  // Allow wrapping/repeating
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        int width, height, nrChannels;
        // stbi_set_flip_vertically_on_load(true);
        // Force loading as RGBA (4 channels) to match glTexImage2D format
        unsigned char *data = stbi_load(texturepath.c_str(), &width, &height, &nrChannels, 4);
        if (data) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
        }
        else {
            std::cout << "Failed to load texture" << std::endl;
            enableTexture = false;
        }
        stbi_image_free(data);

        glUseProgram(shaderProgram);
        glUniform1i(glGetUniformLocation(shaderProgram, "myTex"), 0);
    }
    if (enableNormal) {
        // Generate normal map path by replacing "color.png" with "normal.png"
        normalpath = texturepath;
        size_t pos = normalpath.find("color.png");
        if (pos != std::string::npos) {
            normalpath.replace(pos, 9, "normal.png");  // 9 is length of "color.png"
        }
        
        glGenTextures(1, &normalid);
        glActiveTexture(GL_TEXTURE1);  // Use texture unit 1 for normal map
        glBindTexture(GL_TEXTURE_2D, normalid);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);  // Allow wrapping/repeating
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);  // Allow wrapping/repeating
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        int width, height, nrChannels;
        // Force loading as RGBA (4 channels) to match glTexImage2D format
        unsigned char *data = stbi_load(normalpath.c_str(), &width, &height, &nrChannels, 4);
        if (data) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
        }
        else {
            std::cout << "Failed to load normal map: " << normalpath << std::endl;
            enableNormal = false;
        }
        stbi_image_free(data);

        glUseProgram(shaderProgram);
        glUniform1i(glGetUniformLocation(shaderProgram, "normalMap"), 1);  // Bind to texture unit 1
    }
    if (enableDisplacement) {
        // Generate displacement map path by replacing "color.png" with "height.png"
        displacementpath = texturepath;
        size_t pos = displacementpath.find("color.png");
        if (pos != std::string::npos) {
            displacementpath.replace(pos, 9, "height.png");  // 9 is length of "color.png"
        }
        
        glGenTextures(1, &displacementid);
        glActiveTexture(GL_TEXTURE2);  // Use texture unit 2 for displacement map
        glBindTexture(GL_TEXTURE_2D, displacementid);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        int width, height, nrChannels;
        // Force loading as single channel for grayscale height map
        unsigned char *data = stbi_load(displacementpath.c_str(), &width, &height, &nrChannels, 1);
        if (data) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, width, height, 0, GL_RED, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
        }
        else {
            std::cout << "Failed to load displacement map: " << displacementpath << std::endl;
            enableDisplacement = false;
        }
        stbi_image_free(data);

        glUseProgram(shaderProgram);
        glUniform1i(glGetUniformLocation(shaderProgram, "displacementMap"), 2);  // Bind to texture unit 2
    }
}

void shape_t::draw() const {
    if (enableTexture) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureid);
    }
    if (enableNormal) {
        glActiveTexture(GL_TEXTURE1);  // Use texture unit 1 for normal map
        glBindTexture(GL_TEXTURE_2D, normalid);
    }
    if (enableDisplacement) {
        glActiveTexture(GL_TEXTURE2);  // Use texture unit 2 for displacement map
        glBindTexture(GL_TEXTURE_2D, displacementid);
    }
    // Set material properties as uniforms
    glUniform4fv(kaLoc, 1, glm::value_ptr(ka));
    glUniform4fv(kdLoc, 1, glm::value_ptr(kd));
    glUniform4fv(ksLoc, 1, glm::value_ptr(ks));
    glUniform1ui(nLoc, n);
    glUniform1i(enableTex, static_cast<int>(enableTexture));
    glUniform1i(enableNorm, static_cast<int>(enableNormal));
    glUniform1i(enableDisp, static_cast<int>(enableDisplacement));
    
    glBindVertexArray(vao);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, BUFFER_OFFSET(0));
}

shape_t::shape_t(GLuint level) : level{level} {
    shape_id = id_counter++;
    name = "Body" + std::to_string(shape_id);
    kd = glm::vec4(0.5, 0.5, 0.5, 1.0); 
    ka = glm::vec4(0.5, 0.5, 0.5, 1.0);
    ks = glm::vec4(0.5, 0.5, 0.5, 1.0);
    n = 20;
}

void shape_t::changeMaterialProperties(glm::vec4 ka, glm::vec4 kd, glm::vec4 ks, GLuint n) {
    this->ka = ka; this->kd = kd; this->ks = ks; this->n = n;
}

void shape_t::addTexture(texture_map texmaptype, std::string texture, bool enableLOD, float repeat, bool enableNormalMap, bool enableDisplacementMap) {
    texturepath = texture;
    texmap = texmaptype;
    this->enableLOD = enableLOD;
    textureRepeatU = repeat;  // Initialize both to same value
    textureRepeatV = repeat;
    enableNormal = enableNormalMap;
    enableDisplacement = enableDisplacementMap;
    
    if (texmaptype == shape_t::texture_map::SPHERE) {
        for (const glm::vec4& vert : vertices) {
            glm::vec3 dir = glm::normalize(glm::vec3(vert));            
            float u = 0.5f + atan2(dir.z, dir.x) / (2.0f * glm::pi<float>());
            float v = 0.5f - asin(dir.y) / glm::pi<float>();
            texels.push_back(glm::vec2(u * repeat, v * repeat));
        }
        
        // Fix seam
        for (size_t i = 0; i < indices.size(); i += 3) {
            float u[3] = {texels[indices[i]].x, texels[indices[i+1]].x, texels[indices[i+2]].x};
            if (std::abs(u[0]-u[1]) > 0.5f*repeat || std::abs(u[1]-u[2]) > 0.5f*repeat || std::abs(u[2]-u[0]) > 0.5f*repeat) {
                for (int j = 0; j < 3; j++) {
                    if (texels[indices[i+j]].x < 0.5f * repeat) {
                        vertices.push_back(vertices[indices[i+j]]);
                        colors.push_back(colors[indices[i+j]]);
                        normals.push_back(normals[indices[i+j]]);
                        texels.push_back(texels[indices[i+j]] + glm::vec2(repeat, 0.0f));
                        indices[i+j] = vertices.size() - 1;
                    }
                }
            }
        }
    }
    else if (texmaptype == shape_t::texture_map::BOX) {
        glm::vec3 minB(FLT_MAX), maxB(-FLT_MAX);
        for (const auto& v : vertices) {
            minB = glm::min(minB, glm::vec3(v));
            maxB = glm::max(maxB, glm::vec3(v));
        }
        glm::vec3 size = maxB - minB;
        
        for (size_t i = 0; i < vertices.size(); i++) {
            glm::vec3 p = glm::vec3(vertices[i]);
            glm::vec3 n = glm::abs(glm::normalize(glm::vec3(normals[i])));
            
            float u, v;
            // Normalize to [0,1] and then apply separate U and V repeats
            if (n.x > n.y && n.x > n.z) {       // X-facing face: use Z and Y
                u = ((p.z - minB.z) / size.z) * textureRepeatU;
                v = ((p.y - minB.y) / size.y) * textureRepeatV;
            }
            else if (n.y > n.z) {               // Y-facing face: use X and Z
                u = ((p.x - minB.x) / size.x) * textureRepeatU;
                v = ((p.z - minB.z) / size.z) * textureRepeatV;
            }
            else {                              // Z-facing face: use X and Y
                u = ((p.x - minB.x) / size.x) * textureRepeatU;
                v = ((p.y - minB.y) / size.y) * textureRepeatV;
            }
            
            texels.push_back(glm::vec2(u, v));
        }
    }
    
    // Calculate tangents for normal mapping
    if (enableNormalMap) {
        tangents.assign(vertices.size(), glm::vec3(0.0f));
        for (size_t i = 0; i < indices.size(); i += 3) {
            GLuint i0 = indices[i], i1 = indices[i+1], i2 = indices[i+2];
            glm::vec3 edge1 = glm::vec3(vertices[i1] - vertices[i0]);
            glm::vec3 edge2 = glm::vec3(vertices[i2] - vertices[i0]);
            glm::vec2 dUV1 = texels[i1] - texels[i0];
            glm::vec2 dUV2 = texels[i2] - texels[i0];
            float f = 1.0f / (dUV1.x * dUV2.y - dUV2.x * dUV1.y + 1e-6f);
            glm::vec3 tangent = f * (dUV2.y * edge1 - dUV1.y * edge2);
            tangents[i0] += tangent;
            tangents[i1] += tangent;
            tangents[i2] += tangent;
        }
        for (auto& t : tangents) t = glm::normalize(t);
    }
    
    enableTexture = true;
    updateBuffer();
}

void shape_t::updateTextureRepeatU(float repeatU) {
    if (!enableTexture) return;
    
    // Scale only U coordinate
    float scaleU = repeatU / textureRepeatU;
    for (auto& uv : texels) {
        uv.x *= scaleU;
    }
    textureRepeatU = repeatU;
    updateBuffer();
}

void shape_t::updateTextureRepeatV(float repeatV) {
    if (!enableTexture) return;
    
    // Scale only V coordinate
    float scaleV = repeatV / textureRepeatV;
    for (auto& uv : texels) {
        uv.y *= scaleV;
    }
    textureRepeatV = repeatV;
    updateBuffer();
}

////////////////////////////////////////////////////////////////////////////////////
// Indices have been hardcoded due to less no. of vertices. EBO is accordingly used.

box_t::box_t(float side, GLuint level, glm::vec4 color) : shape_t(level), side{side} {
    shapetype = BOX_SHAPE;
    float t = side / 2.0f;
    int divs = pow(2, std::min(level, 10u));  // Allow up to level 5 for displacement mapping
    
    // 6 faces: +Z, -Z, +X, -X, +Y, -Y
    glm::vec3 normals_dir[6] = {{0,0,1}, {0,0,-1}, {1,0,0}, {-1,0,0}, {0,1,0}, {0,-1,0}};
    
    for (int face = 0; face < 6; face++) {
        glm::vec3 norm = normals_dir[face];
        
        // Determine tangent axes for this face
        glm::vec3 tangent1, tangent2;
        if (abs(norm.x) > 0.5f) {  // X-facing
            tangent1 = glm::vec3(0, 1, 0);
            tangent2 = glm::vec3(0, 0, 1);
        } else if (abs(norm.y) > 0.5f) {  // Y-facing
            tangent1 = glm::vec3(1, 0, 0);
            tangent2 = glm::vec3(0, 0, 1);
        } else {  // Z-facing
            tangent1 = glm::vec3(1, 0, 0);
            tangent2 = glm::vec3(0, 1, 0);
        }
        
        int baseVertex = vertices.size();
        
        // Generate grid of vertices for this face
        for (int i = 0; i <= divs; i++) {
            for (int j = 0; j <= divs; j++) {
                float u = (2.0f * i / divs) - 1.0f;  // [-1, 1]
                float v = (2.0f * j / divs) - 1.0f;  // [-1, 1]
                
                glm::vec3 pos = norm * t + tangent1 * (u * t) + tangent2 * (v * t);
                vertices.emplace_back(pos, 1.0f);
                normals.emplace_back(norm, 0.0f);
            }
        }
        
        // Generate indices for this face
        for (int i = 0; i < divs; i++) {
            for (int j = 0; j < divs; j++) {
                int v0 = baseVertex + i * (divs + 1) + j;
                int v1 = v0 + 1;
                int v2 = v0 + (divs + 1);
                int v3 = v2 + 1;
                
                indices.insert(indices.end(), {
                    GLuint(v0), GLuint(v1), GLuint(v2),
                    GLuint(v1), GLuint(v3), GLuint(v2)
                });
            }
        }
    }
    
    colors.assign(vertices.size(), color);
    updateBuffer();
}

////////////////////////////////////////////////////////////////////////////////////
// North and South pole functionality is different to avoid duplicate vertices at poles.

sphere_t::sphere_t(float radius, GLuint level, glm::vec4 color) : shape_t(level), radius{radius} {
    shapetype = SPHERE_SHAPE;
    int T = 4 * pow(2, std::min(level, 10u));  // Allow up to level 5 for displacement mapping

    for (int lat = 0; lat <= T; lat++) {
        float theta = lat * glm::pi<float>() / T;
        
        for (int lon = 0; lon <= T; lon++) {
            float phi = lon * 2.0f * glm::pi<float>() / T;
            
            vertices.push_back(glm::vec4(
                radius * sin(theta) * cos(phi),
                radius * cos(theta),
                radius * sin(theta) * sin(phi),
                1.0f
            ));
            normals.push_back(vertices.back());
        }
    }
    
    colors.assign(vertices.size(), color);
    
    // Generate indices
    for (int lat = 0; lat < T; lat++) {
        for (int lon = 0; lon < T; lon++) {
            int curr = lat * (T + 1) + lon;
            int next = curr + T + 1;
            indices.insert(indices.end(), {
                GLuint(curr), GLuint(next), GLuint(curr + 1),
                GLuint(curr + 1), GLuint(next), GLuint(next + 1)
            });
        }
    }
    
    updateBuffer();
}

////////////////////////////////////////////////////////////////////////////////////
// Drawn as fan for flat faces, and strips on the curved faces.

cylinder_t::cylinder_t(float radius, float height, GLuint level, glm::vec4 color) : shape_t(level), radius{radius}, height{height} {
    shapetype = CYLINDER_SHAPE;
    int n = 4 * pow(2, std::min(level, 10u)), m = pow(2, std::min(level, 10u));  // Allow up to level 5
    float h = height / 2.0f;
    
    auto addCap = [&](float y, glm::vec4 norm, bool rev) {
        int b = vertices.size();
        vertices.push_back(glm::vec4(0, y, 0, 1));
        normals.push_back(norm);
        for (int r = 1; r <= m; r++)
            for (int i = 0; i <= n; i++) {
                float a = 2.0f * glm::pi<float>() * i / n;
                vertices.push_back(glm::vec4(radius * r / m * cos(a), y, radius * r / m * sin(a), 1));
                normals.push_back(norm);
            }
        for (int r = 0; r < m; r++) {
            int c = b + (r ? 1 + (r - 1) * (n + 1) : 0), nx = b + 1 + r * (n + 1);
            for (int i = 0; i < n; i++) {
                int v0 = r ? c + i : b, v1 = r ? c + i + 1 : b, v2 = nx + i, v3 = nx + i + 1;
                if (rev) indices.insert(indices.end(), {GLuint(v0), GLuint(v3), GLuint(v2), GLuint(v0), GLuint(v1), GLuint(v3)});
                else indices.insert(indices.end(), {GLuint(v0), GLuint(v2), GLuint(v3), GLuint(v0), GLuint(v3), GLuint(v1)});
            }
        }
    };
    
    addCap(h, glm::vec4(0, 1, 0, 0), false);
    
    int side = vertices.size();
    for (int j = 0; j <= m; j++)
        for (int i = 0; i <= n; i++) {
            float a = 2.0f * glm::pi<float>() * i / n, c = cos(a), s = sin(a);
            vertices.push_back(glm::vec4(radius * c, h - height * j / m, radius * s, 1));
            normals.push_back(glm::vec4(c, 0, s, 0));
        }
    
    for (int j = 0; j < m; j++)
        for (int i = 0; i < n; i++) {
            int c = side + j * (n + 1) + i;
            indices.insert(indices.end(), {GLuint(c), GLuint(c+n+1), GLuint(c+1), GLuint(c+1), GLuint(c+n+1), GLuint(c+n+2)});
        }
    
    addCap(-h, glm::vec4(0, -1, 0, 0), true);
    
    colors.assign(vertices.size(), color);
    updateBuffer();
}

////////////////////////////////////////////////////////////////////////////////////
// Similar to cylinder. However, radius changes with height

cone_t::cone_t(float radius, float height, GLuint level, glm::vec4 color, float top_ratio) : shape_t(level), radius{radius}, height{height}, top_ratio{top_ratio} {
    shapetype = CONE_SHAPE;
    int n = 4 * pow(2, std::min(level, 10u)), m = pow(2, std::min(level, 10u));  // Allow up to level 5
    float h = height / 2.0f, tr = radius * top_ratio;
    
    auto addCap = [&](float y, float r, glm::vec4 norm, bool rev) {
        int b = vertices.size();
        vertices.push_back(glm::vec4(0, y, 0, 1));
        normals.push_back(norm);
        for (int i = 1; i <= m; i++)
            for (int j = 0; j <= n; j++) {
                float a = 2.0f * glm::pi<float>() * j / n;
                vertices.push_back(glm::vec4(r * i / m * cos(a), y, r * i / m * sin(a), 1));
                normals.push_back(norm);
            }
        for (int i = 0; i < m; i++) {
            int c = b + (i ? 1 + (i - 1) * (n + 1) : 0), nx = b + 1 + i * (n + 1);
            for (int j = 0; j < n; j++) {
                int v0 = i ? c + j : b, v1 = i ? c + j + 1 : b, v2 = nx + j, v3 = nx + j + 1;
                if (rev) indices.insert(indices.end(), {GLuint(v0), GLuint(v3), GLuint(v2), GLuint(v0), GLuint(v1), GLuint(v3)});
                else indices.insert(indices.end(), {GLuint(v0), GLuint(v2), GLuint(v3), GLuint(v0), GLuint(v3), GLuint(v1)});
            }
        }
    };
    
    // Frustum surface
    for (int j = 0; j <= m; j++)
        for (int i = 0; i <= n; i++) {
            float t = float(j) / m, a = 2.0f * glm::pi<float>() * i / n, c = cos(a), s = sin(a);
            float r = tr + (radius - tr) * t;
            vertices.push_back(glm::vec4(r * c, h - height * t, r * s, 1));
            normals.push_back(glm::vec4(glm::normalize(glm::vec3(c * height, radius - tr, s * height)), 0));
        }
    
    for (int j = 0; j < m; j++)
        for (int i = 0; i < n; i++) {
            int c = j * (n + 1) + i;
            indices.insert(indices.end(), {GLuint(c), GLuint(c+n+1), GLuint(c+1), GLuint(c+1), GLuint(c+n+1), GLuint(c+n+2)});
        }
    
    if (top_ratio > 0.001f) addCap(h, tr, glm::vec4(0, 1, 0, 0), false);
    addCap(-h, radius, glm::vec4(0, -1, 0, 0), true);
    
    colors.assign(vertices.size(), color);
    updateBuffer();
}

////////////////////////////////////////////////////////////////////////////////////
// Board is a simple 2D quad with support for transparency

board_t::board_t(float width, float height, GLuint level, glm::vec4 color) : shape_t(level), width{width}, height{height} {
    shapetype = BOARD_SHAPE;
    int divs = pow(2, std::min(level, 10u));  // Allow up to level 5 for displacement mapping
    
    float w = width / 2.0f;
    float h = height / 2.0f;
    
    // Generate a subdivided quad in XY plane, facing +Z
    for (int i = 0; i <= divs; i++) {
        for (int j = 0; j <= divs; j++) {
            float u = (2.0f * i / divs) - 1.0f;  // [-1, 1]
            float v = (2.0f * j / divs) - 1.0f;  // [-1, 1]
            
            vertices.emplace_back(u * w, v * h, 0.0f, 1.0f);
            normals.emplace_back(0.0f, 0.0f, 1.0f, 0.0f);  // Normal pointing in +Z direction
        }
    }
    
    // Generate indices for the quad
    for (int i = 0; i < divs; i++) {
        for (int j = 0; j < divs; j++) {
            int v0 = i * (divs + 1) + j;
            int v1 = v0 + 1;
            int v2 = v0 + (divs + 1);
            int v3 = v2 + 1;
            
            indices.insert(indices.end(), {
                GLuint(v0), GLuint(v1), GLuint(v2),
                GLuint(v1), GLuint(v3), GLuint(v2)
            });
        }
    }
    
    colors.assign(vertices.size(), color);
    updateBuffer();
}
