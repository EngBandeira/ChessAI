#pragma once

#include "vendor/glad/glad.h"
#include <GLFW/glfw3.h>

#include "vendor/imgui/imgui.h"
#include "vendor/imgui/imgui_impl_glfw.h"
#include "vendor/imgui/imgui_impl_opengl3.h"

class Render {
    public:
    Render() {}
    Render(GLFWwindow *glfw_win);
    void newframe();
    void ui();
    void free_data();
};
