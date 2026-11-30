// The look of the Mods page: the colours and sizes of the game's Options and New Character screens.
// Colours are 0xRRGGBB; alpha is 0..1.
#pragma once

namespace style {

// Frames (`blackwidget`) and plates (`button`) at rest: black at 2/3 opacity (each channel shows 0.333 of what is behind).
constexpr float kFillAlpha = 2.0f / 3.0f;
constexpr unsigned kFillRgb = 0x000000;

// Edge: a white line 2 px thick with a black line 3 px thick outside it; corners are stepped (one pixel cut).
constexpr unsigned kEdgeRgb = 0xFFFFFF;
constexpr unsigned kEdgeOutlineRgb = 0x000000;
constexpr int kEdgePx = 2;
constexpr int kEdgeOutlinePx = 3;

// A hovered plate (APPLY / CANCEL on Options): opaque vertical grey gradient, 139 at the top to 72 at the bottom.
constexpr unsigned kHoverTopRgb = 0x8B8B8B;
constexpr unsigned kHoverBottomRgb = 0x484848;

// Text: white with a black outline; the hovered row and the selected list row turn cyan (0.2, 1, 1).
constexpr unsigned kTextRgb = 0xFFFFFF;
constexpr unsigned kTextOutlineRgb = 0x000000;
constexpr unsigned kTextHoverRgb = 0x33FFFF;

// Not the game's own colours: secondary text and the status marks.
constexpr unsigned kTextSecondaryRgb = 0x9DB1C9;
constexpr unsigned kVerifiedRgb = 0x6CCB5F;
constexpr unsigned kWarningRgb = 0xE8B341;
constexpr unsigned kErrorRgb = 0xE0564B;

// Sizes in pixels. The game does not scale its screens with the window height (the Options rows are 30 px apart in any
// window), so these are fixed.
constexpr int kRowPitch = 30;
constexpr int kPadding = 12;
constexpr int kRowGap = 8;

}  // namespace style
