#pragma once

#include "inspection_kui.hpp"
#include <sys/stat.h>
#include <sys/types.h>

// Include stb_image_write for saving JPEGs
#define STB_IMAGE_WRITE_IMPLEMENTATION
#ifdef __cplusplus
extern "C" {
#endif
#include "stb_image_write.h"
#ifdef __cplusplus
}
#endif

// Animation state
static bool animate_playing = false;
static bool animate_recording = false;
static int animate_frame = 0;
static double last_frame_time = 0.0;
static std::vector<State> animate_states;
static std::string animate_output_folder;

// Save framebuffer to JPEG file
void saveFrameBuffer(const std::string& filename, int width, int height) {
    std::vector<unsigned char> pixels(width * height * 3);
    glReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
    
    // Flip image vertically (OpenGL renders bottom-to-top)
    std::vector<unsigned char> flipped(width * height * 3);
    for (int y = 0; y < height; y++) {
        memcpy(&flipped[y * width * 3], &pixels[(height - 1 - y) * width * 3], width * 3);
    }
    
    stbi_write_jpg(filename.c_str(), width, height, 3, flipped.data(), 95);
}

// Timer callback for animation playback
void animateTimerCallback(GLFWwindow* window) {
    if (!animate_playing || animate_states.empty()) return;
    
    double current_time = glfwGetTime();
    double delta = current_time - last_frame_time;
    
    // Run at FPS frames per second
    if (delta >= 1.0 / FPS) {
        last_frame_time = current_time;
        
        if (animate_frame < animate_states.size()) {
            setState(animate_states[animate_frame]);
            
            // Record frame if recording is enabled
            if (animate_recording) {
                int width, height;
                glfwGetFramebufferSize(window, &width, &height);
                
                char filename[256];
                snprintf(filename, sizeof(filename), "%s/frame-%05d.jpg", 
                        animate_output_folder.c_str(), animate_frame);
                saveFrameBuffer(filename, width, height);
                std::cout << "Saved frame " << animate_frame << "\r" << std::flush;
            }
            
            animate_frame++;
        } else {
            // Loop animation
            animate_frame = 0;
            if (animate_recording) {
                animate_recording = false;
                std::cout << "\nRecording complete!\n";
            }
        }
    }
}

void handleAnimateMode(GLFWwindow* window, int key, int mods) {
    extern std::string current_model_filename;
    std::string base_name = current_model_filename.empty() ? "default" : current_model_filename;
    std::string filename = "animation/" + base_name + ".key";
    
    // Load animation with P key
    if (key == GLFW_KEY_P) {
        if (!animate_playing) {
            // Load and interpolate states
            std::vector<Type> types = getParamTypes();
            auto states = getStates(filename, types);
            animate_states = interpolate(states, types);
            
            if (animate_states.empty()) {
                std::cout << "No animation data found in " << filename << "\n";
                return;
            }
            
            animate_frame = 0;
            last_frame_time = glfwGetTime();
            animate_playing = true;
            std::cout << "Animation playback started (" << animate_states.size() 
                     << " frames at " << FPS << " FPS)\n";
        } else {
            animate_playing = false;
            animate_recording = false;
            std::cout << "Animation playback stopped\n";
        }
    }
    
    // Start/stop recording with R key
    if (key == GLFW_KEY_R) {
        if (!animate_playing) {
            std::cout << "Start playback with P before recording\n";
            return;
        }
        
        if (!animate_recording) {
            // Create output folder
            animate_output_folder = "animation/" + base_name;
            mkdir(animate_output_folder.c_str(), 0755);
            
            animate_recording = true;
            animate_frame = 0;  // Restart from beginning
            std::cout << "Recording started to " << animate_output_folder << "/\n";
        } else {
            animate_recording = false;
            std::cout << "Recording stopped\n";
        }
    }
}
