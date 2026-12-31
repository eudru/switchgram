// Switchgram — palette and metrics for the Switch interface.
//
// Sizes are in design units, which are 720p pixels: the interface is laid out
// for a handheld screen and multiplied by Draw::scale() when docked (1080/720 =
// 1.5). That keeps one set of numbers for both modes and makes every constant
// here mean something you can see on the handheld panel.
//
// This replaces nothing from the 3DS layout. The old views were composed for
// two stacked 400x240 panels; these are composed for one wide screen, which is
// why they are new numbers rather than converted ones.

#pragma once

#include <cstddef>
#include <cstdint>

namespace sporegram::theme {

// Minimal dark palette for a wide console screen. Neutral surfaces carry most
// of the interface; one calm blue accent marks focus, links and unread state.

struct Color {
    std::uint8_t r, g, b, a;
};

constexpr Color rgb(std::uint32_t hex, std::uint8_t alpha = 0xFF) {
    return Color{static_cast<std::uint8_t>((hex >> 16) & 0xFF),
                 static_cast<std::uint8_t>((hex >> 8) & 0xFF),
                 static_cast<std::uint8_t>(hex & 0xFF), alpha};
}

constexpr Color kBase = rgb(0x0E1621);        // conversation ground
constexpr Color kMantle = rgb(0x17212B);      // chat list and navigation
constexpr Color kCrust = rgb(0x111B25);       // headers and footer
constexpr Color kSurface0 = rgb(0x202B36);    // selected row and input fields
constexpr Color kSurface1 = rgb(0x263442);    // quiet separators
constexpr Color kSurface2 = rgb(0x1B2732);    // chips and counters
constexpr Color kOverlay0 = rgb(0x718295);    // secondary labels
constexpr Color kText = rgb(0xF3F6F8);
constexpr Color kSubtext1 = rgb(0xB7C4D0);
constexpr Color kSubtext0 = rgb(0x8798A8);
constexpr Color kMauve = rgb(0x5CA7E8);       // primary focus accent
constexpr Color kBlue = rgb(0x79BDF2);        // links and unread state
constexpr Color kTeal = rgb(0xB8DDF8);        // text on accent surfaces
// Active key captions need a little more contrast than secondary labels.
constexpr Color kCapText = rgb(0xD7E8F5);

// Kept as separate tokens so media and modal surfaces can share a flat ground.
constexpr Color kGroundTop = rgb(0x0E1621);
constexpr Color kGroundBottom = rgb(0x0E1621);

// Quietly dims the pane that is not currently active.
constexpr Color kScrim = rgb(0x0A1119, 0x80);
constexpr Color kGreen = rgb(0x64C58B);       // delivered, online
constexpr Color kYellow = rgb(0xD6AE62);      // pending
constexpr Color kRed = rgb(0xE06C75);         // failure
constexpr Color kPeach = rgb(0x95B5D0);

// Subtle section and focus surfaces.
constexpr Color kSection = rgb(0x172A3A);
constexpr Color kSectionGlow = rgb(0x203B52);

// Message bubbles use muted surfaces so long conversations remain easy to scan.
constexpr Color kOutgoing = rgb(0x203A50);
constexpr Color kIncoming = rgb(0x17212B);
// Low contrast edges separate bubbles from the chat background.
constexpr Color kIncomingEdge = rgb(0x263442);
constexpr Color kOutgoingEdge = rgb(0x31516B);

// Muted fallback colours for chats without an avatar photo.
constexpr Color kAvatar[] = {rgb(0x5D91BB), rgb(0x718BA2), rgb(0x659C96),
                             rgb(0x9A855F), rgb(0x9B7078), rgb(0x7779A0),
                             rgb(0x77916F)};
constexpr std::size_t kAvatarCount = sizeof(kAvatar) / sizeof(kAvatar[0]);

// ── Metrics ──────────────────────────────────────────────────────────────────

namespace metric {

// A little over a third since the redesign: the column carries its own
// header (who, connection state) and the section tabs, which used to sit in a
// full-width bar above both panes.
constexpr float kListPaneFraction = 0.35f;

// The full-screen views (settings, album, profile, forward…) open with a head
// of kTopBarHeight + 14. The two panes no longer have a global bar above them —
// each pane's header starts at y = 0.
constexpr float kTopBarHeight = 44.0f;
constexpr float kChipPadX = 17.0f;      // inside a section chip
constexpr float kChipHeight = 28.0f;

constexpr float kBarHeight = 52.0f;     // legacy pane bar

// The redesigned pane headers. Both panes share the first band, so the hairline
// under it runs straight across the screen; the list adds its section tabs in
// a second band underneath.
constexpr float kPaneHeaderHeight = 60.0f;
constexpr float kTabStripHeight = 40.0f;
constexpr float kListHeaderHeight = kPaneHeaderHeight + kTabStripHeight;
constexpr float kComposeHeight = 64.0f; // input row under the conversation

// The button-hint bar across the bottom. The mockups make this a rule rather
// than a decoration — "not one state without a caption at the bottom of the
// screen" — because on a console the only way to learn a binding is to be told
// it.
//
// Sized from the mockups and then checked against a television rather than
// against the handheld panel: the bar is 104px in a 1080-tall frame and the
// cap inside it is a 46px circle with a 2px border, which is 69 and 31 in
// these units. 69 is a tenth of the screen for a caption, so the bar takes 58
// and the cap 30 — the same proportions, one notch tighter. The caption at 16
// units is 24 physical pixels docked, which is what a console's own interface
// uses and roughly twice what this bar carried before.
constexpr float kFooterHeight = 58.0f;
constexpr float kKeyCapHeight = 30.0f;  // a face button: a circle of this width
constexpr float kKeyCapBorder = 2.0f;
constexpr float kKeyCapPadX = 11.0f;    // inside a pill cap — L/R, ZL/ZR, ↑↓
constexpr float kCapGap = 9.0f;         // between a cap and its caption
constexpr float kHintGap = 22.0f;       // between one hint and the next

constexpr float kRowHeight = 68.0f;     // one chat in the list
constexpr float kRowPadding = 12.0f;
constexpr float kAvatarRadius = 23.0f;

constexpr float kBubblePaddingX = 15.0f;
constexpr float kBubblePaddingY = 10.0f;
constexpr float kBubbleRadius = 14.0f;
constexpr float kBubbleGap = 6.0f;
// A bubble never spans the whole pane: a line that long is hard to read back,
// and the asymmetry is what makes incoming and outgoing legible at a glance.
constexpr float kBubbleMaxFraction = 0.72f;

constexpr float kPadding = 16.0f;
constexpr float kFocusRail = 3.0f;      // the accent bar marking the focused pane

}  // namespace metric

namespace type {

// The mockups' own scale, divided by 1.5 to reach these units: 32 → 21 for a
// name, 28 → 19 for message text, 26 → 17 for a preview or a caption, 22 → 15
// for a stamp. Every size here went up by a step when the interface was
// checked on a television instead of on the handheld panel — the old 13-unit
// stamp is 19 physical pixels docked, which is unreadable from a sofa.
constexpr float kTitle = 22.0f;      // pane headers
constexpr float kName = 19.0f;       // chat name in the list
constexpr float kBody = 19.0f;       // message text
constexpr float kPreview = 17.0f;    // list preview line
constexpr float kMeta = 15.0f;       // timestamps, badges
constexpr float kHint = 16.0f;       // key hints in the footer
constexpr float kLabel = 13.0f;      // the smallest thing on screen: a shoulder
                                     // cap, a section kicker

}  // namespace type

}  // namespace sporegram::theme
