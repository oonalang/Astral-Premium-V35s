#include "Includes/Logger.h"
#include "Includes/Macros.h"
#include "Includes/obfuscate.h"
#include "Includes/Utils.h"
#include "ImGui/Call_ImGui.h"
#include "IL2CppSDKGenerator/BasicStructs/Call_BasicStructs.h"
#include "IL2CppSDKGenerator/IL2Cpp/Call_IL2Cpp.h"
#include "Hacks/Hacks.h"
#include "IL2CppSDKGenerator/KittyMemory/MemoryPatch.h"
#include "foxcheats/include/ScanEngine.hpp"

#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <string>
#include <cstring>
#include <jni.h>
#include <pthread.h>
#include <stdio.h>
#include <android/log.h>
#include <iostream>
#include <fstream>
#include <sstream>

#include "oxorany/source/oxorany.h"
#include "oxorany/source/oxorany.cpp"
#include "oxorany/source/oxorany_include.h"

#include "ctorHook/ConstructorHook.hpp"
#include "ctorHook/ctorOffset.h"

#include "System/Hooks/Feats.h"

#include "System/Core/FileUtils.h"
#include "System/Core/ConfigManager.h"
#include "System/Core/Bypass.h"

#include "System/UI/GuestAccount.h"
#include "System/UI/SearchFunction.h"

#include "System/UI/TextureLoader.h"
#include "System/UI/SkinTab.h"
#include "System/UI/SettingsTab.h"
#include "System/UI/Keyboard.h"
#include "System/UI/LoadingAnimation.h"
#include "System/UI/Logo.h"
#include "System/Texture/main.h"
#include "IMAGE/astral.h"

#include "AstralPrtctn/StrEnc.h"
#include "AstralPrtctn/json.hpp"
#include "AstralPrtctn/md5.h"
#include "AstralPrtctn/AntiHook.h"
#include "curl/curl.h"
#include "xhook.h"
#include "Includes/Jni_Stuff.h"

#include "ImGui/runtime_preview.h"

#include "FTools/Iconcpp.h"
#include "Fonts/fonts.h"
#include "Fonts/SPECIAL.h"

class _BYTE;
class _BOOL4;
class _BOOL8;
class _WORD;
class _DWORD;
class _QWORD;

#define CREATE_COLOR(r, g, b, a) new float[4] {(float)(r) / 255.0f, (float)(g) / 255.0f, (float)(b) / 255.0f, (float)(a) / 255.0f}
bool ClearDisplay = false;
bool ShowFPS;
bool SnowB = false;
float SnowBsize = 0.0f;
bool isSpeedHackEnabled = false;
float speedHackMultiplier = 1.0f;
bool isJumpAdjustmentEnabled = false;
float jumpHeightMultiplier = 1.0f;
bool RedWallhackShow = false;
char logintext[4096];
float menu[4] = {118.0f / 255.0f, 187.0f / 255.0f, 117.0f / 255.0f, 1.0f};

float g_LastLogoOpacity = 1.0f;
float g_LastLogoSize = 1.0f;
int g_LogoHideDelayFrames = 0;
int g_LogoHideDelay = 40;

#define _BYTE uint8_t
#define _WORD  uint8_t
#define _DWORD uint64_t
#define _QWORD uint64_t
#define _BOOL4 uint8_t

#include <fstream>
using namespace std;

#include <Substrate/SubstrateHook.h>
#include <Substrate/CydiaSubstrate.h>

ImFont* F50 = nullptr;
ImFont* F107 = nullptr;
ImFont* SOCIAL = nullptr;
ImFont* Bold = nullptr;
JavaVM* VM = nullptr;

namespace font {
    ImFont* icomoon_logo = nullptr;
    ImFont* inter_semibold = nullptr;
    ImFont* icomoon_page = nullptr;
}

static int g_GlWidth, g_GlHeight;
static bool g_App = false;

struct My_Patches
{
    MemoryPatch A1;
} Patches;

float AVIWA = 119.167f;
static ImVec4 colorshadow = ImVec4(ImColor(118, 187, 117));

bool wallh;
bool NoSmoke, nosmoke = false;
bool showKeyboard = false;
bool active = false;
float AimSmooth = 1.0f;

struct sRegion
{
    uintptr_t start, end;
};

std::chrono::steady_clock::time_point appStartTime = std::chrono::steady_clock::now();

std::string FormatTimeDuration(std::chrono::steady_clock::duration duration)
{
    auto hours = std::chrono::duration_cast<std::chrono::hours>(duration).count();
    auto minutes = std::chrono::duration_cast<std::chrono::minutes>(duration % std::chrono::hours(1)).count();
    auto seconds = std::chrono::duration_cast<std::chrono::seconds>(duration % std::chrono::minutes(1)).count();
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%02d:%02d:%02d", (int)hours, (int)minutes, (int)seconds);
    return std::string(buffer);
}

static bool windowCollapsed = false;
static double collapseBarLastActiveTime = 0.0;
static float collapseBarOpacityAnim = 1.0f;
static float collapseBarPressAnim = 0.0f;
static float uncollapseOpenAnim = 1.0f;
static bool dark = true;
static float tabAlpha = 0.0f;
static float tabAdd = 0.0f;
static int page = 1;
static int activeTab = 1;
bool g_LogoPreviewMode = false;
static bool isLogin = false;
static std::string err;
static std::string storedKey = "";
static char s[256];
static bool g_LoginTextLoaded = false;


std::vector<sRegion> trapRegions;
uintptr_t address = 0;
std::string md5(std::string s);
uintptr_t g_il2cpp;
static bool isMenuVisible = true;

int TABG = 1;

