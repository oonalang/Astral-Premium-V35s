#pragma once
#include "../ImGui/imgui.h"
#include "Keyboard.h"
#include <string>
#include <algorithm>
#include <map>
#include <cmath>
#include "../ImGui/imgui_settings.h"
#include "../ImGui/custom_widgets.hpp"

extern float menu[4];
extern char searchQuery[256];
extern bool showKeyboard;
extern ImFont* F50;
extern ImFont* JAAT;
namespace font {
    extern ImFont* inter_semibold;
}

const int MIN_SEARCH_LENGTH = 3;
static int skinSubTab = 0;

static float cursorBlinkTimer = 0.0f;
static bool cursorVisible = true;
static std::string activeInputID = "";

struct checkbox_state
{
    ImVec4 background, circle, text, box;
    float slow_circle;
};

enum class SkinTier {
    None,
    Mythic,
    Legendary,
    Epic
};

static SkinTier DetectSkinTier(const std::string& rawName) {
    if (rawName.find("[M]") != std::string::npos) return SkinTier::Mythic;
    if (rawName.find("[L]") != std::string::npos) return SkinTier::Legendary;
    if (rawName.find("[E]") != std::string::npos) return SkinTier::Epic;
    return SkinTier::None;
}

static std::string StripTierTag(const std::string& rawName) {
    std::string out = rawName;
    const char* tags[] = {"[M]", "[L]", "[E]", "[C]"};
    for (const char* tag : tags) {
        const std::string t(tag);
        const size_t pos = out.find(t);
        if (pos != std::string::npos) {
            out.erase(pos, t.length());
            while (!out.empty() && out.front() == ' ')
                out.erase(out.begin());
            while (!out.empty() && out.back() == ' ')
                out.pop_back();
            break;
        }
    }
    return out;
}

static bool DrawTieredSkinCheckbox(const std::string& rawLabel, bool* value) {
    if (!value) {
        return false;
    }

    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems) {
        return false;
    }

    ImGuiContext& g = *GImGui;
    const float su = c::scale;
    const float rowH = 34.0f * su;
    const float rowGap = 8.0f * su;
    const float rowW = ImMax(1.0f, ImGui::GetContentRegionAvail().x);
    const ImVec2 rowMin = ImGui::GetCursorScreenPos();
    const ImVec2 rowMax(rowMin.x + rowW, rowMin.y + rowH);

    ImGui::PushID(rawLabel.c_str());
    const ImGuiID animId = ImGui::GetID("##skin_toggle_anim");
    ImGui::InvisibleButton("##SkinToggle", ImVec2(rowW, rowH));
    const bool hovered = ImGui::IsItemHovered();
    const bool pressed = ImGui::IsItemClicked();
    if (pressed) {
        *value = !(*value);
    }
    ImGui::PopID();

    ImGuiStorage* storage = ImGui::GetStateStorage();
    const float targetT = *value ? 1.0f : 0.0f;
    float animT = storage->GetFloat(animId, targetT);
    float follow = g.IO.DeltaTime * 14.0f;
    if (follow > 1.0f) follow = 1.0f;
    animT += (targetT - animT) * follow;
    storage->SetFloat(animId, animT);

    ImDrawList* dl = ImGui::GetWindowDrawList();
    const SkinTier tier = DetectSkinTier(rawLabel);
    const std::string cleanLabel = StripTierTag(rawLabel);
    const ImU32 nameColor = IM_COL32(236, 240, 246, 255);
    ImFont* labelFont = font::inter_semibold ? font::inter_semibold : ImGui::GetFont();
    const float labelSize = labelFont->FontSize * 0.84f;

    if (hovered) {
        dl->AddRectFilled(rowMin, rowMax, IM_COL32(255, 255, 255, 8), 8.0f * su);
    }

    float textX = rowMin.x + 4.0f * su;
    if (tier != SkinTier::None) {
        const char* badgeText = "";
        ImU32 badgeBg = IM_COL32(34, 46, 41, 170);
        ImU32 badgeFg = IM_COL32(210, 226, 218, 245);

        if (tier == SkinTier::Mythic) {
            badgeText = "MYTHIC";
            badgeBg = IM_COL32(145, 30, 34, 190);
            badgeFg = IM_COL32(255, 184, 184, 250);
        } else if (tier == SkinTier::Legendary) {
            badgeText = "LEGENDARY";
            badgeBg = IM_COL32(137, 79, 16, 190);
            badgeFg = IM_COL32(255, 217, 151, 250);
        } else if (tier == SkinTier::Epic) {
            badgeText = "EPIC";
            badgeBg = IM_COL32(90, 52, 150, 190);
            badgeFg = IM_COL32(227, 196, 255, 250);
        }

        const ImVec2 badgeTextSize = labelFont->CalcTextSizeA(labelSize, FLT_MAX, 0.0f, badgeText);
        const float badgePadX = 6.0f * su;
        const float badgePadY = 2.0f * su;
        const float badgeH = badgeTextSize.y + (badgePadY * 2.0f);
        const ImVec2 badgeMin(rowMin.x, rowMin.y + (rowH - badgeH) * 0.5f);
        const ImVec2 badgeMax(badgeMin.x + badgeTextSize.x + (badgePadX * 2.0f), badgeMin.y + badgeH);

        dl->AddRectFilled(badgeMin, badgeMax, badgeBg, 4.0f * su);
        dl->AddText(labelFont, labelSize, ImVec2(badgeMin.x + badgePadX, badgeMin.y + badgePadY), badgeFg, badgeText);
        textX = badgeMax.x + 8.0f * su;
    }

    const ImVec2 nameSize = labelFont->CalcTextSizeA(labelSize, FLT_MAX, 0.0f, cleanLabel.c_str());
    const float nameY = rowMin.y + (rowH - nameSize.y) * 0.5f;
    dl->AddText(labelFont, labelSize, ImVec2(textX, nameY), hovered ? IM_COL32(240, 232, 248, 255) : nameColor, cleanLabel.c_str());

    ImFont* statusFont = F50 ? F50 : labelFont;
    const float statusSize = (statusFont == F50) ? 13.5f * su : (labelFont->FontSize * 0.84f);
    const char* statusText = *value ? "ON" : "OFF";
    const ImVec2 statusSizeVec = statusFont->CalcTextSizeA(statusSize, FLT_MAX, 0.0f, statusText);
    const int offR = 144, offG = 144, offB = 150;
    const int onR = 188, onG = 110, onB = 255;
    const int statusR = (int)(offR + (onR - offR) * animT);
    const int statusG = (int)(offG + (onG - offG) * animT);
    const int statusB = (int)(offB + (onB - offB) * animT);
    dl->AddText(
        statusFont,
        statusSize,
        ImVec2(rowMax.x - 10.0f * su - statusSizeVec.x, rowMin.y + (rowH - statusSizeVec.y) * 0.5f),
        IM_COL32(statusR, statusG, statusB, hovered ? 255 : 236),
        statusText
    );

    ImGui::SetCursorScreenPos(ImVec2(rowMin.x, rowMax.y + rowGap));

    return pressed;
}

