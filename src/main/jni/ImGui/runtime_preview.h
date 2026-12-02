#pragma once

#include "Call_ImGui.h"
#include "imgui_settings.h"
#include "../System/Core/SaveConfig.h"
#include "../System/UI/TextureLoader.h"
#include "../System/UI/Logo.h"
#include "../System/UI/SkinTab.h"
#include "../FTools/Icon.h"
#include "../IMAGE/bg.h"
#include "../IMAGE/char.h"
#include "../IMAGE/dbox.h"
#include "../IMAGE/exit.h"
#include "../IMAGE/info.h"
#include "../IMAGE/mem.h"
#include "../IMAGE/misc.h"
#include "../IMAGE/plist.h"
#include "../IMAGE/rage.h"
#include "../IMAGE/settings.h"
#include "../IMAGE/vis.h"
#include "../IMAGE/weapon.h"

#include <cmath>
#include <cctype>
#include <cstdio>
#include <ctime>
#include <string>

extern ImFont* F50;
extern ImFont* F107;
extern float menu[4];
extern float SnowBsize;
extern float speedHackMultiplier;
extern float jumpHeightMultiplier;
extern float SlideRange;

namespace font {
    extern ImFont* inter_semibold;
}

namespace runtime_preview_menu {

struct Texture {
    GLuint id = 0;
};

struct StateRefs {
    bool &dark;
    float &tabAlpha;
    float &tabAdd;
    int &page;
    int &activeTab;
    bool &windowCollapsed;
    bool &isMenuVisible;
    double &collapseBarLastActiveTime;
    float &collapseBarOpacityAnim;
    float &collapseBarPressAnim;
};

static Texture g_menuBackground;
static Texture g_headerExit;
static Texture g_headerInfo;
static Texture g_headerPriceList;
static Texture g_tabVisual;
static Texture g_tabAimbot;
static Texture g_tabMemory;
static Texture g_tabWeapon;
static Texture g_tabCharacter;
static Texture g_tabDeadbox;
static Texture g_tabMisc;
static Texture g_tabSettings;

static bool g_infoPopupRequested = false;
static bool g_priceListPopupRequested = false;
static bool g_popupFocusVisible = false;
static ImVec2 g_popupFocusMin(0.0f, 0.0f);
static ImVec2 g_popupFocusMax(0.0f, 0.0f);

static int g_activeChangelogTab = 0;
static int g_espBoxType = 1;
static int g_espLinePosition = 1;
static int g_espHealthPosition = 1;
static int g_espCrosshairStyle = 0;
static int g_espStyle = 0;

inline void EnsureTexture(Texture &texture, const unsigned char *bytes, int size) {
    if (texture.id != 0) {
        return;
    }
    texture.id = LoadTextureFromMemory(bytes, size);
}

inline void EnsureTexturesLoaded() {
    EnsureTexture(g_menuBackground, bg_data, (int)sizeof(bg_data));
    EnsureTexture(g_headerExit, exit_data, (int)sizeof(exit_data));
    EnsureTexture(g_headerInfo, info_data, (int)sizeof(info_data));
    EnsureTexture(g_headerPriceList, plist_data, (int)sizeof(plist_data));
    EnsureTexture(g_tabVisual, vis_data, (int)sizeof(vis_data));
    EnsureTexture(g_tabAimbot, rage_data, (int)sizeof(rage_data));
    EnsureTexture(g_tabMemory, mem_data, (int)sizeof(mem_data));
    EnsureTexture(g_tabWeapon, weapon_data, (int)sizeof(weapon_data));
    EnsureTexture(g_tabCharacter, char_data, (int)sizeof(char_data));
    EnsureTexture(g_tabDeadbox, dbox_data, (int)sizeof(dbox_data));
    EnsureTexture(g_tabMisc, misc_data, (int)sizeof(misc_data));
    EnsureTexture(g_tabSettings, settings_data, (int)sizeof(settings_data));
}

inline std::string ToUpperAscii(std::string text) {
    for (char &ch : text) {
        ch = (char)std::toupper((unsigned char)ch);
    }
    return text;
}

inline std::string BuildExpiryLabel() {
    const std::string countdown = getExpiryCountdown();
    if (!countdown.empty()) {
        return ToUpperAscii("EXPIRY " + countdown);
    }
    if (EXP == "No expiry") {
        return "NO EXPIRY";
    }
    if (!EXP.empty() && EXP != " ") {
        return ToUpperAscii(EXP);
    }
    return "NO EXPIRY";
}

inline std::string BuildFpsLabel() {
    char buffer[32] = {};
    std::snprintf(buffer, sizeof(buffer), "FPS %d", (int)std::lround(ImGui::GetIO().Framerate));
    return buffer;
}

inline void ResetPopupFocusWindow() {
    g_popupFocusVisible = false;
    g_popupFocusMin = ImVec2(0.0f, 0.0f);
    g_popupFocusMax = ImVec2(0.0f, 0.0f);
}

inline void RegisterPopupFocusWindow() {
    const ImVec2 min = ImGui::GetWindowPos();
    const ImVec2 max = min + ImGui::GetWindowSize();
    if (!g_popupFocusVisible) {
        g_popupFocusVisible = true;
        g_popupFocusMin = min;
        g_popupFocusMax = max;
        return;
    }

    g_popupFocusMin.x = ImMin(g_popupFocusMin.x, min.x);
    g_popupFocusMin.y = ImMin(g_popupFocusMin.y, min.y);
    g_popupFocusMax.x = ImMax(g_popupFocusMax.x, max.x);
    g_popupFocusMax.y = ImMax(g_popupFocusMax.y, max.y);
}

inline void DrawPopupBackdropFocusLayer(ImDrawList *drawList) {
    if (drawList == nullptr || !g_popupFocusVisible) {
        return;
    }

    drawList->PushClipRectFullScreen();
    const ImVec2 viewportMax = ImGui::GetIO().DisplaySize;
    const ImVec2 holeMin(
        ImClamp(g_popupFocusMin.x, 0.0f, viewportMax.x),
        ImClamp(g_popupFocusMin.y, 0.0f, viewportMax.y)
    );
    const ImVec2 holeMax(
        ImClamp(g_popupFocusMax.x, 0.0f, viewportMax.x),
        ImClamp(g_popupFocusMax.y, 0.0f, viewportMax.y)
    );
    const ImU32 dimColor = IM_COL32(8, 0, 14, 172);

    if (holeMin.y > 0.0f) drawList->AddRectFilled(ImVec2(0.0f, 0.0f), ImVec2(viewportMax.x, holeMin.y), dimColor);
    if (holeMin.x > 0.0f) drawList->AddRectFilled(ImVec2(0.0f, holeMin.y), ImVec2(holeMin.x, holeMax.y), dimColor);
    if (holeMax.x < viewportMax.x) drawList->AddRectFilled(ImVec2(holeMax.x, holeMin.y), ImVec2(viewportMax.x, holeMax.y), dimColor);
    if (holeMax.y < viewportMax.y) drawList->AddRectFilled(ImVec2(0.0f, holeMax.y), viewportMax, dimColor);

    drawList->AddRect(holeMin, holeMax, IM_COL32(150, 102, 212, 90), 10.0f, 0, 1.0f);
    drawList->PopClipRect();
}

#include "runtime_preview_helpers.h"

inline void RenderLicenseCard() {
    const float sidePad = 10.0f;
    auto drawLine = [sidePad](const char *name, const char *value, const ImVec4 &valueColor) {
        ImGui::SetCursorPosX(sidePad);
        ImGui::TextColored(ImColor(255, 255, 255), "%s", name);
        ImGui::SameLine(0.0f, 8.0f);
        ImGui::TextColored(valueColor, ": %s", value);
        ImDrawList *dl = ImGui::GetWindowDrawList();
        const ImVec2 lineMin(ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMin().x + sidePad, ImGui::GetCursorScreenPos().y);
        const ImVec2 lineMax(ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMax().x - sidePad, ImGui::GetCursorScreenPos().y);
        dl->AddLine(lineMin, lineMax, IM_COL32(112, 58, 170, 110), 1.0f);
    };

    drawLine("License", usedKey.c_str(), ImVec4(0.93f, 0.93f, 0.96f, 0.67f));
    drawLine("Expiry", BuildExpiryLabel().c_str(), ImVec4(0.93f, 0.93f, 0.96f, 0.67f));
    const ImVec4 subColor = (userType == "Premium") ? ImVec4(0.75f, 0.60f, 0.00f, 0.86f) : ImVec4(0.00f, 0.80f, 0.00f, 0.86f);
    drawLine("Subscription", userType.c_str(), subColor);
}

inline void RenderLogoCard() {
    float opacity = GetLogoOpacity();
    float size = GetLogoSizeMultiplier();
    PushNativeSliderStyle();
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::SliderFloat("Opacity", &opacity, 0.0f, 1.0f, "%.2f");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::SliderFloat("Size", &size, 0.1f, 2.0f, "%.2f");
    PopNativeSliderStyle();
    SetLogoOpacity(opacity);
    SetLogoSizeMultiplier(size);
    PushNativeButtonStyle();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10.0f);
    if (ImGui::Button("RESET LOGO", ImVec2(ImMax(1.0f, ImGui::GetContentRegionAvail().x - 10.0f), 50.0f))) {
        SetLogoOpacity(1.0f);
        SetLogoSizeMultiplier(1.0f);
    }
    PopNativeButtonStyle();
}

