#pragma once

#include "modules/Module.hpp"
#include "ui/Theme.hpp"
#include <algorithm>
#include <array>
#include <cstdio>

namespace aetherium {

namespace armor_sprites {

using Sprite16 = std::array<const char*, 16>;

inline ImU32 NetheriteColor(char ch) noexcept {
    switch (ch) {
        case 'o': return IM_COL32(0x1D, 0x18, 0x1C, 255);
        case 'b': return IM_COL32(0x26, 0x20, 0x25, 255);
        case 'd': return IM_COL32(0x36, 0x2E, 0x34, 255);
        case 'm': return IM_COL32(0x4D, 0x45, 0x4B, 255);
        case 'l': return IM_COL32(0x6A, 0x61, 0x69, 255);
        case 'h': return IM_COL32(0x82, 0x79, 0x81, 255);
        default:  return 0;
    }
}

inline ImU32 DiamondSwordColor(char ch) noexcept {
    switch (ch) {
        case 'o': return IM_COL32(0x10, 0x44, 0x42, 255);
        case 't': return IM_COL32(0x1A, 0x7C, 0x76, 255);
        case 'c': return IM_COL32(0x2A, 0xC7, 0xB8, 255);
        case 'b': return IM_COL32(0x4C, 0xF0, 0xDC, 255);
        case 'w': return IM_COL32(0x9D, 0xFF, 0xF5, 255);
        case 'k': return IM_COL32(0x49, 0x32, 0x12, 255);
        case 'g': return IM_COL32(0x6D, 0x4E, 0x1D, 255);
        case 'h': return IM_COL32(0x95, 0x6D, 0x2C, 255);
        default:  return 0;
    }
}

inline constexpr Sprite16 kHelmet = {
    "................", "................", "................", "...oooooooooo...",
    "..ohhhllllllho..", "..ohllmmmmmmlo..", "..olmmddddmmmo..", "..ommdbbbbdmmo..",
    "..ommdo..odmmo..", "..odddo..odddo..", "..odddo..odddo..", "...ooo....ooo...",
    "................", "................", "................", "................"
};

inline constexpr Sprite16 kChestplate = {
    "................", "..oooo....oooo..", ".ohlllo..ollhlo.", "oohlmmdooohmlloo",
    "ohlmmmdmmmmlmmdo", "olmmmmmmmmmmmmmo", "olmmllmmmmllmmmo", "ommmddddddddmmmo",
    ".oooommmmmmoooo.", "...olmmllmmmo...", "...olmmmmmmmo...", "...ommddddmmo...",
    "...omddddddmo...", "...obddddddbo...", "....oooooooo....", "................"
};

inline constexpr Sprite16 kLeggings = {
    "................", "..oooooooooooo..", "..ohhhllllllho..", "..olmmddddmmmo..",
    "..ommddddddmmo..", "..ommdo..odmmo..", "..ommdo..odmmo..", "..olmdo..odlmo..",
    "..ommdo..odmmo..", "..omddo..odmdo..", "..omddo..odmdo..", "..odddo..odddo..",
    "..odddo..odddo..", "..obbbo..obbbo..", "...ooo....ooo...", "................"
};

inline constexpr Sprite16 kBoots = {
    "................", "................", "................", "................",
    "..oooo....oooo..", "..ohlo....olho..", "..olmo....omlo..", "..ommo....ommo..",
    "..omdo....odmo..", ".olmdo....odmlo.", "ohlmdo....odmlho", "olmdmo....omdmlo",
    "omddmo....omddmo", "obbbbo....obbbbo", ".oooo......oooo.", "................"
};

inline constexpr Sprite16 kDiamondSword = {
    ".............ooo", "............owwo", "...........owbwo", "..........owbcwo",
    ".........owbcwo.", "........owbcwo..", ".......owbcwo...", "..oo...owbcwo...",
    ".otoo.owbcwo....", ".octtobbcwo.....", "..ottttcwo......", "..okotcco.......",
    ".ogho.oto.......", "oogo...o........", "ogho............", ".oo............."
};

inline void DrawSprite(ImDrawList* draw, const ImVec2& origin, float sizePx, const Sprite16& sprite, ImU32 (*lookup)(char)) {
    const float cell = sizePx / 16.0f;
    for (int y = 0; y < 16; ++y) {
        const char* row = sprite[y];
        for (int x = 0; x < 16; ++x) {
            const ImU32 col = lookup(row[x]);
            if (col == 0) continue;
            const ImVec2 p0(origin.x + x * cell, origin.y + y * cell);
            const ImVec2 p1(origin.x + (x + 1) * cell, origin.y + (y + 1) * cell);
            draw->AddRectFilled(p0, p1, col);
        }
    }
}

} // namespace armor_sprites

class ArmorHudModule final : public Module {
public:
    ArmorHudModule() : Module("armor_hud", "Armor HUD", "Status", ImVec2(1060.0f, 260.0f)) {}

