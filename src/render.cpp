#include "render.hpp"


Render::Render(GLFWwindow *glfw_win) {

}

void Render::free_data() {

}

void Render::newframe() {
    glClearColor(.2, 0.2, 0.2, .5);
    glClear(GL_COLOR_BUFFER_BIT | GL_STENCIL_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    ImGui_ImplGlfw_NewFrame();
    ImGui_ImplOpenGL3_NewFrame();
}