inline void RenderConfigCard() {
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(ImGui::GetStyle().ItemSpacing.x, 4.0f));
    PushNativeButtonStyle();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10.0f);
    if (ImGui::Button("LOAD CONFIG", ImVec2(ImMax(1.0f, ImGui::GetContentRegionAvail().x - 10.0f), 54.0f))) {
        LoadConfiguration("astral_config");
    }
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10.0f);
    if (ImGui::Button("SAVE CONFIG", ImVec2(ImMax(1.0f, ImGui::GetContentRegionAvail().x - 10.0f), 54.0f))) {
        SaveConfiguration("astral_config");
    }
    PopNativeButtonStyle();
    ImGui::PopStyleVar();
}

inline void RenderEnhancementCard() {
    PushNativeCheckboxStyle();
    ImGui::Checkbox("Clear Display", &Config.ExtraMenu.ClearDisplay);
    PopNativeCheckboxStyle();
    PushNativeButtonStyle();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10.0f);
    if (ImGui::Button("RESET GUEST", ImVec2(ImMax(1.0f, ImGui::GetContentRegionAvail().x - 10.0f), 50.0f))) {
        Config.ExtraMenu.ResetGuest = true;
    }
    PopNativeButtonStyle();
}

inline void RenderEspTab(float childWidth, float childHeight) {
    custom::BeginGroup();
    {
        const ChildFrame left = BeginContentChild("##ESP", ImVec2(childWidth, childHeight));
        PushNativeCheckboxStyle();
        ImGui::Checkbox("ESP Line", &Config.ESPMenu.isPlayerLine);
        ImGui::Checkbox("ESP Box", &Config.ESPMenu.Box);
        ImGui::Checkbox("ESP Skeleton", &Config.ESPMenu.Skeleton);
        ImGui::Checkbox("ESP Health", &Config.ESPMenu.Health);
        ImGui::Checkbox("ESP Name", &Config.ESPMenu.Name);
        ImGui::Checkbox("ESP Distance", &Config.ESPMenu.Distance);
        ImGui::Checkbox("ESP Count", &Config.ESPMenu.Count);
        ImGui::Checkbox("360 Alert", &Config.ESPMenu.Alert);
        ImGui::Checkbox("Show AimLine", &Config.ESPMenu.Aimline);
        ImGui::Checkbox("Yellow Wallhack", &Config.ExtraMenu.WallHack);
        ImGui::Checkbox("Red Wallhack", &Config.ExtraMenu.RedWallhack);
        PopNativeCheckboxStyle();
        EndContentChild(left);
    }
    custom::EndGroup();

    ImGui::SameLine(0.0f, 12.0f);

    custom::BeginGroup();
    {
        const ChildFrame right = BeginContentChild("##ESP_OPTIONS", ImVec2(childWidth, childHeight));
        static const char *boxTypes[] = {"Fill", "Outline", "Corner", "3D"};
        static const char *linePositions[] = {"Top", "Mid", "Bottom"};
        static const char *healthPositions[] = {"Top", "Side"};
        static const char *espStyles[] = {"None", "3D Sphere", "Player Signal"};
        g_espBoxType = ImClamp((int)Config.ESPMenu.BoxType, 0, IM_ARRAYSIZE(boxTypes) - 1);
        g_espLinePosition = ImClamp((int)Config.ESPMenu.Target, 0, IM_ARRAYSIZE(linePositions) - 1);
        g_espHealthPosition = ImClamp((int)Config.ESPMenu.HealthPosition, 0, IM_ARRAYSIZE(healthPositions) - 1);
        g_espStyle = ImClamp((int)Config.ESPMenu.EspStyle, 0, IM_ARRAYSIZE(espStyles) - 1);
        ImGui::TextColored(ImVec4(0.91f, 0.93f, 0.97f, 0.83f), "Box Type");
        PushNativeComboStyle();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::Combo("##RuntimeEspBoxType", &g_espBoxType, boxTypes, IM_ARRAYSIZE(boxTypes));
        PopNativeComboStyle();
        ImGui::TextColored(ImVec4(0.91f, 0.93f, 0.97f, 0.83f), "Line Position");
        PushNativeComboStyle();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::Combo("##RuntimeEspLinePosition", &g_espLinePosition, linePositions, IM_ARRAYSIZE(linePositions));
        PopNativeComboStyle();
        ImGui::TextColored(ImVec4(0.91f, 0.93f, 0.97f, 0.83f), "Health Position");
        PushNativeComboStyle();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::Combo("##RuntimeEspHealthPosition", &g_espHealthPosition, healthPositions, IM_ARRAYSIZE(healthPositions));
        PopNativeComboStyle();
        ImGui::TextColored(ImVec4(0.91f, 0.93f, 0.97f, 0.83f), "ESP Style");
        PushNativeComboStyle();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::Combo("##RuntimeEspStyle", &g_espStyle, espStyles, IM_ARRAYSIZE(espStyles));
        PopNativeComboStyle();

        auto drawEspColorEdit = [](const char *label, float *color) {
            if (color == nullptr) return false;
            auto normalize = [](float v) {
                return (v <= 1.0f) ? ImClamp(v, 0.0f, 1.0f) : ImClamp(v / 255.0f, 0.0f, 1.0f);
            };
            float col[4] = {normalize(color[0]), normalize(color[1]), normalize(color[2]), normalize(color[3])};
            PushNativeColorStyle();
            const bool changed = ImGui::ColorEdit4(
                label,
                col,
                ImGuiColorEditFlags_NoInputs |
                ImGuiColorEditFlags_NoAlpha |
                ImGuiColorEditFlags_PickerHueWheel
            );
            PopNativeColorStyle();
            if (changed) {
                color[0] = col[0] * 255.0f;
                color[1] = col[1] * 255.0f;
                color[2] = col[2] * 255.0f;
                color[3] = 255.0f;
            }
            return changed;
        };

        drawEspColorEdit("Player ESP Color", Config.sColorsESPPLAYER.LinePLAYER);
        if (Config.sColorsESPPLAYER.BoxPLAYER) memcpy(Config.sColorsESPPLAYER.BoxPLAYER, Config.sColorsESPPLAYER.LinePLAYER, sizeof(float) * 4);
        if (Config.sColorsESPPLAYER.NamePLAYER) memcpy(Config.sColorsESPPLAYER.NamePLAYER, Config.sColorsESPPLAYER.LinePLAYER, sizeof(float) * 4);
        if (Config.sColorsESPPLAYER.HealthPLAYER) memcpy(Config.sColorsESPPLAYER.HealthPLAYER, Config.sColorsESPPLAYER.LinePLAYER, sizeof(float) * 4);
        if (Config.sColorsESPPLAYER.DistancePLAYER) memcpy(Config.sColorsESPPLAYER.DistancePLAYER, Config.sColorsESPPLAYER.LinePLAYER, sizeof(float) * 4);
        if (Config.sColorsESPPLAYER.SkeletonPLAYER) memcpy(Config.sColorsESPPLAYER.SkeletonPLAYER, Config.sColorsESPPLAYER.LinePLAYER, sizeof(float) * 4);
        drawEspColorEdit("Bot ESP Color", Config.sColorsESPBOT.LineBOT);
        if (Config.sColorsESPBOT.BoxBOT) memcpy(Config.sColorsESPBOT.BoxBOT, Config.sColorsESPBOT.LineBOT, sizeof(float) * 4);
        if (Config.sColorsESPBOT.NameBOT) memcpy(Config.sColorsESPBOT.NameBOT, Config.sColorsESPBOT.LineBOT, sizeof(float) * 4);
        if (Config.sColorsESPBOT.HealthBOT) memcpy(Config.sColorsESPBOT.HealthBOT, Config.sColorsESPBOT.LineBOT, sizeof(float) * 4);
        if (Config.sColorsESPBOT.DistanceBOT) memcpy(Config.sColorsESPBOT.DistanceBOT, Config.sColorsESPBOT.LineBOT, sizeof(float) * 4);
        if (Config.sColorsESPBOT.SkeletonBOT) memcpy(Config.sColorsESPBOT.SkeletonBOT, Config.sColorsESPBOT.LineBOT, sizeof(float) * 4);
        Config.ESPMenu.BoxType = (EspBoxType)g_espBoxType;
        Config.ESPMenu.Target = (LineTarget)g_espLinePosition;
        Config.ESPMenu.HealthPosition = (EspHealthPosition)g_espHealthPosition;
        Config.ESPMenu.EspStyle = (EspStyleTarget)g_espStyle;
        EndContentChild(right);
    }
    custom::EndGroup();
}

