// #include "vendor/imgui/imgui_internal.h"
// #include "glm/glm.hpp"
#include "ui.hpp"
#include <cstdio>
#include <glm/gtc/matrix_transform.hpp>
#include "common.hpp"
#include "render.hpp"
#include "vendor/imgui/imgui.h"

bool fileWinOpen = 0,terminalOpen = 0;
unsigned int fileIndexOpen;
char *filePath;
ImVec2 delta;

void Render::ui() {
    ImGuiIO& io = ImGui::GetIO();
    ImGuiViewport *view = ImGui::GetMainViewport();

    // Dimensões totais da janela principal
    int totalLeng = view->Size.x;
    int totalHeight = view->Size.y;

    int k = 30;  // Altura da barra de menus
    int endx = 40;
    ImGuiID dockspace_id = ImGuiID(), dockspace_id2;
    dockspace_id2 = dockspace_id;
    ImGui::NewFrame();

    if( ImGui::BeginMainMenuBar() ) {

        if( ImGui::BeginMenu("File") ) {
            ImGui::MenuItem("Pinto");
            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }

    ImGui::SetNextWindowSize(ImVec2(840,840),ImGuiCond_Once);

    char c[256];

    if(ImGui::Begin("bah")) {
        if(ImGui::BeginTable("Chess", 8)) {
            for(unsigned int x = 0; x < 8; x++) {
                ImGui::TableNextRow();
                for(unsigned int y = 0; y < 8; y++) {
                    ImGui::TableSetColumnIndex(y);
                    sprintf(c, "%d %d",x,y);
                    if(table[8 * x + y].type != Piece::Null) {
                        ImGui::Image((ImTextureRef)(intptr_t)piece_img[table[8 * x + y].black * PIECE_N + (table[8 * x + y].type - 1)], ImVec2(128,128));
                    }
                    else {
                        ImGui::Image((ImTextureRef)(intptr_t)blank_img, ImVec2(128,128));
                    }
                    // ImGui::Button(c);
                }
            }
            ImGui::EndTable();
        }
    }
    ImGui::End();

    bool a = 0;
    ImGui::ShowDemoWindow(&a);
}