namespace ImGui {
    bool AstralInput(const char* label, char* buf, size_t buf_size, const ImVec2& size = ImVec2(0, 0)) {
        ImGuiWindow* window = GetCurrentWindow();
        if (window->SkipItems)
            return false;

        ImGuiContext& g = *GImGui;
        ImGuiIO& io = g.IO;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = window->GetID(label);

        ImVec2 pos = window->DC.CursorPos;
        ImVec2 inputSize = size;
        if (inputSize.x <= 0.0f)
            inputSize.x = GetContentRegionAvail().x;
        if (inputSize.y <= 0.0f)
            inputSize.y = 50.0f;

        ImRect bb(pos, ImVec2(pos.x + inputSize.x, pos.y + inputSize.y));
        ItemSize(bb, style.FramePadding.y);
        if (!ItemAdd(bb, id))
            return false;

        bool hovered, held;
        ButtonBehavior(bb, id, &hovered, &held);
        bool clicked = hovered && IsMouseClicked(0);
        bool isActive = (g.ActiveId == id);

        if (clicked) {
            SetActiveID(id, window);
            SetFocusID(id, window);
            FocusWindow(window);
            activeInputID = label;
        }

        if (isActive) {
            cursorBlinkTimer += io.DeltaTime;
            if (cursorBlinkTimer >= 1.0f) {
                cursorBlinkTimer = 0.0f;
                cursorVisible = !cursorVisible;
            }
        } else {
            cursorBlinkTimer = 0.0f;
            cursorVisible = true;
        }

        ImU32 bgColor = GetColorU32(isActive ? c::elements::background_hovered : hovered ? c::button::background_hovered : c::widget::background);
        ImU32 borderColor = GetColorU32(isActive ? c::accent : c::button::outline);

        ImDrawList* draw_list = window->DrawList;

        draw_list->AddRectFilled(bb.Min, bb.Max, bgColor, 4.0f);
        draw_list->AddRect(bb.Min, bb.Max, borderColor, 4.0f, 0, 1.0f);

        std::string text = buf;
        ImVec2 textPos = ImVec2(bb.Min.x + 15.0f, bb.Min.y + (inputSize.y - GetFontSize()) * 0.5f);

        PushClipRect(ImVec2(bb.Min.x + 10.0f, bb.Min.y), ImVec2(bb.Max.x - 10.0f, bb.Max.y), true);

        if (text.empty() && !isActive) {
            ImVec4 hintColor = c::text::text_hov;
            hintColor.w *= 0.70f;
            draw_list->AddText(textPos, GetColorU32(hintColor), "Type here...");
        } else {
            draw_list->AddText(textPos, GetColorU32(c::text::text_active), text.c_str());

            if (isActive && cursorVisible) {
                ImVec2 textSize = CalcTextSize(text.c_str());
                float cursorX = textPos.x + textSize.x + 2.0f;
                float cursorY1 = textPos.y;
                float cursorY2 = textPos.y + GetFontSize();
                draw_list->AddLine(ImVec2(cursorX, cursorY1), ImVec2(cursorX, cursorY2),
                    GetColorU32(c::text::text_active), 2.0f);
            }
        }

        PopClipRect();

        if (isActive) {
            float animProgress = fmod(cursorBlinkTimer, 1.0f);
            float lineWidth = bb.GetWidth() * 0.3f;
            float lineStart = bb.Min.x + (bb.GetWidth() - lineWidth) * 0.5f;
            float lineEnd = lineStart + lineWidth;

            float alpha = 1.0f - animProgress;
            if (animProgress > 0.5f) {
                alpha = (1.0f - animProgress) * 2.0f;
            } else {
                alpha = animProgress * 2.0f;
            }

            ImVec4 lineColorF = c::accent;
            lineColorF.w = alpha;
            ImU32 lineColor = GetColorU32(lineColorF);
            draw_list->AddLine(ImVec2(lineStart, bb.Max.y - 2.0f),
                ImVec2(lineEnd, bb.Max.y - 2.0f),
                lineColor, 3.0f);
        }

        return false;
    }

