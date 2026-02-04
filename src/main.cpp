#include <cstdlib>
#include <glm/ext/matrix_transform.hpp>
#include <glm/fwd.hpp>
#include <bits/stdc++.h>
#include <stdio.h>


#include "vendor/glad/glad.h"
#include <GLFW/glfw3.h>



#include "vendor/imgui/imgui.h"
#include "vendor/imgui/imgui_impl_glfw.h"
#include "vendor/imgui/imgui_impl_opengl3.h"

#define STB_IMAGE_IMPLEMENTATION
#include "vendor/stb_image/stb_image.h"


#include "render.hpp"
GLFWwindow *glfw_window;
Render render;


void init();
#include "common.hpp"
#include "utils.hpp"
// 4.6 (Core Profile) Mesa 25.1.3-arch1.3
Piece first_line[8];

void set_pieces() {
    Piece pawn;
    pawn.type = Piece::Pawn;
    pawn.black = 0;
    for(int i = 0; i < 2; i++) {
        int black = 0;
        int line = 0;
        if(i == 1) {
            black = 1;
            line = 7;
        }

        for(int j = 0; j < 8; j++) {
            first_line[j].black =  black;
            table[8 * line + j]  = first_line[j];
        }
    }

    for(int i = 0; i < 2; i++) {
        int line = 1;
        pawn.black = 0;
        if(i == 1) {
            pawn.black = 1;
            line = 6;
        }

        for(int j = 0; j < 8; j++) {
            table[8 * line + j]  = pawn;
        }
    }

}

unsigned int load_img(char *name) {
    int width = 0;
    int height = 0;
    int bpp = 0;
    unsigned char *localBuffer = stbi_load(name, &width,  &height, &bpp, 4);
    if (localBuffer == NULL) {
        logger.sendError("stbi_load error");
    }

    unsigned int tex;

    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);

    // Setup filtering parameters for display
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Upload pixels into texture
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, localBuffer);
    stbi_image_free(localBuffer);
    return tex;
}

void init_pieces() {
    first_line[0] = Piece{.type = Piece::Rook};
    first_line[1] = Piece{.type = Piece::Knight};
    first_line[2] = Piece{.type = Piece::Bishop};
    first_line[3] = Piece{.type = Piece::King};
    first_line[4] = Piece{.type = Piece::Queen};
    first_line[5] = Piece{.type = Piece::Bishop};
    first_line[6] = Piece{.type = Piece::Knight};
    first_line[7] = Piece{.type = Piece::Rook};

    char *piece_name[PIECE_N * 2];
    piece_name[0] = (char*)"pieces/pawn-b.png";
    piece_name[1] = (char*)"pieces/bishop-b.png";
    piece_name[2] = (char*)"pieces/knight-b.png";
    piece_name[3] = (char*)"pieces/rook-b.png";
    piece_name[4] = (char*)"pieces/king-b.png";
    piece_name[5] = (char*)"pieces/queen-b.png";

    piece_name[6] = (char*)"pieces/pawn-w.png";
    piece_name[7] = (char*)"pieces/bishop-w.png";
    piece_name[8] = (char*)"pieces/knight-w.png";
    piece_name[9] = (char*)"pieces/rook-w.png";
    piece_name[10] = (char*)"pieces/king-w.png";
    piece_name[11] = (char*)"pieces/queen-w.png";

    for(int i = 0; i < PIECE_N * 2; i++) {
        piece_img[i] = load_img(piece_name[i]);
    }
    blank_img = load_img("pieces/blank.png");
    glBindTexture(GL_TEXTURE_2D, 0);
    set_pieces();
}


int main() {
    init();
    init_pieces();


    render = Render(glfw_window);

    while(!glfwWindowShouldClose(glfw_window)) {

        render.newframe();

        render.ui();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(glfw_window);
        glfwPollEvents();
    }
    render.free_data();
    return 0;
}

void error_callback(GLenum source, GLenum type, unsigned int id, GLenum severity, GLsizei length, const GLchar *message, const void *userParam) {
    if( type == GL_DEBUG_TYPE_ERROR ) {
        fprintf(stderr, "GL CALLBACK: %s type = 0x%x, severity = "
                "0x%x, message = %s\n",
                (type == GL_DEBUG_TYPE_ERROR ? "** GL ERROR **" : ""),
                type,
                severity,
                message
        );
    }
}


void init(){
    setenv("XDG_SESSION_TYPE", "x11" , 1); // THIS IN NECESSARY TO USE THE RENDERDOC, IT DONT RUNS ON WAYLAND
    glfwInit();
    glfwWindowHint(GLFW_ALPHA_BITS, 8);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);

    glfw_window = glfwCreateWindow(SCR_X, SCR_Y, "PhysicsEngine", NULL, NULL);
    if( glfw_window == NULL ) {
        glfwTerminate();
        logger.sendError("failed to crate a Glfw Window", 1);
    }

    glfwMakeContextCurrent(glfw_window);
    glfwSwapInterval(1);
    glfwSetFramebufferSizeCallback(glfw_window,
        [](GLFWwindow *window, int width, int height) {
            glViewport(0, 0, width, height);
        });

    if(! gladLoadGLLoader((GLADloadproc)glfwGetProcAddress) ) {
        logger.sendError("cannot init glad", 1);
    }

    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDebugMessageCallback(error_callback, 0);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
    glfwMakeContextCurrent(glfw_window);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.IniFilename = nullptr;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad; // Enable Gamepad Controls

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(glfw_window, true);
    ImGui_ImplOpenGL3_Init("#version 460");

    glfwSetKeyCallback(glfw_window, ImGui_ImplGlfw_KeyCallback);
}

void close(){
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(glfw_window);
    glfwTerminate();
}
