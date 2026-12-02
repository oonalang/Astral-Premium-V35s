#ifndef IMGUI_SETTINGS_H
#define IMGUI_SETTINGS_H

#include "imgui.h"
#include "../System/Texture/box_shadow.h"

namespace c
{
    inline float scale = 1.5f;
    inline ImVec4 accent = ImColor(118, 187, 117);
    inline ImVec4 separator = ImColor(22, 23, 26);

    namespace bg
    {
        inline ImVec4 background = ImColor(15, 15, 15);
        inline ImVec2 size = ImVec2(450, 370);
        inline float rounding = 8.f;
    }

    namespace child
    {
        inline ImVec4 background = ImColor(17, 17, 18);
        inline ImVec4 cap = ImColor(20, 21, 23);
        inline float rounding = 8.f;
    }

    namespace page
    {
        inline ImVec4 background_active = ImColor(31, 33, 38);
        inline ImVec4 background = ImColor(22, 23, 25);

        inline ImVec4 text_hov = ImColor(69, 74, 95);
        inline ImVec4 text = ImColor(68, 71, 85);

        inline float rounding = 4.f;
    }

    namespace elements
    {
        inline ImVec4 background_hovered = ImColor(31, 33, 38);
        inline ImVec4 background = ImColor(22, 23, 25);
        inline float rounding = 2.f;
    }

    namespace checkbox
    {
        inline ImVec4 mark = ImColor(0, 0, 0, 255);
        inline ImVec4 background_on = ImColor(79, 134, 247);
        inline ImVec4 background_off = ImColor(40, 42, 48);
        inline ImVec4 circle_inactive = ImColor(80, 84, 96);
        inline float rounding = 4.f;
    }

    namespace text
    {
        inline ImVec4 text_active = ImColor(255, 255, 255);
        inline ImVec4 text_hov = ImColor(69, 74, 95);
        inline ImVec4 text = ImColor(68, 71, 85);
    }

    namespace widget
    {
        inline ImVec2 size = ImVec2(0, 34.f);
        inline ImVec4 background = ImColor(22, 23, 25);
        inline ImVec4 outlinecolor = ImColor(30, 32, 36);
        inline float rounding = 4.f;
        inline float outline = 1.f;
    }

    namespace button
    {
        inline ImVec4 background = ImColor(22, 23, 25);
        inline ImVec4 background_hovered = ImColor(31, 33, 38);
        inline ImVec4 background_active = ImColor(40, 42, 48);
        inline ImVec4 outline = ImColor(50, 52, 56);
        inline float rounding = 4.f;
    }

    namespace scrollbar
    {
        // Extra invisible hitbox size (per side) for easier dragging on touch devices.
        inline float hitbox_area = 6.f;
        // Backward compatibility for older references.
        inline float hitbox_extra = 6.f;
    }

    inline void ApplyMainWindowStyle(ImGuiStyle& style)
    {
        style.WindowPadding = ImVec2(0.0f, 0.0f);
        style.ItemSpacing = ImVec2(10.0f * scale, 10.0f * scale);
        style.WindowBorderSize = 0.0f;
        style.ScrollbarSize = 8.0f * scale;
    }

    inline float MainTopAreaHeight()
    {
        return 40.0f * scale;
    }

    inline void UpdateTheme(bool dark_mode, const float* accent_rgba, float dt)
    {
        bg::background = ImLerp(bg::background, dark_mode ? ImColor(15, 15, 15) : ImColor(255, 255, 255), dt * 12.0f);
        separator = ImLerp(separator, dark_mode ? ImColor(22, 23, 26) : ImColor(222, 228, 244), dt * 12.0f);

        const ImVec4 accent_target = dark_mode
            ? (accent_rgba ? ImVec4(accent_rgba[0], accent_rgba[1], accent_rgba[2], 1.0f) : ImColor(118, 187, 117).Value)
            : ImColor(121, 131, 207).Value;
        accent = ImLerp(accent, accent_target, dt * 12.0f);

        elements::background_hovered = ImLerp(elements::background_hovered, dark_mode ? ImColor(31, 33, 38) : ImColor(197, 207, 232), dt * 25.0f);
        elements::background = ImLerp(elements::background, dark_mode ? ImColor(22, 23, 25) : ImColor(222, 228, 244), dt * 25.0f);

        widget::background = ImLerp(widget::background, dark_mode ? ImColor(22, 23, 25) : ImColor(236, 240, 250), dt * 25.0f);
        widget::outlinecolor = ImLerp(widget::outlinecolor, dark_mode ? ImColor(30, 32, 36) : ImColor(194, 204, 228), dt * 25.0f);
        button::background = ImLerp(button::background, dark_mode ? ImColor(22, 23, 25) : ImColor(236, 240, 250), dt * 25.0f);
        button::background_hovered = ImLerp(button::background_hovered, dark_mode ? ImColor(31, 33, 38) : ImColor(213, 222, 242), dt * 25.0f);
        button::background_active = ImLerp(button::background_active, dark_mode ? ImColor(40, 42, 48) : ImColor(196, 206, 232), dt * 25.0f);
        button::outline = ImLerp(button::outline, dark_mode ? ImColor(50, 52, 56) : ImColor(177, 188, 217), dt * 25.0f);

        checkbox::mark = ImLerp(checkbox::mark, dark_mode ? ImColor(0, 0, 0) : ImColor(255, 255, 255), dt * 12.0f);
        checkbox::background_off = ImLerp(checkbox::background_off, dark_mode ? ImColor(40, 42, 48) : ImColor(205, 214, 236), dt * 25.0f);
        checkbox::circle_inactive = ImLerp(checkbox::circle_inactive, dark_mode ? ImColor(80, 84, 96) : ImColor(120, 130, 158), dt * 25.0f);

        child::background = ImLerp(child::background, dark_mode ? ImColor(17, 17, 18) : ImColor(241, 243, 249), dt * 12.0f);
        child::cap = ImLerp(child::cap, dark_mode ? ImColor(20, 21, 23) : ImColor(228, 235, 248), dt * 12.0f);

        page::text_hov = ImLerp(page::text_hov, dark_mode ? ImColor(68, 71, 85) : ImColor(136, 145, 176), dt * 12.0f);
        page::text = ImLerp(page::text, dark_mode ? ImColor(68, 71, 85) : ImColor(136, 145, 176), dt * 12.0f);
        page::background_active = ImLerp(page::background_active, dark_mode ? ImColor(31, 33, 38) : ImColor(196, 205, 228), dt * 25.0f);
        page::background = ImLerp(page::background, dark_mode ? ImColor(22, 23, 25) : ImColor(222, 228, 244), dt * 25.0f);

        text::text_active = ImLerp(text::text_active, dark_mode ? ImColor(255, 255, 255) : ImColor(0, 0, 0), dt * 12.0f);
        text::text_hov = ImLerp(text::text_hov, dark_mode ? ImColor(68, 71, 85) : ImColor(68, 71, 81), dt * 12.0f);
        text::text = ImLerp(text::text, dark_mode ? ImColor(68, 71, 85) : ImColor(68, 71, 81), dt * 12.0f);
    }