inline void RenderAimTab(float childWidth, float childHeight) {
    custom::BeginGroup();
    {
        const ChildFrame left = BeginContentChild("##AIMBOT", ImVec2(childWidth, childHeight));
        PushNativeCheckboxStyle();
        ImGui::Checkbox("Aimbot 360", &Config.Aim.Aimbot360);
        ImGui::Checkbox("Bullet Track", &Config.Aim.AimSilent);
        PopNativeCheckboxStyle();
        PushNativeSliderStyle();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::SliderFloat("Aim Assist Size", &Config.Aim.AimAssistSize, 0.0f, 100.0f, "%.0f");
        PopNativeSliderStyle();
        EndContentChild(left);
    }
    custom::EndGroup();

    ImGui::SameLine(0.0f, 12.0f);

    custom::BeginGroup();
    {
        const ChildFrame right = BeginContentChild("##COMBAT_OPTIONS", ImVec2(childWidth, childHeight));
        static const char *targets[] = {"Head", "Chest", "Body"};
        static const char *triggers[] = {"None", "Shooting", "Scoping"};
        static const char *targetBy[] = {"Distance", "FOV"};
        int target = ImClamp((int)Config.Aim.Target, 0, IM_ARRAYSIZE(targets) - 1);
        int trigger = ImClamp((int)Config.Aim.Trigger, 0, IM_ARRAYSIZE(triggers) - 1);
        int aimBy = ImClamp((int)Config.Aim.By, 0, IM_ARRAYSIZE(targetBy) - 1);
        ImGui::TextColored(ImVec4(0.91f, 0.93f, 0.97f, 0.83f), "Location");
        PushNativeComboStyle();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::Combo("##RuntimeAimTarget", &target, targets, IM_ARRAYSIZE(targets));
        PopNativeComboStyle();
        ImGui::TextColored(ImVec4(0.91f, 0.93f, 0.97f, 0.83f), "Trigger");
        PushNativeComboStyle();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::Combo("##RuntimeAimTrigger", &trigger, triggers, IM_ARRAYSIZE(triggers));
        PopNativeComboStyle();
        ImGui::TextColored(ImVec4(0.91f, 0.93f, 0.97f, 0.83f), "Target By");
        PushNativeComboStyle();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::Combo("##RuntimeAimBy", &aimBy, targetBy, IM_ARRAYSIZE(targetBy));
        PopNativeComboStyle();
        Config.Aim.Target = (EAimTarget)target;
        Config.Aim.Trigger = (EAimTrigger)trigger;
        Config.Aim.By = (EAim)aimBy;
        PushNativeSliderStyle();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::SliderFloat("FOV Size", &Config.Aim.Cross, 0.0f, 100.0f, "%.0f");
        PopNativeSliderStyle();
        EndContentChild(right);
    }
    custom::EndGroup();
}