    void OnImGuiRender(const FrameTelemetry& data, const ThemeSettings& theme, bool editMode, int snapGrid, float /*dt*/) override {
        const float width = 204.0f * scale_;
        const float rowH = 34.0f * scale_;
        const float iconSize = 24.0f * scale_;
        const ImVec2 size(width, rowH * data.armor.size() + 18.0f * scale_);
        ImDrawList* draw = ImGui::GetBackgroundDrawList();

        if (showBackground_) {
            ui::DrawObsidianCard(draw, pos_, ImVec2(pos_.x + size.x, pos_.y + size.y), theme, opacity_);
        }

        for (std::size_t i = 0; i < data.armor.size(); ++i) {
            const auto& item = data.armor[i];
            const float pct = std::clamp(static_cast<float>(item.durability) / std::max(1, item.maxDurability), 0.0f, 1.0f);
            const float y = pos_.y + 10.0f * scale_ + i * rowH;

            const ImVec2 iconOrigin(pos_.x + 12.0f * scale_, y + 2.0f * scale_);
            if (item.slotName == "Helmet") {
                armor_sprites::DrawSprite(draw, iconOrigin, iconSize, armor_sprites::kHelmet, armor_sprites::NetheriteColor);
            } else if (item.slotName == "Chestplate") {
                armor_sprites::DrawSprite(draw, iconOrigin, iconSize, armor_sprites::kChestplate, armor_sprites::NetheriteColor);
            } else if (item.slotName == "Leggings") {
                armor_sprites::DrawSprite(draw, iconOrigin, iconSize, armor_sprites::kLeggings, armor_sprites::NetheriteColor);
            } else if (item.slotName == "Boots") {
                armor_sprites::DrawSprite(draw, iconOrigin, iconSize, armor_sprites::kBoots, armor_sprites::NetheriteColor);
            } else {
                armor_sprites::DrawSprite(draw, iconOrigin, iconSize, armor_sprites::kDiamondSword, armor_sprites::DiamondSwordColor);
            }

            const float textX = pos_.x + 44.0f * scale_;
            const float barW = width - 56.0f * scale_;
            char label[48];
            std::snprintf(label, sizeof(label), "%s  %.0f%%", item.slotName.c_str(), pct * 100.0f);
            draw->AddText(ImVec2(textX, y), IM_COL32(241, 245, 249, 255), label);

            draw->AddRectFilled(ImVec2(textX, y + 18.0f * scale_), ImVec2(textX + barW, y + 22.0f * scale_), IM_COL32(148, 163, 184, 52), 4.0f);
            const ImU32 color = pct > 0.5f ? IM_COL32(79, 124, 255, 255) : (pct > 0.25f ? IM_COL32(251, 191, 36, 255) : IM_COL32(251, 113, 133, 255));
            draw->AddRectFilled(ImVec2(textX, y + 18.0f * scale_), ImVec2(textX + barW * pct, y + 22.0f * scale_), color, 4.0f);
        }

        HandleHudDrag(size, editMode, snapGrid);
    }
};

} // namespace aetherium
