# Keybindings Reference

This document provides a comprehensive reference for all keyboard shortcuts available in the application. The application has three main modes: **Modeling Mode**, **Inspection Mode**, and **Animation Mode**.

---

## Mode Switching (Global)

| Key | Action |
|-----|--------|
| `M` | Switch to **MODELING mode** (full editing features) |
| `I` | Switch to **INSPECTION mode** (camera, view controls, and joint manipulation) |
| `A` | Switch to **ANIMATION mode** (playback and recording) |
| `ESC` | Quit application |

---

## Camera Controls (All Modes)

### Camera Movement
| Key | Action |
|-----|--------|
| `Arrow Keys` | **Modeling Mode**: Pan camera target (left/right/up/down)<br>**Inspection/Animation Mode**: Move camera position |
| `Page Up` | **Modeling Mode**: Move target forward<br>**Inspection/Animation Mode**: Move camera up |
| `Page Down` | **Modeling Mode**: Move target backward<br>**Inspection/Animation Mode**: Move camera down |
| `Shift + Arrow/Page Keys` | Faster camera movement (5x speed) |

### Camera Settings
| Key | Action |
|-----|--------|
| `K` | Toggle between **Scene Camera** and **Editing Camera** |
| `H` | Reset camera rotation to default (keeps translation) |

### Mouse Controls
- **Left Click + Drag**: Orbit camera around target
- **Right Click + Drag**: Zoom in/out (adjust camera distance)

---

## View Controls (All Modes)

| Key | Action |
|-----|--------|
| `W` | Toggle **wireframe mode** on/off |
| `Tab` | Toggle **lighting** on/off |

---

## Inspection Mode

### Object Manipulation

#### Object Selection
| Key | Action |
|-----|--------|
| `O` | Select object by ID (shows list of direct children of root) |
| `D` | Toggle object visibility (hide/show object and its children) |

#### Transformation Modes
| Key | Mode |
|-----|------|
| `R` | Set mode to **ROTATION** |
| `T` | Set mode to **TRANSLATION** |
| `G` | Set mode to **SCALING** |

#### Axis Selection
| Key | Axis |
|-----|------|
| `X` | X-axis |
| `Y` | Y-axis |
| `Z` | Z-axis |

#### Apply Transformation
| Key | Action |
|-----|--------|
| `+` or `=` | Apply positive transformation on selected axis |
| `-` | Apply negative transformation on selected axis |
| `Shift + +` | Apply larger positive transformation (10x for rotation, 10x for translation) |
| `Shift + -` | Apply larger negative transformation |
| `Ctrl + +/-` (Scaling mode only) | Apply **uniform scaling** on all axes |

**Transformation Steps:**
- **Rotation**: ±1° per keypress (±10° with Shift)
- **Translation**: ±0.05 units per keypress (±0.5 with Shift)
- **Scaling**: ±0.1 per keypress (±1.0 with Shift)

### Joint Manipulation

| Key | Action |
|-----|--------|
| `J` | Enter joint manipulation mode (prompts for joint ID) |
| `J` then `-1` | Exit joint manipulation mode |
| `+` or `=` (in joint mode) | Rotate joint around axis1 by +5° |
| `-` (in joint mode) | Rotate joint around axis1 by -5° |
| `Shift + +` (in joint mode) | Rotate joint around axis2 by +5° (if joint has 2 DOF) |
| `Shift + -` (in joint mode) | Rotate joint around axis2 by -5° (if joint has 2 DOF) |
| `J` (while in joint mode) | Select a different joint to manipulate |

### Scene Lighting

| Key | Action |
|-----|--------|
| `H` | Edit scene lights (prompts for light ID, then allows editing position, color, intensity) |

### Camera Trajectory & Keyframe Animation

| Key | Action |
|-----|--------|
| `C` | Save current camera position/orientation as a control point |
| `Shift + C` | Write all camera control points to animation file |
| `S` | Save current scene parameters (lights, objects, joints) to first incomplete keyframe |

### Animation Playback (Requires Scene Camera)

| Key | Action |
|-----|--------|
| `Space` or `Tab` | Advance to next frame (loads animation on first press) |
| `Shift + Space/Tab` | Go back to previous frame |
| `Ctrl + Space` | Fast forward through frames (5x speed) |

**Note**: Animation playback with Space/Tab only works when using the **Scene Camera** (press `K` to switch)

### Trajectory Visualization