inline void RenderMemoryTab(float childWidth, float childHeight) {
    custom::BeginGroup();
    {
        const ChildFrame left = BeginContentChild("##MEMORY_LEFT", ImVec2(childWidth, childHeight));
        PushNativeCheckboxStyle();
        ImGui::Checkbox("Hitbox", &Config.ExtraMenu.Hit);
        ImGui::Checkbox("No Recoil", &Config.ExtraMenu.Recoil);
        ImGui::Checkbox("No Spread", &Config.ExtraMenu.Spread);
        ImGui::Checkbox("No Shake", &Config.ExtraMenu.Shake);
        ImGui::Checkbox("No Overheat", &Config.ExtraMenu.Rpd);
        ImGui::Checkbox("No Parachute", &Config.ExtraMenu.Parachute);
        ImGui::Checkbox("Anti Flashbang", &Config.ExtraMenu.Flash);
        PopNativeCheckboxStyle();
        EndContentChild(left);
    }
    custom::EndGroup();

    ImGui::SameLine(0.0f, 12.0f);

    custom::BeginGroup();
    {
        const ChildFrame right = BeginContentChild("##MEMORY_RIGHT", ImVec2(childWidth, childHeight));
        PushNativeCheckboxStyle();
        ImGui::Checkbox("Firerate", &Config.ExtraMenu.Fire);
        ImGui::Checkbox("Fast Dive", &Config.ExtraMenu.Diving);
        ImGui::Checkbox("Fast Reload", &Config.ExtraMenu.Reload);
        ImGui::Checkbox("Fast Scope", &Config.ExtraMenu.Scope);
        ImGui::Checkbox("Quick Switch", &Config.ExtraMenu.Switch);
        ImGui::Checkbox("Weapon Kinetic", &Config.ExtraMenu.Kinetic);
        PopNativeCheckboxStyle();
        EndContentChild(right);
    }
    custom::EndGroup();
}

