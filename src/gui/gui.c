#include "gui.h"
#include "backend.h"
#include "fonts.h"
#include "window.h"

Gui* gui_init(void) {
    Gui* gui = malloc(sizeof(Gui));
    gui->should_close = false;

    if(!gui_backend_init(gui, "MemSed", 800, 800)) {
        free(gui);
        return NULL;
    }

    gui->io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    gui->io->IniFilename = NULL;
    gui->io->LogFilename = NULL;
    gui->io->ConfigDragClickToInputText = true;
    ImGui_StyleColorsDark(NULL);
    gui->style->ScrollbarSize = 10.0f;
    gui->style->FrameBorderSize = 1.0f;
    gui->style->ItemSpacing.x = gui->style->ItemSpacing.y;

    // Pink theme
    gui->style->Colors[ImGuiCol_WindowBg]             = (ImVec4){0.10f, 0.05f, 0.08f, 1.00f};
    gui->style->Colors[ImGuiCol_ChildBg]              = (ImVec4){0.12f, 0.06f, 0.09f, 1.00f};
    gui->style->Colors[ImGuiCol_PopupBg]              = (ImVec4){0.14f, 0.07f, 0.10f, 0.95f};
    gui->style->Colors[ImGuiCol_Border]               = (ImVec4){0.80f, 0.30f, 0.50f, 0.50f};
    gui->style->Colors[ImGuiCol_FrameBg]              = (ImVec4){0.25f, 0.10f, 0.18f, 1.00f};
    gui->style->Colors[ImGuiCol_FrameBgHovered]       = (ImVec4){0.45f, 0.15f, 0.30f, 1.00f};
    gui->style->Colors[ImGuiCol_FrameBgActive]        = (ImVec4){0.55f, 0.20f, 0.35f, 1.00f};
    gui->style->Colors[ImGuiCol_TitleBg]              = (ImVec4){0.15f, 0.05f, 0.10f, 1.00f};
    gui->style->Colors[ImGuiCol_TitleBgActive]        = (ImVec4){0.35f, 0.10f, 0.22f, 1.00f};
    gui->style->Colors[ImGuiCol_TitleBgCollapsed]     = (ImVec4){0.10f, 0.03f, 0.07f, 0.75f};
    gui->style->Colors[ImGuiCol_ScrollbarBg]          = (ImVec4){0.12f, 0.05f, 0.08f, 1.00f};
    gui->style->Colors[ImGuiCol_ScrollbarGrab]        = (ImVec4){0.50f, 0.20f, 0.35f, 1.00f};
    gui->style->Colors[ImGuiCol_ScrollbarGrabHovered] = (ImVec4){0.65f, 0.30f, 0.45f, 1.00f};
    gui->style->Colors[ImGuiCol_ScrollbarGrabActive]  = (ImVec4){0.80f, 0.35f, 0.55f, 1.00f};
    gui->style->Colors[ImGuiCol_CheckMark]            = (ImVec4){1.00f, 0.50f, 0.70f, 1.00f};
    gui->style->Colors[ImGuiCol_SliderGrab]           = (ImVec4){0.70f, 0.30f, 0.50f, 1.00f};
    gui->style->Colors[ImGuiCol_SliderGrabActive]     = (ImVec4){0.90f, 0.40f, 0.60f, 1.00f};
    gui->style->Colors[ImGuiCol_Button]               = (ImVec4){0.45f, 0.15f, 0.30f, 1.00f};
    gui->style->Colors[ImGuiCol_ButtonHovered]        = (ImVec4){0.60f, 0.25f, 0.40f, 1.00f};
    gui->style->Colors[ImGuiCol_ButtonActive]         = (ImVec4){0.75f, 0.30f, 0.50f, 1.00f};
    gui->style->Colors[ImGuiCol_Header]               = (ImVec4){0.40f, 0.15f, 0.28f, 1.00f};
    gui->style->Colors[ImGuiCol_HeaderHovered]        = (ImVec4){0.55f, 0.22f, 0.38f, 1.00f};
    gui->style->Colors[ImGuiCol_HeaderActive]         = (ImVec4){0.65f, 0.28f, 0.45f, 1.00f};
    gui->style->Colors[ImGuiCol_Separator]            = (ImVec4){0.50f, 0.20f, 0.35f, 0.50f};
    gui->style->Colors[ImGuiCol_SeparatorHovered]     = (ImVec4){0.70f, 0.30f, 0.50f, 0.78f};
    gui->style->Colors[ImGuiCol_SeparatorActive]      = (ImVec4){0.80f, 0.35f, 0.55f, 1.00f};
    gui->style->Colors[ImGuiCol_ResizeGrip]           = (ImVec4){0.60f, 0.25f, 0.40f, 0.20f};
    gui->style->Colors[ImGuiCol_ResizeGripHovered]    = (ImVec4){0.70f, 0.30f, 0.50f, 0.67f};
    gui->style->Colors[ImGuiCol_ResizeGripActive]     = (ImVec4){0.80f, 0.35f, 0.55f, 0.95f};
    gui->style->Colors[ImGuiCol_Tab]                  = (ImVec4){0.30f, 0.10f, 0.20f, 1.00f};
    gui->style->Colors[ImGuiCol_TabHovered]           = (ImVec4){0.55f, 0.22f, 0.38f, 1.00f};
    gui->style->Colors[ImGuiCol_TabSelected]          = (ImVec4){0.45f, 0.18f, 0.32f, 1.00f};
    gui->style->Colors[ImGuiCol_TableHeaderBg]        = (ImVec4){0.22f, 0.08f, 0.15f, 1.00f};
    gui->style->Colors[ImGuiCol_TableBorderStrong]    = (ImVec4){0.50f, 0.20f, 0.35f, 1.00f};
    gui->style->Colors[ImGuiCol_TableBorderLight]     = (ImVec4){0.35f, 0.15f, 0.25f, 1.00f};
    gui->style->Colors[ImGuiCol_TableRowBg]           = (ImVec4){0.00f, 0.00f, 0.00f, 0.00f};
    gui->style->Colors[ImGuiCol_TableRowBgAlt]        = (ImVec4){1.00f, 0.40f, 0.60f, 0.06f};
    gui->style->Colors[ImGuiCol_TextSelectedBg]       = (ImVec4){0.70f, 0.30f, 0.50f, 0.35f};
    gui->style->Colors[ImGuiCol_PlotHistogram]        = (ImVec4){0.90f, 0.40f, 0.60f, 1.00f};
    gui->style->Colors[ImGuiCol_PlotHistogramHovered] = (ImVec4){1.00f, 0.50f, 0.70f, 1.00f};
    gui->style->Colors[ImGuiCol_ModalWindowDimBg]     = (ImVec4){0.00f, 0.00f, 0.00f, 0.50f};
    gui->style->Colors[ImGuiCol_Text]                 = (ImVec4){1.00f, 0.85f, 0.90f, 1.00f};
    gui->style->Colors[ImGuiCol_TextDisabled]         = (ImVec4){0.60f, 0.40f, 0.50f, 1.00f};

    gui_fonts_load(gui);

    return gui;
}

bool gui_should_close(Gui* gui) {
    return gui->should_close;
}

void gui_tick(Gui* gui) {
    gui_backend_process_events(gui);
    if(gui->should_close) {
        return;
    }
    gui_backend_new_frame(gui);
    gui_window_draw(gui);
    gui_backend_render(gui);
}

void gui_free(Gui* gui) {
    gui_backend_shutdown(gui);
    free(gui);
}
