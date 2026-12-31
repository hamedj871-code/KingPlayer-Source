// KingPlayer palette: deep black, royal purple, glass-white and gold.
#pragma once

#include "../render/renderer.h"

namespace theme {

// Deep obsidian surfaces with subtle blue lift.
inline const Color BASE_100 = rgb(0x030305);
inline const Color BASE_200 = rgb(0x111016);
inline const Color BASE_300 = rgb(0x24152F);
inline const Color BASE_CONTENT = rgb(0xFFFFFF);
inline const Color BASE_CONTENT_MUTED = rgb(0xFFFFFF, 0.72f);

// Sapphire focus, ruby secondary accents, and metallic gold highlights.
inline const Color PRIMARY = rgb(0x8B35D6);
inline const Color PRIMARY_CONTENT = rgb(0xFFFFFF);
inline const Color SECONDARY = rgb(0xB45BEB);
inline const Color ACCENT = rgb(0xE8B94F);
inline const Color ACCENT_CONTENT = BASE_100;
inline const Color WARNING = rgb(0xF0C45A);
inline const Color ERROR = rgb(0xFF6678);

// Everything is drawn at the base sizes in docs/DESIGN.md x the UI scale:
// 15% larger by default (reads better on a TV), times the percentage chosen
// in Settings. It changes live, so sizes are computed when used.
constexpr float BASE_SCALE = 1.15f;
constexpr int UI_SCALE_MIN = 80, UI_SCALE_MAX = 130, UI_SCALE_STEP = 5;
inline float ui_scale_value = BASE_SCALE;
inline float S(float v) { return v * ui_scale_value; }
int ui_scale_percent();
void set_ui_scale(int percent);
void load_ui_scale();

// Typography (1920x1080 canvas)
inline int size_page_header() { return (int)S(48); }
inline int size_section_header() { return (int)S(32); }
inline int size_card_title() { return (int)S(24); }
inline int size_body() { return (int)S(20); }
inline int size_small() { return (int)S(16); }
constexpr int SIZE_SUBTITLE = (int)(42 * BASE_SCALE);

inline float radius_field() { return S(12); }
inline float radius_box() { return S(24); }
inline float radius_selector() { return S(99); }
inline float focus_ring() { return S(4); }

constexpr float FOCUS_SCALE = 1.1f;
constexpr float FOCUS_DURATION = 0.15f;
constexpr float ALPHA_UNFOCUSED = 0.6f;

} // namespace theme