inline void RenderMiscTab(float contentWidth, float contentHeight) {
    const ChildFrame misc = BeginContentChild("##MISC", ImVec2(contentWidth, contentHeight));

    static const char *changelogTabs[] = {"ADDED", "REMOVED", "FIXED"};
    static const char *changelogIcons[] = {ICON_FA_PLUS, ICON_FA_MINUS, ICON_FA_WRENCH};
    static const char *addedItems[] = {
        "Separated Weapon, Character, Deadbox, and Misc into real sidebar tabs.",
        "Added popup focus dimming so the active modal stands out from the rest of the UI.",
        "Added icons to the Info popup and PHP / Dollars columns to the Pricelist popup."
    };
    static const char *removedItems[] = {
        "Removed the old Misc skin toggle list from this page.",
        "Removed the old skin-subtab flow from the Misc page.",
        "Removed the oversized popup focus padding around the modal."
    };
    static const char *fixedItems[] = {
        "Fixed popup dimming so the sidebar, header, children, and top status containers all sit under the same backdrop.",
        "Fixed alternating row styling for the popup tables.",
        "Fixed the popup focus cutout so it hugs the window correctly."
    };

    auto drawChangelogTab = [](const char *id, const char *icon, const char *label, bool active, const ImVec2 &size) {
        const ImVec2 p = ImGui::GetCursorScreenPos();
        ImGui::InvisibleButton(id, size);
        const bool clicked = ImGui::IsItemClicked();
        const bool hovered = ImGui::IsItemHovered();
        const bool held = ImGui::IsItemActive();

        ImDrawList *drawList = ImGui::GetWindowDrawList();
        ImU32 bg = active ? IM_COL32(58, 30, 96, 245) : IM_COL32(19, 12, 34, 205);
        if (!active && hovered) bg = IM_COL32(33, 19, 54, 220);
        if (!active && held) bg = IM_COL32(45, 23, 71, 230);
        if (active && hovered) bg = IM_COL32(74, 37, 117, 250);
        if (active && held) bg = IM_COL32(49, 25, 80, 255);

        const ImU32 border = active ? IM_COL32(205, 132, 255, 220) : IM_COL32(205, 132, 255, 70);
        const ImVec2 max = p + size;
        drawList->AddRectFilled(p, max, bg, 4.0f);
        drawList->AddRect(p, max, border, 4.0f, 0, active ? 1.6f : 1.0f);

        ImFont *iconFont = F107 ? F107 : ImGui::GetFont();
        ImFont *labelFont = font::inter_semibold ? font::inter_semibold : ImGui::GetFont();
        const float iconSize = labelFont->FontSize * 0.82f;
        const float labelSize = labelFont->FontSize * 0.74f;
        const float gap = 7.0f;
        const ImVec2 iconTextSize = iconFont->CalcTextSizeA(iconSize, FLT_MAX, 0.0f, icon);
        const ImVec2 labelTextSize = labelFont->CalcTextSizeA(labelSize, FLT_MAX, 0.0f, label);
        const float contentW = iconTextSize.x + gap + labelTextSize.x;
        const float startX = p.x + (size.x - contentW) * 0.5f;
        const float centerY = p.y + size.y * 0.5f;

        drawList->AddText(iconFont, iconSize, ImVec2(startX, centerY - iconTextSize.y * 0.5f), IM_COL32(242, 232, 255, 255), icon);
        drawList->AddText(labelFont, labelSize, ImVec2(startX + iconTextSize.x + gap, centerY - labelTextSize.y * 0.5f), IM_COL32(235, 238, 245, 255), label);
        return clicked;
    };

    auto drawSectionItems = [](const char *const *items, int count) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.94f, 0.92f, 0.99f, 0.98f));
        for (int i = 0; i < count; ++i) {
            ImGui::Bullet();
            ImGui::SameLine(0.0f, 8.0f);
            ImGui::TextWrapped("%s", items[i]);
            ContentGap(2.0f);
        }
        ImGui::PopStyleColor();
    };

    const float changelogTabGap = 8.0f;
    const float changelogTabH = 40.0f;
    const float changelogAvailW = ImGui::GetContentRegionAvail().x;
    const float changelogTabW = ImMax(1.0f, (changelogAvailW - changelogTabGap * 2.0f) / 3.0f);
    for (int i = 0; i < IM_ARRAYSIZE(changelogTabs); ++i) {
        char buttonId[48] = {};
        std::snprintf(buttonId, sizeof(buttonId), "##changelog_%d", i);
        if (i > 0) {
            ImGui::SameLine(0.0f, changelogTabGap);
        }
        if (drawChangelogTab(buttonId, changelogIcons[i], changelogTabs[i], g_activeChangelogTab == i, ImVec2(changelogTabW, changelogTabH))) {
            g_activeChangelogTab = i;
        }
    }

    ContentGap(12.0f);

    const char *activeTitle = changelogTabs[g_activeChangelogTab];
    const char *activeIcon = changelogIcons[g_activeChangelogTab];
    const char *const *activeItems = fixedItems;
    int activeCount = IM_ARRAYSIZE(fixedItems);
    ImVec4 activeColor = ImVec4(0.96f, 0.84f, 0.38f, 0.98f);
    if (g_activeChangelogTab == 0) {
        activeColor = ImVec4(0.60f, 0.95f, 0.74f, 0.96f);
        activeItems = addedItems;
        activeCount = IM_ARRAYSIZE(addedItems);
    } else if (g_activeChangelogTab == 1) {
        activeColor = ImVec4(1.00f, 0.68f, 0.72f, 0.96f);
        activeItems = removedItems;
        activeCount = IM_ARRAYSIZE(removedItems);
    }

    ImFont *iconFont = F107 ? F107 : ImGui::GetFont();
    const float iconSize = ImGui::GetFontSize() * 0.96f;
    ImGui::PushFont(iconFont);
    ImGui::TextColored(activeColor, "%s", activeIcon);
    ImGui::PopFont();
    ImGui::SameLine(0.0f, 8.0f);
    ImGui::TextColored(activeColor, "%s", activeTitle);
    ImGui::SameLine(0.0f, 10.0f);
    ImGui::TextColored(ImVec4(0.78f, 0.70f, 0.92f, 0.88f), "March 10, 2026");
    ContentGap(8.0f);
    drawSectionItems(activeItems, activeCount);

    ContentGap(12.0f);
    ImGui::Separator();
    ContentGap(10.0f);
    ImFont *miscIconFont = F107 ? F107 : ImGui::GetFont();
    const ImVec4 miscTitleColor = ImVec4(0.86f, 0.88f, 0.98f, 0.96f);
    ImGui::PushFont(miscIconFont);
    ImGui::TextColored(miscTitleColor, "%s", ICON_FA_SLIDERS_H);
    ImGui::PopFont();
    ImGui::SameLine(0.0f, 8.0f);
    ImGui::TextColored(miscTitleColor, "MISC FEATURES");
    ContentGap(10.0f);

    PushNativeSliderStyle();
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::SliderFloat("Snowboard Speed", &SnowBsize, 0.0f, 100.0f, "%.1f");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::SliderFloat("Slide Distance", &SlideRange, 0.0f, 30.0f, "%.1f");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::SliderFloat("SpeedHack", &speedHackMultiplier, 0.5f, 2.0f, "%.1fx");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::SliderFloat("High Jump", &jumpHeightMultiplier, 0.5f, 5.0f, "%.2fx");
    PopNativeSliderStyle();

    EndContentChild(misc);
}