    inline void ApplyTheme()
    {
        accent = ImColor(188, 110, 255);
        separator = ImColor(52, 28, 78);

        bg::background = ImColor(4, 4, 6, 176);
        child::background = ImColor(14, 0, 24, 200);
        child::cap = ImColor(0, 0, 0, 124);

        page::background_active = ImColor(73, 33, 121, 255);
        page::background = ImColor(0, 0, 0, 150);
        page::text_hov = ImColor(231, 214, 255);
        page::text = ImColor(154, 123, 201);

        elements::background_hovered = ImColor(12, 12, 14, 184);
        elements::background = ImColor(0, 0, 0, 156);

        checkbox::mark = ImColor(255, 246, 255);
        checkbox::background_on = ImColor(188, 110, 255);
        checkbox::background_off = ImColor(65, 49, 92);
        checkbox::circle_inactive = ImColor(155, 134, 198);

        text::text_active = ImColor(251, 245, 255);
        text::text_hov = ImColor(194, 168, 234);
        text::text = ImColor(136, 112, 176);

        widget::background = ImColor(0, 0, 0, 146);
        widget::outlinecolor = ImColor(90, 52, 136, 140);

        button::background = ImColor(0, 0, 0, 152);
        button::background_hovered = ImColor(14, 14, 16, 178);
        button::background_active = ImColor(22, 22, 28, 198);
        button::outline = ImColor(109, 67, 158, 150);

        ImGuiStyle& style = ImGui::GetStyle();
        style.ScrollbarSize = 5.0f;
        style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.06f, 0.03f, 0.10f, 0.72f);
        style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.31f, 0.16f, 0.46f, 0.95f);
        style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.42f, 0.22f, 0.62f, 0.98f);
        style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.51f, 0.28f, 0.76f, 1.0f);
    }

    inline void DrawWindowShadow(const ImVec2& menuSize)
    {
        RectangleShadowSettings shadowSettings;
        shadowSettings.rectPos = ImVec2(0.0f, 0.0f);
        shadowSettings.rectSize = menuSize;
        shadowSettings.sigma = 15.0f;
        shadowSettings.padding = ImVec2(0.0f, 0.0f);
        shadowSettings.rings = 6;
        shadowSettings.spacingBetweenRings = 2;
        shadowSettings.samplesPerCornerSide = 2;
        shadowSettings.shadowColor = ImGui::ColorConvertU32ToFloat4(IM_COL32(70, 22, 108, 235));
        shadowSettings.shadowSize = ImVec2(0.0f, 0.0f);
        drawRectangleShadowVerticesAdaptive(shadowSettings);
    }

    inline void DrawMenuBackdrop(ImDrawList* drawList, const ImVec2& min, const ImVec2& max, float rounding, ImTextureID backgroundTexture = nullptr)
    {
        if (drawList == nullptr) {
            return;
        }

        if (backgroundTexture != nullptr) {
            drawList->AddImageRounded(
                backgroundTexture,
                min,
                max,
                ImVec2(0.0f, 0.0f),
                ImVec2(1.0f, 1.0f),
                IM_COL32(255, 255, 255, 255),
                rounding
            );
        } else {
            drawList->AddRectFilled(min, max, IM_COL32(12, 6, 24, 255), rounding);
        }

        drawList->AddRectFilled(min, max, IM_COL32(10, 0, 18, 70), rounding);
        drawList->AddRect(min, max, IM_COL32(188, 110, 255, 156), rounding, 0, 1.0f);
    }
}

#endif // IMGUI_SETTINGS_H