void RenderFloatingInfo(ImDrawList* draw, float screenWidth, float screenHeight)
{
    if (Config.ExtraMenu.ClearDisplay) return;

    auto now = std::chrono::system_clock::now();
    std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
    std::tm* localTime = std::localtime(&currentTime);

    char dateStr[64], timeStr[64];
    strftime(dateStr, sizeof(dateStr), "%B %d, %Y", localTime);
    strftime(timeStr, sizeof(timeStr), "%I:%M %p", localTime);

    for (char* p = dateStr; *p; p++) *p = toupper(*p);
    for (char* p = timeStr; *p; p++) *p = toupper(*p);

    auto currentDuration = std::chrono::steady_clock::now() - appStartTime;
    std::string playTime = FormatTimeDuration(currentDuration);
    for (char& c : playTime) c = toupper(c);

    const float boxW = 214.0f * c::scale;
    const float boxH = 96.0f * c::scale;
    const float padding = 22.0f * c::scale;
    const float boxX = padding;
    const float boxY = screenHeight - padding - boxH;
    const float boxRight = boxX + boxW;
    const float boxBottom = boxY + boxH;
    const float lineSpacing = 17.0f * c::scale;
    const float textStartX = boxX + 12.0f * c::scale;
    const float startY = boxY + 12.0f * c::scale;
    const ImU32 bgColor = IM_COL32(0, 0, 0, 80);
    const ImU32 accentColor = IM_COL32(188, 110, 255, 228);

    auto drawTextWithSpacing = [&](const char* text, ImVec2 pos, ImColor color)
    {
        float xOffset = 0.0f;
        float charSpacing = 1.2f * c::scale;
        for (int i = 0; text[i] != '\0'; i++)
        {
            char c[2] = { text[i], '\0' };
            draw->AddText(font::inter_semibold, 13.0f * c::scale, ImVec2(pos.x + xOffset, pos.y), color, c);
            xOffset += font::inter_semibold->CalcTextSizeA(13.0f * c::scale, FLT_MAX, 0.0f, c).x + charSpacing;
        }
    };

    char line2[128], line3[64], line4[64];
    snprintf(line2, sizeof(line2), "DATE : %s", dateStr);
    snprintf(line3, sizeof(line3), "TIME : %s", timeStr);
    snprintf(line4, sizeof(line4), "PLAYING TIME : %s", playTime.c_str());

    if (!font::inter_semibold) return;

    ImColor gold(188, 110, 255, 228);
    ImColor white(255, 255, 255, 255);

    draw->AddRectFilled(ImVec2(boxX, boxY), ImVec2(boxRight, boxBottom), bgColor);

    const float cornerLen = 19.0f * c::scale;
    const float thickness = 1.6f * c::scale;
    draw->AddLine(ImVec2(boxX, boxY), ImVec2(boxX + cornerLen, boxY), accentColor, thickness);
    draw->AddLine(ImVec2(boxRight - cornerLen, boxY), ImVec2(boxRight, boxY), accentColor, thickness);
    draw->AddLine(ImVec2(boxX, boxBottom), ImVec2(boxX + cornerLen, boxBottom), accentColor, thickness);
    draw->AddLine(ImVec2(boxRight - cornerLen, boxBottom), ImVec2(boxRight, boxBottom), accentColor, thickness);
    draw->AddLine(ImVec2(boxX, boxY), ImVec2(boxX, boxY + cornerLen), accentColor, thickness);
    draw->AddLine(ImVec2(boxX, boxBottom - cornerLen), ImVec2(boxX, boxBottom), accentColor, thickness);
    draw->AddLine(ImVec2(boxRight, boxY), ImVec2(boxRight, boxY + cornerLen), accentColor, thickness);
    draw->AddLine(ImVec2(boxRight, boxBottom - cornerLen), ImVec2(boxRight, boxBottom), accentColor, thickness);

    drawTextWithSpacing("Garena 1.6.54 - V3", ImVec2(textStartX, startY), gold);
    drawTextWithSpacing(line2, ImVec2(textStartX, startY + lineSpacing), white);
    drawTextWithSpacing(line3, ImVec2(textStartX, startY + lineSpacing * 2), white);
    drawTextWithSpacing(line4, ImVec2(textStartX, startY + lineSpacing * 3), white);
}

