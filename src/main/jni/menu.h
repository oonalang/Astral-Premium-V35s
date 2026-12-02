#include "ImGui/imgui_settings.h"
#include "ImGui/custom_widgets.hpp"

namespace font {
    extern ImFont* icomoon_logo;
    extern ImFont* inter_semibold;
    extern ImFont* icomoon_page;
}

void menu_render() {
    static bool dark = true;
    
    ImVec2 scaled_size = ImVec2(c::bg::size.x * c::scale, c::bg::size.y * c::scale);
    ImGui::SetNextWindowSizeConstraints(scaled_size, ImGui::GetIO().DisplaySize);
    
    ImGui::Begin("@imgui_h", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus);
    {
        ImGuiStyle* style = &ImGui::GetStyle();

        const ImVec2 pos = ImGui::GetWindowPos();
        const ImVec2 region = ImGui::GetContentRegionMax();
        const ImVec2 spacing = style->ItemSpacing;

        style->WindowPadding = ImVec2(0, 0);
        style->ItemSpacing = ImVec2(20 * c::scale, 20 * c::scale);
        style->WindowBorderSize = 0;
        style->ScrollbarSize = 10.f * c::scale;

        c::bg::background = ImLerp(c::bg::background, dark ? ImColor(15, 15, 15) : ImColor(255, 255, 255), ImGui::GetIO().DeltaTime * 12.f);
        c::separator = ImLerp(c::separator, dark ? ImColor(22, 23, 26) : ImColor(222, 228, 244), ImGui::GetIO().DeltaTime * 12.f);

        c::accent = ImLerp(c::accent, dark ? ImColor(255, 140, 0) : ImColor(121, 131, 207), ImGui::GetIO().DeltaTime * 12.f);

        c::elements::background_hovered = ImLerp(c::elements::background_hovered, dark ? ImColor(31, 33, 38) : ImColor(197, 207, 232), ImGui::GetIO().DeltaTime * 25.f);
        c::elements::background = ImLerp(c::elements::background, dark ? ImColor(22, 23, 25) : ImColor(222, 228, 244), ImGui::GetIO().DeltaTime * 25.f);

        c::checkbox::mark = ImLerp(c::checkbox::mark, dark ? ImColor(0, 0, 0) : ImColor(255, 255, 255), ImGui::GetIO().DeltaTime * 12.f);

        c::child::background = ImLerp(c::child::background, dark ? ImColor(17, 17, 18) : ImColor(241, 243, 249), ImGui::GetIO().DeltaTime * 12.f);
        c::child::cap = ImLerp(c::child::cap, dark ? ImColor(20, 21, 23) : ImColor(228, 235, 248), ImGui::GetIO().DeltaTime * 12.f);

        c::page::text_hov = ImLerp(c::page::text_hov, dark ? ImColor(68, 71, 85) : ImColor(136, 145, 176), ImGui::GetIO().DeltaTime * 12.f);
        c::page::text = ImLerp(c::page::text, dark ? ImColor(68, 71, 85) : ImColor(136, 145, 176), ImGui::GetIO().DeltaTime * 12.f);

        c::page::background_active = ImLerp(c::page::background_active, dark ? ImColor(31, 33, 38) : ImColor(196, 205, 228), ImGui::GetIO().DeltaTime * 25.f);
        c::page::background = ImLerp(c::page::background, dark ? ImColor(22, 23, 25) : ImColor(222, 228, 244), ImGui::GetIO().DeltaTime * 25.f);

        c::text::text_active = ImLerp(c::text::text_active, dark ? ImColor(255, 255, 255) : ImColor(0, 0, 0), ImGui::GetIO().DeltaTime * 12.f);
        c::text::text_hov = ImLerp(c::text::text_hov, dark ? ImColor(68, 71, 85) : ImColor(68, 71, 81), ImGui::GetIO().DeltaTime * 12.f);
        c::text::text = ImLerp(c::text::text, dark ? ImColor(68, 71, 85) : ImColor(68, 71, 81), ImGui::GetIO().DeltaTime * 12.f);

        ImGui::GetWindowDrawList()->AddRectFilled(pos, ImVec2(pos.x + region.x, pos.y + region.y), ImGui::GetColorU32(c::bg::background), c::bg::rounding * c::scale);
        
        float top_area_height = 50.0f * c::scale;
        ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(pos.x + spacing.x, pos.y + spacing.y), ImVec2(pos.x + region.x - spacing.x, pos.y + top_area_height + spacing.y), ImGui::GetColorU32(c::child::background), c::child::rounding * c::scale);

        ImGui::PushFont(font::icomoon_page);
        const char* logo = "m";
        ImVec2 logo_size = ImGui::CalcTextSize(logo);
        ImGui::PopFont();

        ImGui::PushFont(font::inter_semibold);
        const char* nik = "T.ME/ZENINDLC";
        ImVec2 nik_size = ImGui::CalcTextSize(nik);
        ImGui::PopFont();

        float top_area_y = pos.y + spacing.y;
        float center_y = top_area_y + (top_area_height / 2);
        float total_width = logo_size.x + (5 * c::scale) + nik_size.x;
        float start_x = pos.x + (region.x/2) - (total_width/2);

        ImGui::PushFont(font::icomoon_logo);
        ImGui::GetWindowDrawList()->AddText(ImVec2(start_x, center_y - logo_size.y/2), ImGui::GetColorU32(c::accent), logo);
        ImGui::PopFont();

        ImGui::PushFont(font::inter_semibold);
        ImGui::GetWindowDrawList()->AddText(ImVec2(start_x + logo_size.x + (5 * c::scale), center_y - nik_size.y/2), ImGui::GetColorU32(c::text::text_active), nik);
        ImGui::PopFont();

        ImGui::SetCursorPos(ImVec2(spacing.x, (top_area_height + (spacing.y * 2))));

        static float tab_alpha = 0.f;
        static float tab_add = 0.f;
        static int page = 0;
        static int active_tab = 0;
        
        tab_alpha = ImClamp(tab_alpha + (4.f * ImGui::GetIO().DeltaTime * (page == active_tab ? 1.f : -1.f)), 0.f, 1.f);
        if (tab_alpha == 0.f && tab_add == 0.f) active_tab = page;

        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, tab_alpha * style->Alpha);

        if (active_tab == 0)
        {
            custom::BeginGroup();
            {
                custom::Child("GENERAL", ImVec2((ImGui::GetContentRegionMax().x - spacing.x * 3) / 2, (ImGui::GetContentRegionMax().y - (60 * c::scale + spacing.y * 2) * 2) + 10 * c::scale), true);
                {
                    static float scale_value = c::scale;
                    if (custom::SliderFloat("UI Scale", &scale_value, 0.7f, 1.5f, "%.2fx"))
                    {
                        c::scale = scale_value;
                    }
                    custom::Separator_line();

                    static bool popup = false;
                    static bool checkbox_on = false;
                    if (custom::CheckboxClicked("Checkbox true", &checkbox_on)) popup = !popup;

                    if (popup) {
                        ImGui::Begin("Popupbox", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoBringToFrontOnFocus);
                        {
                            custom::Child("Popupbox", ImVec2(300 * c::scale, 170 * c::scale), ImGuiWindowFlags_NoBringToFrontOnFocus);
                            {
                                custom::Separator_line();

                                static int select1 = 0;
                                static const char* items[] = { "Item1", "Item2", "Item3" };
                                custom::Combo("Combobox", &select1, items, IM_ARRAYSIZE(items), 3);
                            }
                            custom::EndChild();
                        }
                        ImGui::End();
                    }

                    custom::Separator_line();

                    static bool checkbox_off = false;
                    custom::Checkbox("Checkbox false", &checkbox_off);

                    custom::Separator_line();

                    static bool multi_num[5] = { false };
                    static const char* multi_items[] = { "Multi1", "Multi2", "Multi3", "Multi4", "Multi5" };
                    custom::MultiCombo("Multi Combo", multi_num, multi_items, 5);

                    custom::Separator_line();

                    static int slider_int = 50;
                    custom::SliderInt("Slider Integer", &slider_int, 1, 100, "%d%%");

                    custom::Separator_line();

                    static float slider_float = 2.5f;
                    custom::SliderFloat("Slider Float", &slider_float, 0.f, 5.f, "%.3f [FL]");

                    custom::Separator_line();

                    static char field[45] = "";
                    ImGui::InputTextWithHint("Text Field", "Hello Mate :/", field, 45, NULL);

                    ImGui::SetCursorPosY(2000 * c::scale);
                }
                custom::EndChild();
            }
            custom::EndGroup();

            ImGui::SameLine();

            custom::BeginGroup();
            {
                custom::Child("SETTINGS", ImVec2((ImGui::GetContentRegionMax().x - spacing.x * 3) / 2, ((ImGui::GetContentRegionMax().y - (60 * c::scale + spacing.y * 2) * 2) + 10 * c::scale) / 2 - 10 * c::scale), true);
                {
                    custom::Separator_line();

                    static int select1 = 0;
                    static const char* items[] = { "Item1", "Item2", "Item3" };
                    custom::Combo("Combobox", &select1, items, IM_ARRAYSIZE(items), 3);
                }
                custom::EndChild();

                custom::Child("OTHER", ImVec2((ImGui::GetContentRegionMax().x - spacing.x * 3) / 2, ((ImGui::GetContentRegionMax().y - (60 * c::scale + spacing.y * 2) * 2) + 10 * c::scale) / 2 - 10 * c::scale), true);
                {
                    static float knob = 0.0f;
                    custom::KnobFloat("Dot Slider", &knob, -1.f, 1.f, "%.1f [F]");

                    custom::Separator_line();

                    static int key = 0;
                    static int m = 0;
                    custom::Keybind("Keybind", &key, &m);
                }
                custom::EndChild();
            }
            custom::EndGroup();
        }
        else if (active_tab == 1)
        {
            static bool checkboxes[10] = { false };

            custom::BeginGroup();
            {
                custom::Child("ESP", ImVec2((ImGui::GetContentRegionMax().x - spacing.x * 3) / 2, (ImGui::GetContentRegionMax().y - (60 * c::scale + spacing.y * 2) * 2) + 10 * c::scale), true);
                {
                    custom::Checkbox("Enable ESP", &checkboxes[0]);

                    custom::Separator_line();

                    custom::Checkbox("Through Walls", &checkboxes[1]);

                    custom::Separator_line();

                    static int bullet_select = 0;
                    static const char* bullet[] = { "Bullet1", "Bullet2" };
                    custom::Combo("Bullet Tracer", &bullet_select, bullet, IM_ARRAYSIZE(bullet), 2);

                    custom::Separator_line();

                    custom::Checkbox("Dynamic Boxes", &checkboxes[2]);

                    custom::Separator_line();

                    custom::Checkbox("Dormant", &checkboxes[3]);

                    custom::Separator_line();

                    custom::Checkbox("Shared ESP", &checkboxes[4]);

                    custom::Separator_line();

                    static int sound_select = 0;
                    static const char* sound[] = { "Sound1", "Sound2" };
                    custom::Combo("Sound ESP", &sound_select, sound, IM_ARRAYSIZE(sound), 2);
                }
                custom::EndChild();
            }
            custom::EndGroup();

            ImGui::SameLine();

            custom::BeginGroup();
            {
                custom::Child("CHAMS", ImVec2((ImGui::GetContentRegionMax().x - spacing.x * 3) / 2, (ImGui::GetContentRegionMax().y - (60 * c::scale + spacing.y * 2) * 2) + 10 * c::scale), true);
                {
                    custom::Checkbox("Enable Chams", &checkboxes[5]);

                    custom::Separator_line();

                    custom::Checkbox("Through Walls", &checkboxes[6]);

                    custom::Separator_line();

                    static int style_select = 0;
                    static const char* stylee[] = { "Style1", "Style2" };
                    custom::Combo("Style", &style_select, stylee, IM_ARRAYSIZE(stylee), 2);

                    custom::Separator_line();

                    custom::Checkbox("Backtrack", &checkboxes[7]);

                    custom::Separator_line();

                    static int style2_select = 0;
                    static const char* stylee2[] = { "Style21", "Style22" };
                    custom::Combo("Style ", &style2_select, stylee2, IM_ARRAYSIZE(stylee2), 2);

                    custom::Separator_line();

                    custom::Checkbox("One Shot", &checkboxes[8]);

                    custom::Separator_line();

                    custom::Checkbox("Ragdolls", &checkboxes[9]);
                }
                custom::EndChild();
            }
            custom::EndGroup();
        }

        ImGui::PopStyleVar();

        ImGui::SetCursorPos(ImVec2(spacing.x, region.y - (60 * c::scale + spacing.y)));
        custom::BeginGroup();
        {
            custom::Child("Page One", ImVec2((ImGui::GetContentRegionMax().x - (spacing.x * 6)) / 4 - 2 * c::scale, 60 * c::scale), false);
            {
                if (custom::ThemeButton("0", dark, ImVec2((ImGui::GetContentRegionMax().x - spacing.x * 2) / 2, ImGui::GetContentRegionMax().y - spacing.y)))
                {
                    dark = !dark;
                }
                ImGui::SameLine();
                if (custom::Button("b", ImVec2((ImGui::GetContentRegionMax().x - spacing.x * 2) / 2, ImGui::GetContentRegionMax().y - spacing.y))) {}
            }
            custom::EndChild();

            ImGui::SameLine();

            custom::SeparatorEx(ImGuiSeparatorFlags_Vertical, 2.f * c::scale);

            ImGui::SameLine();

            custom::Child("Page Two", ImVec2((ImGui::GetContentRegionMax().x - (spacing.x * 6)) / 2, 60 * c::scale), false);
            {
                if (custom::Page(0 == page, "c", ImVec2((ImGui::GetContentRegionMax().x - spacing.x * 4) / 4, ImGui::GetContentRegionMax().y - spacing.y))) page = 0;
                ImGui::SameLine();
                if (custom::Page(1 == page, "d", ImVec2((ImGui::GetContentRegionMax().x - spacing.x * 4) / 4, ImGui::GetContentRegionMax().y - spacing.y))) page = 1;
                ImGui::SameLine();
                if (custom::Page(2 == page, "e", ImVec2((ImGui::GetContentRegionMax().x - spacing.x * 4) / 4, ImGui::GetContentRegionMax().y - spacing.y))) page = 2;
                ImGui::SameLine();
                if (custom::Page(3 == page, "f", ImVec2((ImGui::GetContentRegionMax().x - spacing.x * 4) / 4, ImGui::GetContentRegionMax().y - spacing.y))) page = 3;
            }
            custom::EndChild();

            ImGui::SameLine();

            custom::SeparatorEx(ImGuiSeparatorFlags_Vertical, 2.f * c::scale);

            ImGui::SameLine();

            custom::Child("Page Three", ImVec2((ImGui::GetContentRegionMax().x - (spacing.x * 6)) / 4 - 2 * c::scale, 60 * c::scale), false);
            {
                if (custom::Button("g", ImVec2((ImGui::GetContentRegionMax().x - spacing.x * 2) / 2, ImGui::GetContentRegionMax().y - spacing.y))) {}
                ImGui::SameLine();
                if (custom::Button("h", ImVec2((ImGui::GetContentRegionMax().x - spacing.x * 2) / 2, ImGui::GetContentRegionMax().y - spacing.y))) {}
            }
            custom::EndChild();
        }
        custom::EndGroup();
    }
    ImGui::End();
}