    bool CheckboxFullWidth(const char* label, bool* v)
    {
        return custom::Checkbox(label, v);
    }
    
}

inline void RenderSkinCategoryContent(int categoryIndex, bool drawSubTabs = false) {
    ImGui::BeginChild("SkinContent", ImVec2(0, 0));

    ImGui::Dummy(ImVec2(0, 8 * c::scale));

    int activeSkinCategory = categoryIndex;
    if (drawSubTabs) {
        const float tabSpacing = 8.0f * c::scale;
        const float tabHeight = 34.0f * c::scale;
        const float tabWidth = ImMax(32.0f, (ImGui::GetContentRegionAvail().x - tabSpacing * 3.0f) / 4.0f);

        ImFont* subTabFont = font::inter_semibold;
        if (!subTabFont)
            subTabFont = F50;
        if (!subTabFont)
        {
            ImGuiIO& io = ImGui::GetIO();
            subTabFont = io.FontDefault;
        }

        if (subTabFont) ImGui::PushFont(subTabFont);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(tabSpacing, tabSpacing));
        if (custom::Page(skinSubTab == 0, "Weapon", ImVec2(tabWidth, tabHeight), false, false)) skinSubTab = 0;
        ImGui::SameLine();
        if (custom::Page(skinSubTab == 1, "Character", ImVec2(tabWidth, tabHeight), false, false)) skinSubTab = 1;
        ImGui::SameLine();
        if (custom::Page(skinSubTab == 2, "Deadbox", ImVec2(tabWidth, tabHeight), false, false)) skinSubTab = 2;
        ImGui::SameLine();
        if (custom::Page(skinSubTab == 3, "DropPlane", ImVec2(tabWidth, tabHeight), false, false)) skinSubTab = 3;
        ImGui::PopStyleVar();
        if (subTabFont) ImGui::PopFont();
        activeSkinCategory = skinSubTab;
    }

    ImGui::Indent(10.0f);

    ImGui::TextColored(c::text::text_active, "Search:");
    ImGui::SetNextItemWidth(-30.0f);

    static bool wasInputActive = false;

    if (ImGui::AstralInput("##Search", searchQuery, IM_ARRAYSIZE(searchQuery), ImVec2(-30.0f, 50))) {
    }

    bool isInputClicked = ImGui::IsItemClicked();
    bool isInputActive = ImGui::IsItemActive();
    bool isInputHovered = ImGui::IsItemHovered();

    if (isInputClicked || (!wasInputActive && isInputActive)) {
        showKeyboard = true;
    }

    if (showKeyboard && !isInputActive && !isInputHovered && ImGui::IsMouseClicked(0)) {
        ImGuiIO& io = ImGui::GetIO();
        float screenHeight = io.DisplaySize.y;
        float keyboardHeight = screenHeight * 0.60f;
        if (ImGui::GetMousePos().y < screenHeight - keyboardHeight) {
            showKeyboard = false;
        }
    }

    wasInputActive = isInputActive;

    
    custom::Separator_line();
    

    ImGui::Unindent(30.0f);

    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8, 4));
    ImGui::Indent(20.0f);

    std::string searchLower = ToLower(searchQuery);
    int searchLength = searchLower.length();
    const bool isSkinDataLoading =
        (activeSkinCategory == 0 && itemData.empty()) ||
        (activeSkinCategory == 1 && charData.empty()) ||
        (activeSkinCategory == 2 && deadboxF.empty()) ||
        (activeSkinCategory == 3 && dropplane.empty());

    if (isSkinDataLoading) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.78f, 0.70f, 0.92f, 1.0f));
        ImGui::TextWrapped("Skin data is still loading. Open the related game inventory once and wait a moment.");
        ImGui::PopStyleColor();
    } else if (searchLength < MIN_SEARCH_LENGTH) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.6f, 0.6f, 0.6f, 1.0f));
        ImGui::TextWrapped("Enter at least %d characters to search...", MIN_SEARCH_LENGTH);
        ImGui::PopStyleColor();
    } else {
        bool foundResults = false;

        if (activeSkinCategory == 0) {
            for (const auto& getitem : itemData) {
                std::string itemNameLower = ToLower(getitem.itemName);

                if (itemNameLower.find(searchLower) == std::string::npos) {
                    continue;
                }

                foundResults = true;

                DrawTieredSkinCheckbox(getitem.itemName, &sBool[getitem.itemName]);
                custom::Separator_line();

                if (sBool[getitem.itemName]) {
                    for (auto item : itemInventoryInstance) {
                        if (!item) continue;
                        item2Fields = (Item2InventoryFields*) ((uintptr_t) item + 0x20);
                        if (item2Fields->ItemID == getitem.Item2Inventory[0] || item2Fields->ItemID == getitem.Item2Inventory[3]) {
                            item2Fields->WeaponAssetGroupID = getitem.Item2Inventory[1];
                            item2Fields->WeaponIconID = getitem.Item2Inventory[2];
                        }
                    }

                    for (auto conf : weaponConfInstance) {
                        if (!conf) continue;
                        weaponconfFields = (WeaponConfFields*) ((uintptr_t) conf + 0x20);

                        if (getitem.WeaponConf[0] == weaponconfFields->ID || getitem.Item2Inventory[3] == weaponconfFields->ID) {
                            weaponconfFields->ColorID = getitem.WeaponConf[1];
                            weaponconfFields->DefWeaponSkinID = getitem.WeaponConf[2];
                            weaponconfFields->DefaultKillBrocast = getitem.WeaponConf[3];
                        }
                    }

                    for (auto extra : weaponExtraInstance) {
                        if (!extra) continue;
                        weaponextraFields = (WeaponConfExtraFields*) ((uintptr_t) extra + 0x10);

                        if (weaponextraFields->ID == getitem.WeaponExtra[0] || weaponextraFields->ID == getitem.WeaponConf[2]) {
                            if (getitem.itemName.find("[M]") != std::string::npos) {
                                weaponextraFields->DefaultMythicArmor = getitem.WeaponExtra[1];
                                weaponextraFields->DefaultMythicSig = getitem.WeaponExtra[2];
                            }

                            weaponextraFields->DefaultDeadReplayEffectId = getitem.WeaponExtra[3];
                            weaponextraFields->DefaultKillEffectId = getitem.WeaponExtra[4];
                        }
                    }

                    for (auto asset : weaponAssetGroupInstance) {
                        if (!asset) continue;
                        weaponAssetFields = (WeaponAssetGroupFields*) ((uintptr_t) asset + 0x40);

                        if (weaponAssetFields->Id == getitem.WeaponAsset[0]) {
                            if (getitem.WeaponAsset[1] / 10 == getitem.WeaponAsset[2] / 10 && getitem.WeaponAsset[1] > 0) {
                                weaponAssetFields->FireEffectGroupID = getitem.WeaponAsset[1];
                            }
                        }
                    }

                    for (auto itemResource : itemResourceConfigInstance) {
                        if (!itemResource) continue;
                        itemFields = (ItemResourceFields*) ((uintptr_t) itemResource + 0x10);

                        if (itemFields->ID == getitem.Item2Inventory[0]) {
                            itemFields->FxAssetID = getitem.ItemResInt[0];
                            itemFields->InventoryModelID = getitem.ItemResInt[1];
                            itemFields->ModelAssetIDRaw = getitem.ItemResInt[2];

                            itemFields->UIMiniSpriteName = getitem.ItemRes[0];
                            itemFields->UISmallSpriteName = getitem.ItemRes[1];
                            itemFields->UISpriteName = getitem.ItemRes[2];
                            itemFields->UISquareSpriteName = getitem.ItemRes[3];
                        }
                    }
                }
            }

            if (!foundResults) {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.8f, 0.4f, 0.4f, 1.0f));
                ImGui::TextWrapped("No results found for '%s'", searchQuery);
                ImGui::PopStyleColor();
            }
        } else if (activeSkinCategory == 1) {
            if (!charData.empty()) {
                for (const auto& getchar : charData) {
                    std::string itemNameLower = ToLower(getchar.charName);

                    if (itemNameLower.find(searchLower) == std::string::npos) {
                        continue;
                    }

                    foundResults = true;
                    DrawTieredSkinCheckbox(getchar.charName, &sBool[getchar.charName]);
                    custom::Separator_line();

                    if (sBool[getchar.charName]) {
                        if (CharacterModelConfigInstance.size() > 0
                            && itemResourceConfigInstance.size() > 0
                            && RoleConfConfigInstance.size() > 0
                            && RolePackConfConfigInstance.size() > 0
                            && BRDeadboxSkinConfigInstance.size() > 0) {

                            for (auto charModel : CharacterModelConfigInstance) {
                                if (!charModel) continue;
                                characterfields = (CharacterModelFields *) ((uintptr_t) charModel + 0x10);

                                auto Trait = characterfields->Traitor1P;
                                if (Trait == 710001101) {
                                    characterfields->BRBagModel = getchar.charModel[0];
                                    characterfields->BRHeadModel = getchar.charModel[1];
                                    characterfields->BRLobby = getchar.charModel[2];
                                    characterfields->BRModel = getchar.charModel[3];
                                    characterfields->BindEffect1P = getchar.charModel[4];
                                    characterfields->ChangeClipEffect1P = getchar.charModel[5];
                                    characterfields->DefaultModelID = getchar.charModel[6];
                                    characterfields->Guarder1P = getchar.charModel[7];
                                    characterfields->Guarder3P = getchar.charModel[8];
                                    characterfields->GuarderBagModel = getchar.charModel[9];
                                    characterfields->GuarderHeadModel = getchar.charModel[10];
                                    characterfields->GuarderLobby = getchar.charModel[11];
                                }
                            }

                            for (auto itemRes : itemResourceConfigInstance) {
                                if (!itemRes) continue;
                                itemFields = (ItemResourceFields*) ((uintptr_t) itemRes + 0x10);

                                if (itemFields->ID == 100301208) {
                                    itemFields->FxAssetID = getchar.charRes[0];
                                    itemFields->InventoryModelID = getchar.charRes[1];
                                    itemFields->ModelAssetIDRaw = getchar.charRes[2];

                                    itemFields->UIMiniSpriteName = getchar.charRes2[0];
                                    itemFields->UISmallSpriteName = getchar.charRes2[1];
                                    itemFields->UISpriteName = getchar.charRes2[2];
                                    itemFields->UISquareSpriteName = getchar.charRes2[3];
                                }
                            }

                            for (auto roles : RoleConfConfigInstance) {
                                if (!roles) continue;
                                RoleConfFields *roleF = (RoleConfFields*)((uintptr_t) roles + 0x14);

                                if (roleF->ID == 100301208) {
                                    roleF->roleLeftArmID = getchar.charRole[0];
                                    roleF->roleFinalSuitID = getchar.charRole[1];
                                    roleF->roleBasicHologramID = getchar.charRole[2];
                                    roleF->ColorID = getchar.charRole[3];
                                    roleF->ColorSubID = getchar.charRole[4];
                                    roleF->ShowRare = getchar.charRole[5];
                                    roleF->RoleLvGroupID = getchar.charRole[6];
                                    roleF->RolePackID = getchar.charRole[7];
                                }
                            }

                            for (auto pack : RolePackConfConfigInstance) {
                                if (!pack) continue;
                                packfields = (RolePackFields*)((uintptr_t) pack + 0x10);
                                if (packfields->RolePackID == getchar.charPack[0] - 1) {
                                    if (packfields->LoadingFrame != 0 && packfields->LobbySceneType != 0) {
                                        packfields->LoadingFrame = getchar.charPack[1];
                                    }
                                }
                            }
                        }
                    }
                }

                if (!foundResults) {
                    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.8f, 0.4f, 0.4f, 1.0f));
                    ImGui::TextWrapped("No results found for '%s'", searchQuery);
                    ImGui::PopStyleColor();
                }
            }
        } else if (activeSkinCategory == 2) {
            if (deadboxF.size() > 0) {
                for (const auto& deadx : deadboxF) {
                    std::string itemNameLower = ToLower(deadx.deadname);

                    if (itemNameLower.find(searchLower) == std::string::npos) {
                        continue;
                    }

                    foundResults = true;
                    DrawTieredSkinCheckbox(deadx.deadname, &sBool[deadx.deadname]);
                    custom::Separator_line();

                    if (sBool[deadx.deadname]) {
                        if (CharacterModelConfigInstance.size() > 0) {
                            for (auto deadID : BRDeadboxSkinConfigInstance) {
                                if (!deadID) continue;
                                deadboxFields = (BRDeadboxSkinFields*) ((uintptr_t) deadID + 0x10);

                                if (deadboxFields->ID == 180300004) {
                                    deadboxFields->ColorID = deadx.dead[0];
                                    deadboxFields->DeadBoxEffectAsset = deadx.dead[1];
                                    deadboxFields->Flag = deadx.dead[2];
                                    deadboxFields->FlagAsset = deadx.dead[3];
                                    deadboxFields->ModelAsset3P = deadx.dead[4];
                                    deadboxFields->ModelAssetUI = deadx.dead[5];
                                }
                            }
                        }
                    }
                }

                if (!foundResults) {
                    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.8f, 0.4f, 0.4f, 1.0f));
                    ImGui::TextWrapped("No results found for '%s'", searchQuery);
                    ImGui::PopStyleColor();
                }
            }
        } else if (activeSkinCategory == 3) {
            if (dropplane.size() > 0) {
                for (const auto& planex : dropplane) {
                    std::string itemNameLower = ToLower(planex.planename);

                    if (itemNameLower.find(searchLower) == std::string::npos) {
                        continue;
                    }

                    foundResults = true;
                    DrawTieredSkinCheckbox(planex.planename, &sBool[planex.planename]);
                    custom::Separator_line();

                    if (sBool[planex.planename]) {
                        if (BRDropPlaneSkinConfigInstance.size() > 0) {
                            for (auto planeID : BRDropPlaneSkinConfigInstance) {
                                if (!planeID) continue;
                                dropplaneFields = (BRDropPlaneSkinFields*) ((uintptr_t) planeID + 0x10);

                                if (dropplaneFields->ID == 0) {
                                    dropplaneFields->ColorID = planex.plane[0];
                                    dropplaneFields->ModelAsset1P = planex.plane[1];
                                    dropplaneFields->ModelAsset3P = planex.plane[2];
                                    dropplaneFields->ModelAssetCutScene = planex.plane[3];
                                    dropplaneFields->ModelAssetUI = planex.plane[4];
                                    dropplaneFields->Priority = planex.plane[5];
                                }
                            }
                        }
                    }
                }

                if (!foundResults) {
                    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.8f, 0.4f, 0.4f, 1.0f));
                    ImGui::TextWrapped("No results found for '%s'", searchQuery);
                    ImGui::PopStyleColor();
                }
            } else {
                ImGui::TextWrapped("Goto [Safehouse] > [Arsenal] > [Operators] -> [Find operators with Transport Plane]");
            }
        }
    }

    ImGui::Unindent(20.0f);
    ImGui::PopStyleVar();

    ImGui::EndChild();

    if (showKeyboard) {
        RenderVirtualKeyboard("##VirtualKeyboard", searchQuery, IM_ARRAYSIZE(searchQuery), &showKeyboard);
    }
}

inline void RenderTab4Content() {
    RenderSkinCategoryContent(skinSubTab, true);
}