EGLBoolean (*old_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface);
EGLBoolean hook_eglSwapBuffers(EGLDisplay dpy, EGLSurface surface)
{
    eglQuerySurface(dpy, surface, EGL_WIDTH, &g_GlWidth);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &g_GlHeight);

    if (!g_App)
    {
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = NULL;
        io.LogFilename = NULL;
        io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
        io.MouseDoubleClickTime = 0.3f;
        io.MouseDragThreshold = 2.f;
        ImGui_ImplOpenGL3_Init("#version 300 es");

        ImFontConfig icomoon_logo_config;
        icomoon_logo_config.MergeMode = false;
        icomoon_logo_config.PixelSnapH = true;
        icomoon_logo_config.FontDataOwnedByAtlas = false;
        font::icomoon_logo = io.Fonts->AddFontFromMemoryTTF(
            (void*)icomoon_page,
            sizeof(icomoon_page),
            20.f,
            &icomoon_logo_config
        );

        ImFontConfig inter_config;
        inter_config.MergeMode = false;
        inter_config.PixelSnapH = true;
        inter_config.FontDataOwnedByAtlas = false;
        font::inter_semibold = io.Fonts->AddFontFromMemoryTTF(
            (void*)inter_semibold,
            sizeof(inter_semibold),
            16.f,
            &inter_config
        );

        ImFontConfig page_config;
        page_config.MergeMode = false;
        page_config.PixelSnapH = true;
        page_config.FontDataOwnedByAtlas = false;
        font::icomoon_page = io.Fonts->AddFontFromMemoryTTF(
            (void*)icomoon_page,
            sizeof(icomoon_page),
            18.f,
            &page_config
        );

        static const ImWchar icons_ranges[] = { 0xe000, 0xf8ff, 0 };
        ImFontConfig iconsConfig;
        iconsConfig.MergeMode = true;
        iconsConfig.PixelSnapH = true;
        iconsConfig.OversampleH = 2.5f;
        iconsConfig.OversampleV = 2.5f;
        iconsConfig.FontDataOwnedByAtlas = false;
        F107 = io.Fonts->AddFontFromMemoryCompressedTTF(
            (void*)font_awesome_data1,
            (int)font_awesome_size1,
            25.0f,
            &iconsConfig,
            icons_ranges
        );
        F50 = io.Fonts->AddFontFromMemoryTTF((void *)F50_data, F50_size, 30.0f, NULL, io.Fonts->GetGlyphRangesDefault());
        if (!F107) {
            F107 = font::inter_semibold;
        }
        if (font::inter_semibold) {
            io.FontDefault = font::inter_semibold;
        }
        io.Fonts->Build();
        
        ImGui_ImplOpenGL3_CreateFontsTexture();

        memset(&Config, 0, sizeof(sConfig));

        Config.sColorsESPPLAYER.LinePLAYER = CREATE_COLOR(255, 0, 0, 255);
        Config.sColorsESPPLAYER.BoxPLAYER = CREATE_COLOR(255, 0, 0, 255);
        Config.sColorsESPPLAYER.NamePLAYER = CREATE_COLOR(255, 0, 0, 255);
        Config.sColorsESPPLAYER.DistancePLAYER = CREATE_COLOR(255, 0, 0, 255);
        Config.sColorsESPPLAYER.HealthPLAYER = CREATE_COLOR(255, 0, 0, 255);
        Config.sColorsESPPLAYER.SkeletonPLAYER = CREATE_COLOR(255, 0, 0, 255);
        Config.sColorsESPBOT.LineBOT = CREATE_COLOR(0, 255, 0, 180);
        Config.sColorsESPBOT.BoxBOT = CREATE_COLOR(0, 255, 0, 180);
        Config.sColorsESPBOT.NameBOT = CREATE_COLOR(0, 255, 0, 180);
        Config.sColorsESPBOT.HealthBOT = CREATE_COLOR(0, 255, 0, 180);
        Config.sColorsESPBOT.DistanceBOT = CREATE_COLOR(0, 255, 0, 180);
        Config.sColorsESPBOT.SkeletonBOT = CREATE_COLOR(0, 255, 0, 180);
        Config.sColorsESPOTHERS.PovOTHERS = CREATE_COLOR(225, 0, 0, 180);

        Config.Aim.AimAssistSize = 35.0f;
        Config.Aim.Cross = 45.0f;
        Config.Aim.Target = EAimTarget::Heads;
        Config.Aim.Trigger = EAimTrigger::None;
        Config.Aim.By = EAim::Distance;

        Config.Bline = 2.0f;
        Config.Bbox = 2.0f;
        Config.Pline = 2.0f;
        Config.Pbox = 2.0f;

        g_App = true;
    }

    ImGuiIO *io = &ImGui::GetIO();
    screenWidth = (float)g_GlWidth;
    screenHeight = (float)g_GlHeight;
    io->DisplaySize = ImVec2((float)g_GlWidth, (float)g_GlHeight);
    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();

    ImDrawList *draw = ImGui::GetBackgroundDrawList();

    DrawESP(ImGui::GetBackgroundDrawList(), screenWidth, screenHeight, get_dpi());
    RenderFloatingInfo(draw, screenWidth, screenHeight);

    if (windowCollapsed)
    {
        static ImVec2 collapsedLogoPos = ImVec2(-1, -1);
        static bool collapsedPosInitialized = false;
        static bool collapsedWasDragging = false;
        static ImVec2 collapsedDragLastMousePos = ImVec2(0.0f, 0.0f);
        static float collapsedDragDistance = 0.0f;
        const float collapsedAlphaSetting = ImClamp(GetLogoOpacity(), 0.0f, 1.0f);
        const float collapsedScaleSetting = ImClamp(GetLogoSizeMultiplier(), 0.1f, 2.0f);
        const float pill_w = 158.0f * c::scale * collapsedScaleSetting;
        const float pill_h = 60.0f * c::scale * collapsedScaleSetting;
        float line_w = pill_w;
        float click_h = pill_h;

        if (!collapsedPosInitialized)
        {
            ImVec2 vp = ImGui::GetMainViewport()->Pos;
            collapsedLogoPos = ImVec2(vp.x + 10.0f * c::scale, vp.y + 10.0f * c::scale);
            collapsedPosInitialized = true;
        }

        collapseBarOpacityAnim = 1.0f;

        ImGui::SetNextWindowPos(collapsedLogoPos, ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(line_w, click_h), ImGuiCond_Always);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0, 0, 0, 0));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);

        auto getCollapsedTouchPos = [&]() -> ImVec2
        {
            ImVec2 currentMousePos = ImGui::GetIO().MousePos;
            if (Class_Input_get_touchCount != 0 && Class_Input_get_mousePosition != 0 && Config.ImGuiMenu.thiz != 0)
            {
                auto Input_get_touchCount = (int (*)())(Class_Input_get_touchCount);
                if (Input_get_touchCount() > 0)
                {
                    auto Input_get_mousePosition = (Vector3(*)(uintptr_t))(Class_Input_get_mousePosition);
                    Vector3 pos = Input_get_mousePosition(Config.ImGuiMenu.thiz);
                    currentMousePos = ImVec2(pos.x, get_height() - pos.y);
                }
            }
            return currentMousePos;
        };

        if (ImGui::Begin("##indicator", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoSavedSettings))
        {
            ImVec2 windowPos = ImGui::GetWindowPos();
            ImGui::SetCursorPos(ImVec2(0, 0));
            ImGui::InvisibleButton("##restoreclick", ImVec2(line_w, click_h));

            bool barHovered = ImGui::IsItemHovered();
            bool barHeld = ImGui::IsItemActive();
            collapseBarPressAnim = ImLerp(collapseBarPressAnim, barHeld ? 1.0f : 0.0f, ImGui::GetIO().DeltaTime * 18.0f);

            if (ImGui::IsItemActivated())
            {
                collapsedWasDragging = false;
                collapsedDragDistance = 0.0f;
                collapsedDragLastMousePos = getCollapsedTouchPos();
            }

            if (ImGui::IsItemActive())
            {
                ImVec2 currentMousePos = getCollapsedTouchPos();
                ImVec2 delta = ImVec2(currentMousePos.x - collapsedDragLastMousePos.x, currentMousePos.y - collapsedDragLastMousePos.y);
                collapsedLogoPos.x += delta.x;
                collapsedLogoPos.y += delta.y;
                collapsedDragDistance += sqrtf((delta.x * delta.x) + (delta.y * delta.y));
                collapsedDragLastMousePos = currentMousePos;

                if (collapsedDragDistance > (6.0f * c::scale))
                {
                    collapsedWasDragging = true;
                }
            }

            if (ImGui::IsItemDeactivated())
            {
                if (!collapsedWasDragging && windowCollapsed)
                {
                    windowCollapsed = false;
                    isMenuVisible = true;
                    uncollapseOpenAnim = 0.0f;
                }
                collapsedWasDragging = false;
                collapsedDragDistance = 0.0f;
            }

            float drawAlpha = ImClamp(collapseBarOpacityAnim * collapsedAlphaSetting, 0.0f, 1.0f);
            ImDrawList* indicatorDraw = ImGui::GetWindowDrawList();
            indicatorDraw->AddRectFilled(
                windowPos,
                ImVec2(windowPos.x + line_w, windowPos.y + click_h),
                IM_COL32(14, 0, 24, (int)(110.0f * drawAlpha)),
                click_h * 0.5f
            );

            GLuint collapsedLogo = LoadAstralTexture(astral_data, sizeof(astral_data));
            const float logoPad = 6.0f * c::scale * collapsedScaleSetting;
            const float logoSize = 48.0f * c::scale * collapsedScaleSetting;
            const ImVec2 logoMin(windowPos.x + logoPad, windowPos.y + (click_h - logoSize) * 0.5f);
            const ImVec2 logoMax(logoMin.x + logoSize, logoMin.y + logoSize);
            if (collapsedLogo != 0) {
                indicatorDraw->AddImageRounded(
                    (ImTextureID)(intptr_t)collapsedLogo,
                    logoMin,
                    logoMax,
                    ImVec2(0.0f, 0.0f),
                    ImVec2(1.0f, 1.0f),
                    IM_COL32(255, 255, 255, (int)(255.0f * drawAlpha)),
                    logoSize * 0.5f
                );
            }

            char fpsText[32] = {};
            std::snprintf(fpsText, sizeof(fpsText), "%d FPS", (int)std::lround(ImGui::GetIO().Framerate));
            ImFont* fpsFont = F50 ? F50 : (font::inter_semibold ? font::inter_semibold : ImGui::GetFont());
            const float fpsSize = ((fpsFont == F50) ? (16.0f * c::scale) : (18.0f * c::scale)) * collapsedScaleSetting;
            const ImVec2 fpsSizeVec = fpsFont->CalcTextSizeA(fpsSize, FLT_MAX, 0.0f, fpsText);
            indicatorDraw->AddText(
                fpsFont,
                fpsSize,
                ImVec2(logoMax.x + 14.0f * c::scale * collapsedScaleSetting, windowPos.y + (click_h - fpsSizeVec.y) * 0.5f),
                IM_COL32(245, 241, 255, (int)(250.0f * drawAlpha)),
                fpsText
            );
        }
        ImGui::End();
        ImGui::PopStyleColor(2);
        ImGui::PopStyleVar(3);
    }

    if (isMenuVisible && !windowCollapsed)
    {
        if (!g_LoginTextLoaded && VM != nullptr)
        {
            if (LoadTextFromFile() && logintext[0] != '\0')
            {
                strncpy(s, logintext, sizeof(s) - 1);
                s[sizeof(s) - 1] = '\0';
                g_LoginTextLoaded = true;
            }
        }

        runtime_preview_menu::EnsureTexturesLoaded();
        c::ApplyTheme();

        ImVec2 viewportCenter = ImGui::GetMainViewport()->GetCenter();
        ImVec2 displaySize = ImGui::GetIO().DisplaySize;
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));

        if (!isLogin && !ui_loading::IsActive())
        {
            ImGui::SetNextWindowPos(viewportCenter, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
            ImGui::SetNextWindowSize(ImVec2(500, 530), ImGuiCond_Always);
            ImGui::SetNextWindowBgAlpha(0.0f);
            
            if (ImGui::Begin(OBFUSCATE("Login Menu"), nullptr, ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse))
            {
                const ImVec2 pos = ImGui::GetWindowPos();
                ImDrawList* draw = ImGui::GetWindowDrawList();

                const ImVec2 login_size = ImVec2(500, 530);
                const float outerRounding = 8.0f;
                const float innerInset = 10.0f;
                const float innerRounding = 10.0f;
                c::DrawWindowShadow(login_size);
                c::DrawMenuBackdrop(draw, pos, pos + login_size, outerRounding, (ImTextureID)(intptr_t)runtime_preview_menu::g_menuBackground.id);
                draw->AddRectFilled(
                    pos + ImVec2(innerInset, innerInset),
                    pos + login_size - ImVec2(innerInset, innerInset),
                    IM_COL32(18, 10, 35, 210),
                    innerRounding
                );
                draw->AddRect(
                    pos + ImVec2(innerInset, innerInset),
                    pos + login_size - ImVec2(innerInset, innerInset),
                    IM_COL32(188, 112, 255, 185),
                    innerRounding,
                    0,
                    1.5f
                );

                {
                    const char* titleText = "ASTRAL V35";
                    const float titleSize = 40.0f;
                    ImVec2 textSize = F50 ? F50->CalcTextSizeA(titleSize, FLT_MAX, 0.0f, titleText) : ImGui::CalcTextSize(titleText);
                    float titleX = pos.x + (500.0f - textSize.x) * 0.5f;
                    float titleY = pos.y + 74.0f;
                    if (F50)
                        draw->AddText(F50, titleSize, ImVec2(titleX, titleY), IM_COL32(248, 236, 255, 245), titleText);
                    else
                        draw->AddText(ImVec2(titleX, titleY), IM_COL32(248, 236, 255, 245), titleText);
                }

                {
                    const char* helperLine1 = "Paste your key or type it manually";
                    const char* helperLine2 = "to continue.";
                    ImVec2 line1Size = ImGui::CalcTextSize(helperLine1);
                    ImVec2 line2Size = ImGui::CalcTextSize(helperLine2);
                    draw->AddText(
                        ImVec2(pos.x + (login_size.x - line1Size.x) * 0.5f, pos.y + 142.0f),
                        IM_COL32(210, 210, 224, 230),
                        helperLine1
                    );
                    draw->AddText(
                        ImVec2(pos.x + (login_size.x - line2Size.x) * 0.5f, pos.y + 162.0f),
                        IM_COL32(210, 210, 224, 230),
                        helperLine2
                    );
                }

                const float inputWidth = 440.0f;
                const float inputHeight = 56.0f;
                const float inputX = (login_size.x - inputWidth) * 0.5f;
                ImGui::SetCursorPos(ImVec2(inputX, 198.0f));
                ImGui::AstralInput("##key_login", s, sizeof(s), ImVec2(inputWidth, inputHeight));
                bool loginInputClicked = ImGui::IsItemClicked();
                bool loginInputActive = ImGui::IsItemActive();
                bool loginInputHovered = ImGui::IsItemHovered();

                if (loginInputClicked || loginInputActive)
                    showKeyboard = true;

                if (showKeyboard && !loginInputActive && !loginInputHovered && ImGui::IsMouseClicked(0))
                {
                    ImGuiIO& io = ImGui::GetIO();
                    float screenHeight = io.DisplaySize.y;
                    float keyboardHeight = screenHeight * 0.60f;
                    if (ImGui::GetMousePos().y < screenHeight - keyboardHeight)
                        showKeyboard = false;
                }
                
                float pasteButtonWidth = 440.0f;
                float pasteButtonX = (500 - pasteButtonWidth) / 2.0f;
                ImGui::SetCursorPos(ImVec2(pasteButtonX, 274.0f));
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.30f, 0.16f, 0.48f, 0.90f));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.36f, 0.20f, 0.56f, 0.96f));
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.40f, 0.24f, 0.62f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.74f, 0.44f, 1.0f, 0.88f));
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.98f, 0.95f, 1.0f, 1.0f));
                ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
                ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
                if (F50) ImGui::PushFont(F50);
                if (ImGui::Button("PASTE", ImVec2(pasteButtonWidth, 58.0f)))
                {
                    auto key = getClipboard();
                    strncpy(s, key.c_str(), sizeof(s) - 1);
                    s[sizeof(s) - 1] = '\0';
                }
                if (F50) ImGui::PopFont();
                ImGui::PopStyleVar(2);
                ImGui::PopStyleColor(5);
                
                float loginButtonWidth = 300.0f;
                float loginButtonX = (500 - loginButtonWidth) / 2.0f;
                ImGui::SetCursorPos(ImVec2(loginButtonX, 348.0f));
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.30f, 0.16f, 0.48f, 0.90f));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.36f, 0.20f, 0.56f, 0.96f));
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.40f, 0.24f, 0.62f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.74f, 0.44f, 1.0f, 0.88f));
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.98f, 0.95f, 1.0f, 1.0f));
                ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
                ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
                if (F50) ImGui::PushFont(F50);
                if (ImGui::Button("LOGIN", ImVec2(loginButtonWidth, 58.0f)))
                {
                    err = Login(s);
                    if (err == "OK")
                    {
                        showKeyboard = false;
                        strncpy(logintext, s, sizeof(logintext) - 1);
                        logintext[sizeof(logintext) - 1] = '\0';
                        SaveLoginTextToFile(s);
                        g_LoginTextLoaded = true;
                        err.clear();
                        ui_loading::Start();
                    }
                }
                if (F50) ImGui::PopFont();
                ImGui::PopStyleVar(2);
                ImGui::PopStyleColor(5);
            
                if (!err.empty() && err != "OK")
                {
                    ImGui::SetCursorPos(ImVec2(52, 424.0f));
                    ImGui::TextColored(ImColor(255, 90, 90, 255), "Error: %s", err.c_str());
                }

                if (showKeyboard)
                    RenderVirtualKeyboard("##VirtualKeyboardLogin", s, sizeof(s), &showKeyboard);
            }
            ImGui::End();
        }
        else if (!isLogin && ui_loading::IsActive())
        {
            if (ui_loading::RenderWindow((ImTextureID)(intptr_t)runtime_preview_menu::g_menuBackground.id))
            {
                isLogin = true;
            }
        }
        else
        {
            uncollapseOpenAnim = ImClamp(uncollapseOpenAnim + ImGui::GetIO().DeltaTime * 5.0f, 0.0f, 1.0f);
            float openEase = uncollapseOpenAnim * uncollapseOpenAnim * (3.0f - 2.0f * uncollapseOpenAnim);
            float openAlpha = 0.2f + 0.8f * openEase;
            ImGui::PushStyleVar(ImGuiStyleVar_Alpha, openAlpha);

            ImVec2 mainWindowSize = ImVec2(868.f, 618.f);
            mainWindowSize.x = ImMin(mainWindowSize.x, displaySize.x);
            mainWindowSize.y = ImMin(mainWindowSize.y, displaySize.y);
            ImGui::SetNextWindowPos(viewportCenter, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
            ImGui::SetNextWindowSize(mainWindowSize, ImGuiCond_Always);

            ImGui::Begin("@Sovereign_astral", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus);
            {
                runtime_preview_menu::StateRefs runtimeState{
                    dark,
                    tabAlpha,
                    tabAdd,
                    page,
                    activeTab,
                    windowCollapsed,
                    isMenuVisible,
                    collapseBarLastActiveTime,
                    collapseBarOpacityAnim,
                    collapseBarPressAnim
                };
                {
                    using namespace runtime_preview_menu;

                    EnsureTexturesLoaded();

                    ImVec2 menuSize = ImGui::GetWindowSize();
                    c::DrawWindowShadow(menuSize);

                    ImGuiStyle *style = &ImGui::GetStyle();
                    c::ApplyMainWindowStyle(*style);
                    c::UpdateTheme(runtimeState.dark, menu, ImGui::GetIO().DeltaTime);
                    c::ApplyTheme();

                    ImDrawList *drawList = ImGui::GetWindowDrawList();
                    ImDrawList *overlayDrawList = ImGui::GetForegroundDrawList();
                    const ImVec2 pos = ImGui::GetWindowPos();
                    const ImVec2 region = menuSize;
                    const float outerRounding = 12.0f;
                    c::DrawMenuBackdrop(drawList, pos, pos + region, outerRounding, (ImTextureID)(intptr_t)g_menuBackground.id);

                    ImFont *topNameFont = F50 ? F50 : (font::inter_semibold ? font::inter_semibold : ImGui::GetFont());
                    ImFont *topInfoFont = font::inter_semibold ? font::inter_semibold : ImGui::GetFont();
                    const float topNameFontSize = (topNameFont == F50) ? 16.0f : (topNameFont->FontSize * 0.92f);
                    const float topInfoFontSize = topInfoFont->FontSize * 0.80f;
                    const std::string topNameText = "ASTRAL PREMIUM V35";
                    const std::string topExpiryText = BuildExpiryLabel();
                    const std::string topFpsText = BuildFpsLabel();
                    const float topChipH = 40.0f;
                    const float topChipGap = 10.0f;
                    const float topChipPadX = 18.0f;
                    const float topNamePreferredW = ImMax(258.0f, topNameFont->CalcTextSizeA(topNameFontSize, FLT_MAX, 0.0f, topNameText.c_str()).x + topChipPadX * 2.0f);
                    const float topExpiryPreferredW = ImMax(154.0f, topInfoFont->CalcTextSizeA(topInfoFontSize, FLT_MAX, 0.0f, topExpiryText.c_str()).x + topChipPadX * 2.0f);
                    const float topFpsPreferredW = ImMax(102.0f, topInfoFont->CalcTextSizeA(topInfoFontSize, FLT_MAX, 0.0f, topFpsText.c_str()).x + topChipPadX * 2.0f);
                    const float topChipsContentW = ImMax(1.0f, region.x - topChipGap * 2.0f);
                    const float topChipsPreferredW = topNamePreferredW + topExpiryPreferredW + topFpsPreferredW;
                    const float topNameW = topChipsContentW * (topNamePreferredW / topChipsPreferredW);
                    const float topExpiryW = topChipsContentW * (topExpiryPreferredW / topChipsPreferredW);
                    const float topFpsW = ImMax(1.0f, topChipsContentW - topNameW - topExpiryW);
                    const float topChipsY = ImMax(8.0f, pos.y - topChipH - 12.0f);
                    DrawTopContainer(overlayDrawList, ImVec2(pos.x, topChipsY), ImVec2(topNameW, topChipH), topNameText.c_str(), topNameFont, topNameFontSize);
                    DrawTopContainer(overlayDrawList, ImVec2(pos.x + topNameW + topChipGap, topChipsY), ImVec2(topExpiryW, topChipH), topExpiryText.c_str(), topInfoFont, topInfoFontSize);
                    DrawTopContainer(overlayDrawList, ImVec2(pos.x + topNameW + topChipGap + topExpiryW + topChipGap, topChipsY), ImVec2(topFpsW, topChipH), topFpsText.c_str(), topInfoFont, topInfoFontSize);

                    const float outerPad = 18.0f;
                    const float sidebarW = 178.0f;
                    const float sidebarItemH = 48.0f;
                    const float sidebarGap = 10.0f;
                    const float headerH = 76.0f;
                    const float contentPad = 4.0f;
                    const float dualChildGap = 12.0f;
                    const float contentGapBelowHeader = 12.0f;

                    const ImVec2 bodyMin(pos.x + outerPad, pos.y + outerPad);
                    const ImVec2 bodyMax(pos.x + region.x - outerPad, pos.y + region.y - outerPad);
                    const ImVec2 sidebarMin = bodyMin;
                    const ImVec2 sidebarMax(sidebarMin.x + sidebarW, bodyMax.y);
                    const ImVec2 contentMin(sidebarMax.x + contentPad, bodyMin.y);
                    const ImVec2 contentMax(bodyMax.x, bodyMax.y);

                    drawList->AddRectFilled(sidebarMin, sidebarMax, IM_COL32(14, 0, 24, 200), 12.0f);
                    drawList->AddRect(sidebarMin, sidebarMax, IM_COL32(188, 110, 255, 156), 12.0f, 0, 1.0f);

                    const char *tabLabels[] = {"VISUAL", "AIMBOT", "MEMORY", "WEAPON", "CHARACTER", "DEADBOX", "MISC", "SETTINGS"};
                    const Texture *tabIcons[] = {
                        &g_tabVisual,
                        &g_tabAimbot,
                        &g_tabMemory,
                        &g_tabWeapon,
                        &g_tabCharacter,
                        &g_tabDeadbox,
                        &g_tabMisc,
                        &g_tabSettings
                    };

                    const float sidebarTopInset = 35.0f;
                    const float sidebarStartY = sidebarMin.y + sidebarTopInset;
                    const float sidebarTabX = sidebarMin.x + 12.0f;
                    for (int i = 0; i < IM_ARRAYSIZE(tabLabels); ++i) {
                        char buttonId[40] = {};
                        std::snprintf(buttonId, sizeof(buttonId), "##sidebar_%d", i);
                        ImGui::SetCursorScreenPos(ImVec2(sidebarTabX, sidebarStartY + i * (sidebarItemH + sidebarGap)));
                        if (DrawSidebarButton(buttonId, tabLabels[i], *tabIcons[i], runtimeState.page == (i + 1), ImVec2(sidebarW - 24.0f, sidebarItemH))) {
                            runtimeState.page = i + 1;
                        }
                    }

                    runtimeState.tabAlpha = ImClamp(
                        runtimeState.tabAlpha + (4.0f * ImGui::GetIO().DeltaTime * (runtimeState.page == runtimeState.activeTab ? 1.0f : -1.0f)),
                        0.0f,
                        1.0f
                    );
                    if (runtimeState.tabAlpha == 0.0f && runtimeState.tabAdd == 0.0f) {
                        runtimeState.activeTab = runtimeState.page;
                    }

                    const int headerTab = runtimeState.page;
                    const char *headerTitle = "VISUAL HELPER";
                    if (headerTab == 2) headerTitle = "ASSIST CONTROL";
                    else if (headerTab == 3) headerTitle = "MEMORY TOOLKIT";
                    else if (headerTab == 4) headerTitle = "WEAPON SKINS";
                    else if (headerTab == 5) headerTitle = "CHARACTER SKINS";
                    else if (headerTab == 6) headerTitle = "DEADBOX SKINS";
                    else if (headerTab == 7) headerTitle = "MISC";
                    else if (headerTab == 8) headerTitle = "SETTINGS";

                    const ImVec2 contentHeaderMin(contentMin.x + 14.0f, contentMin.y);
                    const ImVec2 contentHeaderMax(contentMax.x, contentHeaderMin.y + headerH);
                    drawList->AddRectFilled(contentHeaderMin, contentHeaderMax, IM_COL32(14, 0, 28, 200), 11.0f);
                    drawList->AddRect(contentHeaderMin, contentHeaderMax, IM_COL32(219, 156, 255, 170), 11.0f, 0, 1.0f);

                    const ImVec2 headerActionSize(55.0f, 55.0f);
                    const float headerActionGap = 8.0f;
                    const float headerActionY = contentHeaderMin.y + (headerH - headerActionSize.y) * 0.5f;
                    const float headerActionX = contentHeaderMax.x - headerActionSize.x - 14.0f;
                    const float firstHeaderActionX = headerActionX - (headerActionSize.x + headerActionGap) * 2.0f;
                    const float headerDragRight = firstHeaderActionX - 10.0f;
                    HandleHeaderDragZone(
                        "##header_drag_zone",
                        ImVec2(contentHeaderMin.x, contentHeaderMin.y),
                        ImVec2(ImMax(1.0f, headerDragRight - contentHeaderMin.x), headerH)
                    );

                    ImFont *headerFont = F50 ? F50 : (font::inter_semibold ? font::inter_semibold : ImGui::GetFont());
                    const float headerTitleSize = (headerFont == F50) ? 26.0f : 18.0f;
                    float headerTextX = contentHeaderMin.x + 18.0f;
                    const Texture *headerTabIcon = (headerTab >= 1 && headerTab <= IM_ARRAYSIZE(tabIcons)) ? tabIcons[headerTab - 1] : nullptr;
                    const ImVec2 headerTitleTextSize = headerFont->CalcTextSizeA(headerTitleSize, FLT_MAX, 0.0f, headerTitle);
                    if (headerTabIcon != nullptr && headerTabIcon->id != 0) {
                        const float headerIconSize = 55.0f;
                        const ImVec2 headerIconMin(contentHeaderMin.x + 18.0f, contentHeaderMin.y + (headerH - headerIconSize) * 0.5f);
                        const ImVec2 headerIconMax(headerIconMin.x + headerIconSize, headerIconMin.y + headerIconSize);
                        drawList->AddImage((ImTextureID)(intptr_t)headerTabIcon->id, headerIconMin, headerIconMax, ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f), IM_COL32(246, 238, 255, 255));
                        headerTextX = headerIconMax.x + 16.0f;
                    }
                    drawList->AddText(headerFont, headerTitleSize, ImVec2(headerTextX, contentHeaderMin.y + (headerH - headerTitleTextSize.y) * 0.5f), IM_COL32(246, 240, 255, 255), headerTitle);

                    ImGui::SetCursorScreenPos(ImVec2(firstHeaderActionX, headerActionY));
                    if (DrawHeaderImageButton("##info_button", g_headerInfo, headerActionSize, ICON_FA_INFO_CIRCLE, "i")) {
                        g_infoPopupRequested = true;
                    }

                    ImGui::SetCursorScreenPos(ImVec2(headerActionX - (headerActionSize.x + headerActionGap), headerActionY));
                    if (DrawHeaderImageButton("##pricelist_button", g_headerPriceList, headerActionSize, ICON_FA_LIST_ALT, "=")) {
                        g_priceListPopupRequested = true;
                    }

                    ImGui::SetCursorScreenPos(ImVec2(headerActionX, headerActionY));
                    if (DrawHeaderImageButton("##hide_button", g_headerExit, headerActionSize, ICON_FA_POWER_OFF, "X")) {
                        CollapseMenu(runtimeState);
                    }

                    ImGui::SetCursorScreenPos(ImVec2(contentHeaderMin.x, contentHeaderMax.y + contentGapBelowHeader));
                    const ImVec2 contentHostSize(contentHeaderMax.x - contentHeaderMin.x, contentMax.y - contentHeaderMax.y - contentGapBelowHeader);
                    ImGui::BeginChild("##RuntimeContentHost", contentHostSize, false, ImGuiWindowFlags_NoBackground);

                    const bool pushedContentFont = (font::inter_semibold != nullptr);
                    if (pushedContentFont) {
                        ImGui::PushFont(font::inter_semibold);
                    }

                    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, runtimeState.tabAlpha * style->Alpha);

                    const ImVec2 contentRegion = ImGui::GetContentRegionAvail();
                    const float childHeight = ImMax(0.0f, contentRegion.y);
                    const float childWidth = ImMax(0.0f, (contentRegion.x - dualChildGap) * 0.5f);

                    if (runtimeState.activeTab == 1) {
                        RenderEspTab(childWidth, childHeight);
                    } else if (runtimeState.activeTab == 2) {
                        RenderAimTab(childWidth, childHeight);
                    } else if (runtimeState.activeTab == 3) {
                        RenderMemoryTab(childWidth, childHeight);
                    } else if (runtimeState.activeTab == 4) {
                        const ChildFrame weapon = BeginContentChild("##WEAPON_SKINS", ImVec2(contentRegion.x, childHeight));
                        RenderSkinCategoryContent(0, false);
                        EndContentChild(weapon);
                    } else if (runtimeState.activeTab == 5) {
                        const ChildFrame character = BeginContentChild("##CHARACTER_SKINS", ImVec2(contentRegion.x, childHeight));
                        RenderSkinCategoryContent(1, false);
                        EndContentChild(character);
                    } else if (runtimeState.activeTab == 6) {
                        const ChildFrame deadbox = BeginContentChild("##DEADBOX_SKINS", ImVec2(contentRegion.x, childHeight));
                        RenderSkinCategoryContent(2, false);
                        EndContentChild(deadbox);
                    } else if (runtimeState.activeTab == 7) {
                        RenderMiscTab(contentRegion.x, childHeight);
                    } else if (runtimeState.activeTab == 8) {
                        RenderSettingsTab(contentRegion.x, contentRegion.y);
                    }

                    ImGui::PopStyleVar();
                    if (pushedContentFont) {
                        ImGui::PopFont();
                    }
                    ImGui::EndChild();

                    ResetPopupFocusWindow();
                    RenderInfoPopupModal();
                    RenderPriceListPopupModal();
                    DrawPopupBackdropFocusLayer(ImGui::GetForegroundDrawList());
                }

                if (Config.ExtraMenu.WallHack) {
                    Patches.A1.Modify();
                } else {
                    Patches.A1.Restore();
                }
            }
            ImGui::End();
            ImGui::PopStyleVar();
        }

        ImGui::PopStyleVar();
    }

    auto Input_get_touchCount = (int (*)())(Class_Input_get_touchCount);
    if (Input_get_touchCount() > 0)
    {
        auto Input_GetTouch = (Touch(*)(uintptr_t, int))(Class_Input_GetTouch);
        auto Input_get_mousePosition = (Vector3(*)(uintptr_t))(Class_Input_get_mousePosition);
        switch (Input_GetTouch(Config.ImGuiMenu.thiz, 0).m_Phase)
        {
            case TouchPhase::Began:
            case TouchPhase::Stationary:
                io->MouseDown[0] = true;
                io->MousePos = ImVec2(Input_get_mousePosition(Config.ImGuiMenu.thiz).x, get_height() - Input_get_mousePosition(Config.ImGuiMenu.thiz).y);
                break;
            case TouchPhase::Ended:
            case TouchPhase::Canceled:
                io->MouseDown[0] = false;
                break;
            case TouchPhase::Moved:
                io->MousePos = ImVec2(Input_get_mousePosition(Config.ImGuiMenu.thiz).x, get_height() - Input_get_mousePosition(Config.ImGuiMenu.thiz).y);
                break;
            default:
                break;
        }
    }

    ImGui::EndFrame();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    return old_eglSwapBuffers(dpy, surface);
}