inline void RenderSettingsTab(float contentWidth, float contentHeight) {
    ImGuiStyle &style = ImGui::GetStyle();
    const float columnGap = ImClamp(contentWidth * 0.022f, 12.0f, 18.0f);
    const float rowGap = 6.0f;
    const float desiredChildWidth = 308.0f;
    const float childWidth = ImMin(desiredChildWidth, ImMax(0.0f, (contentWidth - columnGap) * 0.5f));
    const float halfHeight = ImMax(0.0f, (contentHeight - rowGap) * 0.5f);
    const float gridWidth = childWidth * 2.0f + columnGap;
    const float startX = ImGui::GetCursorPosX() + ImMax(0.0f, (contentWidth - gridWidth) * 0.5f);

    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(style.ItemSpacing.x, rowGap));

    ImGui::SetCursorPosX(startX);
    custom::BeginGroup();
    {
        const ChildFrame licenseChild = BeginContentChild("##LICENSE_INFO", ImVec2(childWidth, halfHeight));
        RenderLicenseCard();
        EndContentChild(licenseChild);

        const ChildFrame logoChild = BeginContentChild("##LOGO_SETTINGS", ImVec2(childWidth, halfHeight));
        RenderLogoCard();
        EndContentChild(logoChild);
    }
    custom::EndGroup();

    ImGui::SameLine(0.0f, columnGap);

    custom::BeginGroup();
    {
        const ChildFrame configChild = BeginContentChild("##CONFIG_MANAGEMENT", ImVec2(childWidth, halfHeight));
        RenderConfigCard();
        EndContentChild(configChild);

        const ChildFrame enhancementChild = BeginContentChild("##ENHANCEMENT", ImVec2(childWidth, halfHeight));
        RenderEnhancementCard();
        EndContentChild(enhancementChild);
    }
    custom::EndGroup();

    ImGui::PopStyleVar();
}

inline void CollapseMenu(StateRefs &state) {
    state.windowCollapsed = true;
    state.isMenuVisible = false;
    state.collapseBarLastActiveTime = ImGui::GetTime();
    state.collapseBarOpacityAnim = 1.0f;
    state.collapseBarPressAnim = 0.0f;
}

} // namespace runtime_preview_menu