| Key | Action |
|-----|--------|
| `V` | Toggle camera trajectory visualization (shows interpolated path) |

### Model Loading

| Key | Action |
|-----|--------|
| `L` | Load a new model from file (prompts for filename) |

---

## Animation Mode

Animation mode is specifically for playing back and recording animations created in Inspection mode.

| Key | Action |
|-----|--------|
| `P` | **Play/Pause** animation playback (loads animation from .key file on first press) |
| `R` | **Start/Stop recording** frames to JPEG files (must be playing first) |

### Animation Workflow:
1. Press `P` to start playback
2. Press `R` to begin recording frames (saves to `animation/<model_name>/`)
3. Press `P` again to stop playback (and recording if active)
4. Recorded frames are saved as `frame-00000.jpg`, `frame-00001.jpg`, etc.

**Recording Details:**
- Frames are saved to `animation/<model_name>/` directory
- Format: JPEG at 95% quality
- Filename format: `frame-XXXXX.jpg` (zero-padded 5 digits)
- Recording automatically stops when animation completes

---

## Summary of Key Differences by Mode

| Feature | Modeling Mode | Inspection Mode | Animation Mode |
|---------|--------------|-----------------|----------------|
| Camera controls | ✓ | ✓ | ✓ |
| View controls (wireframe, lighting) | ✓ | ✓ | ✓ |
| Object manipulation (O, R/T/G, X/Y/Z, +/-) | ✗ | ✓ | ✗ |
| Joint manipulation (J) | ✗ | ✓ | ✗ |
| Scene light editing (H in list) | ✗ | ✓ | ✗ |
| Object visibility toggle (D) | ✗ | ✓ | ✗ |
| Camera trajectory (C, Shift+C) | ✗ | ✓ | ✗ |
| Keyframe editing (S) | ✗ | ✓ | ✗ |
| Frame navigation (Space/Tab) | ✗ | ✓ | ✗ |
| Trajectory visualization (V) | ✗ | ✓ | ✗ |
| Model loading (L) | ✗ | ✓ | ✗ |
| Animation playback (P) | ✗ | ✗ | ✓ |
| Animation recording (R) | ✗ | ✗ | ✓ |

---

## Quick Reference Workflows

### Creating a Camera Animation
1. Switch to Inspection mode (`I`)
2. Position camera at first keyframe location
3. Press `C` to save control point
4. Move camera to next position
5. Press `C` to save another control point
6. Repeat steps 4-5 for all desired positions
7. Press `Shift + C` to write control points to animation file
8. Press `Space` or `Tab` to preview animation

### Animating an Object
1. Switch to Inspection mode (`I`)
2. Create camera keyframes first (see above)
3. Position objects/lights/joints as desired for keyframe
4. Press `S` to save scene state to keyframe
5. Press `Space` to advance to next keyframe
6. Adjust objects/lights/joints for next keyframe
7. Press `S` to save
8. Repeat for all keyframes

### Manipulating a Joint
1. Switch to Inspection mode (`I`)
2. Press `J` and enter joint ID when prompted
3. Use `+`/`-` to rotate around axis1
4. Use `Shift + +`/`-` to rotate around axis2 (if available)
5. Press `J` and enter `-1` to exit joint manipulation mode

### Playing and Recording an Animation
1. Switch to Animation mode (`A`)
2. Press `P` to start playback
3. Press `R` to start recording frames
4. Wait for animation to complete (recording stops automatically)
5. Find frames in `animation/<model_name>/` directory

---

## Tips

- **Camera switching**: Use `K` to toggle between Scene Camera and Editing Camera. Space/Tab frame navigation only works with Scene Camera.
- **Faster movement**: Hold `Shift` while using arrow keys or transformation keys for faster adjustments.
- **Uniform scaling**: Hold `Ctrl` while pressing `+`/`-` in Scaling mode (G) to scale uniformly on all axes.
- **Joint axis order**: When manipulating joints, axis1 is controlled by `+`/`-`, axis2 by `Shift + +`/`-`.
- **Trajectory visualization**: Press `V` in Inspection mode to see the camera's interpolated path as blue cylinders.
- **Animation framerate**: Animations play at 30 FPS (defined by the FPS constant).

---

## File Structure

- **Animation files**: `animation/<model_name>.key` - Contains keyframe data
- **Recorded frames**: `animation/<model_name>/frame-XXXXX.jpg` - Recorded animation frames
- **Model files**: `models/*.mod` - 3D model files that can be loaded with `L` key