size_t hook_strlen(const char *thread)
{
    if (strstr(thread, "eglSwapBuffers"))
    {
    }
    return strlen(thread);
}

void Init_Thread2()
{
    InitializeProtection();
}

void Init_SwapHook()
{
}

void Init_Thread()
{
    while (!m_unity)
    {
        m_unity = Tools::GetBaseAddress("libunity.so");
        sleep(1);
    }
    LOGI("libunity.so: %p", m_unity);
    UpdateAllOffset();

    MemoryPatch::createWithHex("libunity.so", 0x88B7390, "00 00 80 D2 C0 03 5F D6").Modify();
    MemoryPatch::createWithHex("libunity.so", 0x5721A70, "00 00 80 D2 C0 03 5F D6").Modify();

    Patches.A1 = MemoryPatch::createWithHex("libunity.so", 0xA50B0C0, "1F 20 03 D5 E0 03 13 AA");

    DobbyHook((void *)getAbsoluteAddress("libunity.so", 0xAF45A74), (void *)&WeaponFireComponent_Instant_CreateBulletLine, (void **)&oWeaponFireComponent_Instant_CreateBulletLine);
    DobbyHook((void *)getAbsoluteAddress("libunity.so", 0xAF51838), (void *)&WeaponFireComponent_Instant_CreateBulletProjectile, (void **)&oWeaponFireComponent_Instant_CreateBulletProjectile);

    InitializeAllHooks();

    auto swapBuffers = ((uintptr_t)DobbySymbolResolver(OBFUSCATE("libunity.so"), OBFUSCATE("eglSwapBuffers")));
    KittyMemory::ProtectAddr((void *)swapBuffers, sizeof(swapBuffers), PROT_READ | PROT_WRITE | PROT_EXEC);
    xhook_enable_debug(0);
    xhook_register(OBFUSCATE(".*libunity\\.so$"), OBFUSCATE("eglSwapBuffers"), (void*)hook_eglSwapBuffers, (void**)&old_eglSwapBuffers);
    if (xhook_refresh(0) == 0) {
        xhook_clear();
    }
}

__attribute__((constructor))
void lib_main()
{
    pthread_t t;
    pthread_create(&t, 0, BP_TH, 0);
}

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void* reserved)
{
    jvm = vm;
    VM = vm;
    
    std::thread(Init_SwapHook).detach();
    std::thread(Init_Thread).detach();
    std::thread(Init_Thread2).detach();
    pthread_t t1, t2, t3;
    
    pthread_create(&t2, 0, SuperThread, 0);

    return JNI_VERSION_1_6;
}

