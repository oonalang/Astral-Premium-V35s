#pragma once

#include "ImGui/Call_ImGui.h"
#include "../../ImGui/imgui_settings.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>

extern ImFont* F50;

namespace font {
    extern ImFont* inter_semibold;
}

namespace ui_loading {

struct TechNode {
    ImVec2 pos;
    float angle;
    float speed;
    float pulse;
    int nodeType;
};

struct CircuitLine {
    ImVec2 start;
    ImVec2 end;
    float progress;
    float speed;
    bool active;
};

struct HexGrid {
    ImVec2 center;
    float size;
    float rotation;
    float glowIntensity;
};

static bool showLoadingAnimation = false;
static float loadingAnimationTimer = 0.0f;
static float loadingAnimationDuration = 1.55f;
static std::vector<TechNode> techNodes;
static std::vector<CircuitLine> circuitLines;
static std::vector<HexGrid> hexGrids;
static float animationTime = 0.0f;
static float rotationAngle = 0.0f;
static float pulseWave = 0.0f;
static bool seededRandom = false;

inline float EaseOutCubic(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    const float inv = 1.0f - t;
    return 1.0f - inv * inv * inv;
}

inline float EaseInOutSine(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return -(std::cos(3.14159265f * t) - 1.0f) * 0.5f;
}

inline void SeedRandomOnce() {
    if (!seededRandom) {
        std::srand((unsigned int)std::time(nullptr));
        seededRandom = true;
    }
}

inline void InitParticles(float orbitRadius) {
    SeedRandomOnce();
    techNodes.clear();
    circuitLines.clear();
    hexGrids.clear();

    const int nodeCount = 72;
    for (int i = 0; i < nodeCount; ++i) {
        TechNode node{};
        const float angle = (i / (float)nodeCount) * 2.0f * 3.14159265f;
        const float radialJitter = ((std::rand() % 100) / 100.0f - 0.5f) * orbitRadius * 0.34f;
        const float radius = orbitRadius + radialJitter;
        node.pos = ImVec2(std::cos(angle) * radius, std::sin(angle) * radius);
        node.angle = angle;
        node.speed = 0.55f + ((std::rand() % 100) / 100.0f) * 1.15f;
        node.pulse = (std::rand() % 100) / 100.0f * 6.2831853f;
        node.nodeType = std::rand() % 3;
        techNodes.push_back(node);
    }

    const int lineCount = 56;
    for (int i = 0; i < lineCount; ++i) {
        const int idxA = std::rand() % nodeCount;
        int idxB = std::rand() % nodeCount;
        if (idxA == idxB) {
            idxB = (idxB + 11) % nodeCount;
        }

        CircuitLine line{};
        line.start = techNodes[idxA].pos;
        line.end = techNodes[idxB].pos;
        line.progress = (std::rand() % 100) / 100.0f;
        line.speed = 0.45f + ((std::rand() % 100) / 100.0f) * 1.25f;
        line.active = (std::rand() % 100) < 58;
        circuitLines.push_back(line);
    }

    const int hexCount = 14;
    for (int i = 0; i < hexCount; ++i) {
        HexGrid hex{};
        const float angle = (i / (float)hexCount) * 2.0f * 3.14159265f;
        const float radius = orbitRadius * (0.48f + (i % 4) * 0.18f);
        hex.center = ImVec2(std::cos(angle) * radius, std::sin(angle) * radius);
        hex.size = orbitRadius * (0.10f + (i % 3) * 0.03f);
        hex.rotation = ((std::rand() % 360) / 180.0f) * 3.14159265f;
        hex.glowIntensity = 0.45f + ((std::rand() % 100) / 100.0f) * 0.55f;
        hexGrids.push_back(hex);
    }
}

inline void Start(float durationSeconds = 1.55f) {
    showLoadingAnimation = true;
    loadingAnimationTimer = 0.0f;
    loadingAnimationDuration = std::max(0.4f, durationSeconds);
    animationTime = 0.0f;
    rotationAngle = 0.0f;
    pulseWave = 0.0f;
    InitParticles(132.0f);
}

inline bool IsActive() {
    return showLoadingAnimation;
}

inline float GetProgress() {
    if (loadingAnimationDuration <= 0.0f) {
        return 1.0f;
    }
    return std::clamp(loadingAnimationTimer / loadingAnimationDuration, 0.0f, 1.0f);
}

inline const char* GetStageLabel(float progress) {
    if (progress < 0.34f) {
        return "VERIFYING LICENSE";
    }
    if (progress < 0.68f) {
        return "SYNCING ASTRAL MODULES";
    }
    return "PREPARING MENU";
}

inline void DrawHexRing(ImDrawList* draw, const ImVec2& center, float size, float rotation, ImU32 color, float thickness) {
    for (int i = 0; i < 6; ++i) {
        const float a1 = rotation + (i / 6.0f) * 2.0f * 3.14159265f;
        const float a2 = rotation + ((i + 1) / 6.0f) * 2.0f * 3.14159265f;
        const ImVec2 p1(center.x + std::cos(a1) * size, center.y + std::sin(a1) * size);
        const ImVec2 p2(center.x + std::cos(a2) * size, center.y + std::sin(a2) * size);
        draw->AddLine(p1, p2, color, thickness);
    }
}

inline void DrawAnimation(ImDrawList* draw, const ImVec2& center, float radius, float progress) {
    const float dt = ImGui::GetIO().DeltaTime;
    animationTime += dt;
    rotationAngle += dt * 0.85f;
    pulseWave = std::sin(animationTime * 3.25f) * 0.5f + 0.5f;

    const ImU32 accent = IM_COL32(188, 110, 255, 255);
    const ImU32 accentSoft = IM_COL32(188, 110, 255, 150);
    const ImU32 accentGlow = IM_COL32(145, 78, 220, 90);
    const ImU32 accentDark = IM_COL32(70, 22, 108, 210);
    const ImU32 accentBright = IM_COL32(248, 239, 255, 230);
    const ImU32 panelShade = IM_COL32(12, 2, 20, 210);

    for (int layer = 5; layer >= 0; --layer) {
        const float expand = radius * (0.92f + layer * 0.08f);
        const int alpha = 18 - layer * 2;
        draw->AddCircleFilled(center, expand, IM_COL32(116, 44, 184, alpha), 64);
    }
    draw->AddCircleFilled(center, radius * 0.74f, panelShade, 48);

    for (auto& hex : hexGrids) {
        hex.rotation += dt * (0.18f + hex.glowIntensity * 0.12f);
        const float pulse = 0.72f + std::sin(animationTime * 1.9f + hex.glowIntensity * 4.5f) * 0.28f;
        const ImVec2 hexCenter(center.x + hex.center.x * 0.9f, center.y + hex.center.y * 0.9f);
        DrawHexRing(draw, hexCenter, hex.size + 6.0f, hex.rotation, IM_COL32(92, 40, 146, (int)(32.0f * pulse)), 1.0f);
        DrawHexRing(draw, hexCenter, hex.size, hex.rotation, IM_COL32(188, 110, 255, (int)(88.0f * pulse)), 1.5f);
    }

    for (auto& line : circuitLines) {
        if (line.active) {
            line.progress += dt * line.speed * 0.42f;
            if (line.progress >= 1.0f) {
                line.progress = 0.0f;
                line.active = (std::rand() % 100) < 70;
            }
        } else if ((std::rand() % 1000) < 10) {
            line.active = true;
            line.progress = 0.0f;
        }

        const ImVec2 lineStart(center.x + line.start.x, center.y + line.start.y);
        const ImVec2 lineEnd(center.x + line.end.x, center.y + line.end.y);
        draw->AddLine(lineStart, lineEnd, IM_COL32(74, 26, 118, 34), 1.0f);

        if (line.active && line.progress > 0.0f) {
            const ImVec2 current(
                lineStart.x + (lineEnd.x - lineStart.x) * line.progress,
                lineStart.y + (lineEnd.y - lineStart.y) * line.progress
            );
            draw->AddLine(lineStart, current, accentGlow, 1.65f);
            draw->AddCircleFilled(current, 2.2f, accentBright, 12);
        }
    }

    for (auto& node : techNodes) {
        node.angle += dt * node.speed * 0.18f;
        node.pulse += dt * (1.4f + node.speed * 0.4f);

        const float nodeRadius = radius * 0.86f + std::sin(node.pulse) * radius * 0.08f;
        node.pos.x = std::cos(node.angle) * nodeRadius;
        node.pos.y = std::sin(node.angle) * nodeRadius;

        const ImVec2 nodePos(center.x + node.pos.x, center.y + node.pos.y);
        const float pulse = 0.75f + std::sin(node.pulse) * 0.25f;

        switch (node.nodeType) {
        case 0:
            draw->AddCircleFilled(nodePos, 2.8f * pulse, accent, 10);
            draw->AddCircle(nodePos, 5.0f * pulse, accentSoft, 16, 1.15f);
            break;
        case 1:
            draw->AddRectFilled(
                ImVec2(nodePos.x - 2.4f * pulse, nodePos.y - 2.4f * pulse),
                ImVec2(nodePos.x + 2.4f * pulse, nodePos.y + 2.4f * pulse),
                IM_COL32(224, 213, 255, 190)
            );
            break;
        default:
            draw->AddTriangleFilled(
                ImVec2(nodePos.x, nodePos.y - 3.4f * pulse),
                ImVec2(nodePos.x - 3.0f * pulse, nodePos.y + 2.2f * pulse),
                ImVec2(nodePos.x + 3.0f * pulse, nodePos.y + 2.2f * pulse),
                accentDark
            );
            break;
        }
    }

    const int segments = 76;
    const float mainArcLength = 0.72f;
    const float startAngle = rotationAngle;
    const float endAngle = startAngle + (2.0f * 3.14159265f * mainArcLength);

    for (int ring = 0; ring < 3; ++ring) {
        const float ringRadius = radius - ring * 16.0f;
        const float thickness = 3.1f - ring * 0.55f;
        const float alpha = 230.0f - ring * 60.0f;

        for (int i = 0; i < segments; ++i) {
            const float t0 = i / (float)segments;
            const float t1 = (i + 1) / (float)segments;
            const float a0 = startAngle + (endAngle - startAngle) * t0;
            const float a1 = startAngle + (endAngle - startAngle) * t1;
            const ImVec2 p0(center.x + std::cos(a0) * ringRadius, center.y + std::sin(a0) * ringRadius);
            const ImVec2 p1(center.x + std::cos(a1) * ringRadius, center.y + std::sin(a1) * ringRadius);
            const float fade = 0.18f + t0 * 0.82f;
            draw->AddLine(p0, p1, IM_COL32(188, 110, 255, (int)(alpha * fade)), thickness);
        }
    }

    const float progressRadius = radius + 24.0f;
    const float progressSweep = 2.0f * 3.14159265f * (0.1f + 0.9f * EaseInOutSine(progress));
    const float progressStart = -1.5707963f;
    for (int i = 0; i < 54; ++i) {
        const float t0 = i / 54.0f;
        const float t1 = (i + 1) / 54.0f;
        const float a0 = progressStart + progressSweep * t0;
        const float a1 = progressStart + progressSweep * t1;
        const ImVec2 p0(center.x + std::cos(a0) * progressRadius, center.y + std::sin(a0) * progressRadius);
        const ImVec2 p1(center.x + std::cos(a1) * progressRadius, center.y + std::sin(a1) * progressRadius);
        draw->AddLine(p0, p1, IM_COL32(236, 228, 255, (int)(140.0f + 90.0f * t0)), 2.2f);
    }

    for (int i = 0; i < 10; ++i) {
        const float angle = rotationAngle * 0.76f + (i / 10.0f) * 2.0f * 3.14159265f;
        const float inner = radius * 0.48f;
        const float outer = radius * (0.65f + std::sin(animationTime * 1.6f + i) * 0.04f);
        const ImVec2 p0(center.x + std::cos(angle) * inner, center.y + std::sin(angle) * inner);
        const ImVec2 p1(center.x + std::cos(angle) * outer, center.y + std::sin(angle) * outer);
        draw->AddLine(p0, p1, IM_COL32(116, 56, 176, 130), 1.35f);
    }

    const float corePulse = 0.76f + pulseWave * 0.24f;
    draw->AddCircleFilled(center, 14.0f * corePulse, IM_COL32(34, 8, 54, 240), 20);
    draw->AddCircle(center, 18.0f * corePulse, accentSoft, 24, 2.0f);
    draw->AddCircleFilled(center, 6.5f * corePulse, accentBright, 20);
}

inline bool RenderWindow(ImTextureID backgroundTexture = nullptr) {
    if (!showLoadingAnimation) {
        return false;
    }

    ImGuiIO& io = ImGui::GetIO();
    const ImVec2 viewportCenter = ImGui::GetMainViewport()->GetCenter();
    const ImVec2 panelSize(
        std::min(540.0f, io.DisplaySize.x - 48.0f),
        std::min(545.0f, io.DisplaySize.y - 72.0f)
    );

    ImGui::SetNextWindowPos(viewportCenter, ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(panelSize, ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.0f);

    bool finished = false;

    if (ImGui::Begin("##astral_loading_transition", nullptr,
                     ImGuiWindowFlags_NoBackground |
                     ImGuiWindowFlags_NoSavedSettings |
                     ImGuiWindowFlags_NoScrollbar |
                     ImGuiWindowFlags_NoTitleBar |
                     ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoCollapse |
                     ImGuiWindowFlags_NoMove))
    {
        const ImVec2 pos = ImGui::GetWindowPos();
        ImDrawList* draw = ImGui::GetWindowDrawList();

        c::DrawWindowShadow(panelSize);
        c::DrawMenuBackdrop(draw, pos, pos + panelSize, 14.0f, backgroundTexture);

        const ImVec2 innerMin = pos + ImVec2(12.0f, 12.0f);
        const ImVec2 innerMax = pos + panelSize - ImVec2(12.0f, 12.0f);
        draw->AddRectFilled(innerMin, innerMax, IM_COL32(10, 4, 18, 214), 12.0f);
        draw->AddRect(innerMin, innerMax, IM_COL32(188, 112, 255, 172), 12.0f, 0, 1.25f);

        const float progress = GetProgress();
        const ImVec2 animCenter(pos.x + panelSize.x * 0.5f, pos.y + panelSize.y * 0.46f);
        const float animRadius = std::min(panelSize.x, panelSize.y) * 0.215f;
        DrawAnimation(draw, animCenter, animRadius, progress);

        const char* title = "INITIALIZING ASTRAL";
        ImFont* titleFont = F50 ? F50 : (font::inter_semibold ? font::inter_semibold : ImGui::GetFont());
        const float titleSize = (titleFont == F50) ? 28.0f : titleFont->FontSize * 1.24f;
        const ImVec2 titleTextSize = titleFont->CalcTextSizeA(titleSize, FLT_MAX, 0.0f, title);
        draw->AddText(
            titleFont,
            titleSize,
            ImVec2(pos.x + (panelSize.x - titleTextSize.x) * 0.5f, pos.y + 44.0f),
            IM_COL32(248, 239, 255, 244),
            title
        );

        const char* stage = GetStageLabel(progress);
        ImFont* subFont = font::inter_semibold ? font::inter_semibold : ImGui::GetFont();
        const float subSize = subFont->FontSize * 0.92f;
        const ImVec2 stageSize = subFont->CalcTextSizeA(subSize, FLT_MAX, 0.0f, stage);
        draw->AddText(
            subFont,
            subSize,
            ImVec2(pos.x + (panelSize.x - stageSize.x) * 0.5f, pos.y + 86.0f),
            IM_COL32(208, 194, 232, 224),
            stage
        );

        const float progressW = panelSize.x - 120.0f;
        const float progressH = 10.0f;
        const float progressX = pos.x + (panelSize.x - progressW) * 0.5f;
        const float progressY = pos.y + panelSize.y - 78.0f;
        draw->AddRectFilled(
            ImVec2(progressX, progressY),
            ImVec2(progressX + progressW, progressY + progressH),
            IM_COL32(24, 8, 38, 214),
            progressH * 0.5f
        );
        draw->AddRectFilled(
            ImVec2(progressX, progressY),
            ImVec2(progressX + progressW * EaseOutCubic(progress), progressY + progressH),
            IM_COL32(188, 110, 255, 238),
            progressH * 0.5f
        );
        draw->AddRect(
            ImVec2(progressX, progressY),
            ImVec2(progressX + progressW, progressY + progressH),
            IM_COL32(128, 72, 188, 128),
            progressH * 0.5f,
            0,
            1.0f
        );

        char progressText[32] = {};
        std::snprintf(progressText, sizeof(progressText), "%d%%", (int)std::lround(progress * 100.0f));
        const ImVec2 progressTextSize = subFont->CalcTextSizeA(subSize, FLT_MAX, 0.0f, progressText);
        draw->AddText(
            subFont,
            subSize,
            ImVec2(pos.x + (panelSize.x - progressTextSize.x) * 0.5f, progressY + 18.0f),
            IM_COL32(245, 238, 255, 236),
            progressText
        );

        const char* helper = "Securing modules and loading interface";
        const ImVec2 helperSize = ImGui::CalcTextSize(helper);
        draw->AddText(
            ImVec2(pos.x + (panelSize.x - helperSize.x) * 0.5f, progressY + 42.0f),
            IM_COL32(176, 154, 212, 214),
            helper
        );
    }
    ImGui::End();

    loadingAnimationTimer += io.DeltaTime;
    if (loadingAnimationTimer >= loadingAnimationDuration) {
        showLoadingAnimation = false;
        loadingAnimationTimer = 0.0f;
        finished = true;
    }

    return finished;
}

} // namespace ui_loading
