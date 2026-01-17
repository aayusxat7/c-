#ifndef THEME_H
#define THEME_H

#include <QString>

/**
 * Theme.h - Centralized Design System
 * 
 * This file contains all color constants, spacing values, and styling helpers
 * for the Fail First application. The design uses a monochromatic blue palette
 * for a clean, professional, and cohesive aesthetic.
 */

namespace Theme {
    
    // ============================================================================
    // COLOR PALETTE - Monochromatic Blue
    // ============================================================================
    
    // Primary Blue Shades (Main color scheme)
    constexpr const char* PRIMARY_50  = "#E3F2FD";  // Lightest - subtle backgrounds
    constexpr const char* PRIMARY_100 = "#BBDEFB";  // Light backgrounds, hover states
    constexpr const char* PRIMARY_200 = "#90CAF9";  // Borders, dividers
    constexpr const char* PRIMARY_300 = "#64B5F6";  // Disabled states, placeholders
    constexpr const char* PRIMARY_400 = "#42A5F5";  // Secondary buttons, accents
    constexpr const char* PRIMARY_500 = "#2196F3";  // Primary buttons, main brand color
    constexpr const char* PRIMARY_600 = "#1E88E5";  // Button hover states
    constexpr const char* PRIMARY_700 = "#1976D2";  // Active states, emphasis
    constexpr const char* PRIMARY_800 = "#1565C0";  // Headers, important text

    constexpr const char* PRIMARY_900 = "#0D47A1";  // Darkest - high contrast text
    
    // Gen-Z Accents (Gradients & Pop)
    constexpr const char* SIDEBAR_BG    = "#F8F9FA";  // Off-white sidebar
    constexpr const char* ACCENT_PURPLE = "#9C27B0";  // Vibrant Purple
    constexpr const char* ACCENT_PINK   = "#E91E63";  // Vibrant Pink
    constexpr const char* GRADIENT_MAIN = "qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #2196F3, stop:1 #9C27B0)"; // Blue -> Purple
    
    // Neutral Colors (For balance and readability)
    constexpr const char* WHITE       = "#FFFFFF";
    constexpr const char* GRAY_50     = "#FAFAFA";
    constexpr const char* GRAY_100    = "#F5F5F5";
    constexpr const char* GRAY_200    = "#EEEEEE";
    constexpr const char* GRAY_300    = "#E0E0E0";
    constexpr const char* GRAY_400    = "#BDBDBD";
    constexpr const char* GRAY_500    = "#9E9E9E";
    constexpr const char* GRAY_600    = "#757575";
    constexpr const char* GRAY_700    = "#616161";
    constexpr const char* GRAY_800    = "#424242";
    constexpr const char* GRAY_900    = "#212121";
    
    // Semantic Colors (Using complementary tints for variety)
    constexpr const char* SUCCESS_BG   = "#E8F5E9";  // Light green background
    constexpr const char* SUCCESS_TEXT = "#2E7D32";  // Dark green text
    constexpr const char* SUCCESS_BORDER = "#81C784"; // Medium green border
    
    constexpr const char* ERROR_BG     = "#FFEBEE";  // Light red background
    constexpr const char* ERROR_TEXT   = "#C62828";  // Dark red text
    constexpr const char* ERROR_BORDER = "#E57373";  // Medium red border
    
    constexpr const char* WARNING_BG   = "#FFF3E0";  // Light orange background
    constexpr const char* WARNING_TEXT = "#E65100";  // Dark orange text
    constexpr const char* WARNING_BORDER = "#FFB74D"; // Medium orange border
    
    constexpr const char* INFO_BG      = "#E3F2FD";  // Light blue background
    constexpr const char* INFO_TEXT    = "#1565C0";  // Dark blue text
    constexpr const char* INFO_BORDER  = "#64B5F6";  // Medium blue border
    
    // ============================================================================
    // SPACING SYSTEM
    // ============================================================================
    
    constexpr int SPACING_XS  = 4;   // Extra small spacing
    constexpr int SPACING_SM  = 8;   // Small spacing
    constexpr int SPACING_MD  = 16;  // Medium spacing (base unit)
    constexpr int SPACING_LG  = 24;  // Large spacing
    constexpr int SPACING_XL  = 32;  // Extra large spacing
    constexpr int SPACING_XXL = 48;  // Extra extra large spacing
    
    // ============================================================================
    // BORDER RADIUS
    // ============================================================================
    
    constexpr int RADIUS_SM = 6;   // Small radius - increased softness
    constexpr int RADIUS_MD = 12;  // Medium radius - standard buttons/cards
    constexpr int RADIUS_LG = 18;  // Large radius - prominent elements
    constexpr int RADIUS_XL = 24;  // Extra large - containers
    constexpr int RADIUS_XXL = 32; // Fully rounded - pills/avatars
    
    // ============================================================================
    // TYPOGRAPHY
    // ============================================================================
    
    // Font Sizes
    constexpr int FONT_XS   = 11;  // Extra small text
    constexpr int FONT_SM   = 13;  // Small text, labels
    constexpr int FONT_MD   = 14;  // Base font size, body text
    constexpr int FONT_LG   = 16;  // Large text, subheadings
    constexpr int FONT_XL   = 20;  // Extra large, section headers
    constexpr int FONT_XXL  = 24;  // Page titles
    constexpr int FONT_XXXL = 32;  // Hero text, main titles
    
    // Font Weights
    constexpr int WEIGHT_REGULAR  = 400;
    constexpr int WEIGHT_MEDIUM   = 500;
    constexpr int WEIGHT_SEMIBOLD = 600;
    constexpr int WEIGHT_BOLD     = 700;
    
    // Font Family
    constexpr const char* FONT_FAMILY = "Segoe UI, SF Pro Display, Inter, -apple-system, BlinkMacSystemFont, sans-serif";
    constexpr const char* FONT_MONO   = "Consolas, Monaco, Fira Code, Source Code Pro, monospace";
    
    // ============================================================================
    // SHADOWS (for depth and elevation)
    // ============================================================================
    
    constexpr const char* SHADOW_SM = "0 1px 3px rgba(0, 0, 0, 0.12), 0 1px 2px rgba(0, 0, 0, 0.08)";
    constexpr const char* SHADOW_MD = "0 4px 6px rgba(0, 0, 0, 0.1), 0 2px 4px rgba(0, 0, 0, 0.06)";
    constexpr const char* SHADOW_LG = "0 10px 15px rgba(0, 0, 0, 0.1), 0 4px 6px rgba(0, 0, 0, 0.05)";
    constexpr const char* SHADOW_XL = "0 20px 25px rgba(0, 0, 0, 0.15), 0 10px 10px rgba(0, 0, 0, 0.04)";
    
    // ============================================================================
    // TRANSITIONS
    // ============================================================================
    
    constexpr const char* TRANSITION_FAST   = "all 150ms ease";
    constexpr const char* TRANSITION_NORMAL = "all 200ms ease";
    constexpr const char* TRANSITION_SLOW   = "all 300ms ease";
    
    // ============================================================================
    // STYLE HELPER FUNCTIONS
    // ============================================================================
    
    /**
     * Creates a styled button with consistent theming
     * @param bgColor Background color
     * @param hoverColor Hover state color
     * @param textColor Text color
     * @param padding Button padding
     * @param fontSize Font size
     */
    inline QString createButtonStyle(
        const char* bgColor = PRIMARY_500,
        const char* hoverColor = PRIMARY_600,
        const char* textColor = WHITE,
        int padding = SPACING_MD,
        int fontSize = FONT_MD
    ) {
        return QString(
            "QPushButton {"
            "  background: %1;"
            "  color: %2;"
            "  border: none;"
            "  padding: %3px %4px;"
            "  border-radius: %5px;"
            "  font-weight: %6;"
            "  font-size: %7px;"
            "}"
            "QPushButton:hover {"
            "  background: %8;"
            "  margin-top: -2px;" // Lift effect
            "}"
            "QPushButton:pressed {"
            "  background: %9;"
            "  margin-top: 0px;"
            "}"
            "QPushButton:disabled {"
            "  background: %10;"
            "  color: %11;"
            "}"
        )
        .arg(bgColor)
        .arg(textColor)
        .arg(padding)
        .arg(padding * 2)
        .arg(RADIUS_XL) // More rounded
        .arg(WEIGHT_BOLD)
        .arg(fontSize)
        .arg(hoverColor)
        .arg(PRIMARY_700)
        .arg(GRAY_300)
        .arg(GRAY_600);
    }

    /**
     * Creates a sleek sidebar navigation button
     */
    inline QString createSidebarButtonStyle(bool isActive = false) {
        const char* bg = isActive ? PRIMARY_100 : "transparent";
        const char* text = isActive ? PRIMARY_800 : GRAY_700;
        const char* border = isActive ? PRIMARY_500 : "transparent";
        
        return QString(
            "QPushButton {"
            "  background: %1;"
            "  color: %2;"
            "  border: none;"
            "  border-left: 4px solid %3;"
            "  padding: 12px 24px;"
            "  text-align: left;"
            "  font-weight: %4;"
            "  font-size: %5px;"
            "  border-radius: 0px;" // Square edges for sidebar list
            "  border-top-right-radius: 12px;"
            "  border-bottom-right-radius: 12px;"
            "}"
            "QPushButton:hover {"
            "  background: %6;"
            "  color: %7;"
            "}"
        )
        .arg(bg)
        .arg(text)
        .arg(border)
        .arg(isActive ? WEIGHT_BOLD : WEIGHT_MEDIUM)
        .arg(FONT_LG)
        .arg(PRIMARY_50)
        .arg(PRIMARY_600);
    }

    inline QString createOutlineButtonStyle(
        const char* color = PRIMARY_500,
        const char* hoverBg = PRIMARY_50,
        int padding = SPACING_MD,
        int fontSize = FONT_MD
    ) {
        return QString(
            "QPushButton {"
            "  background: transparent;"
            "  color: %1;"
            "  border: 2px solid %1;"
            "  padding: %2px %3px;"
            "  border-radius: %4px;"
            "  font-weight: %5;"
            "  font-size: %6px;"
            "}"
            "QPushButton:hover {"
            "  background: %7;"
            "}"
            "QPushButton:pressed {"
            "  background: %8;"
            "}"
            "QPushButton:disabled {"
            "  border-color: %9;"
            "  color: %9;"
            "}"
        )
        .arg(color)
        .arg(padding)
        .arg(padding * 2)
        .arg(RADIUS_MD)
        .arg(WEIGHT_SEMIBOLD)
        .arg(fontSize)
        .arg(hoverBg)
        .arg(PRIMARY_100)
        .arg(GRAY_400);
    }
    
    /**
     * Creates a styled input field with consistent theming
     */
    inline QString createInputStyle(
        const char* borderColor = GRAY_200, // Softer border
        const char* focusColor = PRIMARY_400
    ) {
        return QString(
            "QLineEdit, QTextEdit {"
            "  font-size: %1px;"
            "  padding: 12px;"
            "  border: 1px solid %2;" // Thinner border
            "  border-radius: %3px;"
            "  background: %4;"
            "  color: %5;"
            "  selection-background-color: %6;"
            "  selection-color: %7;"
            "}"
            "QLineEdit:focus, QTextEdit:focus {"
            "  border: 1px solid %8;"
            "  background: %9;"
            "  outline: none;"
            "}"
            "QLineEdit::placeholder, QTextEdit::placeholder {"
            "  color: %10;"
            "}"
        )
        .arg(FONT_MD)
        .arg(borderColor)
        .arg(RADIUS_LG)
        .arg(GRAY_50) // Slightly off-white bg
        .arg(GRAY_900)
        .arg(PRIMARY_100)
        .arg(PRIMARY_900)
        .arg(focusColor)
        .arg(WHITE)
        .arg(GRAY_500);
    }
    
    /**
     * Creates a styled card container
     */
    inline QString createCardStyle(
        const char* bgColor = WHITE
    ) {
        return QString(
            "QWidget {"
            "  background: %1;"
            "  border: none;" // Borderless
            "  border-radius: %2px;"
            "  padding: %3px;"
            "}"
        )
        .arg(bgColor)
        .arg(RADIUS_XL)
        .arg(SPACING_LG);
    }
    
    /**
     * Creates a styled label
     */
    inline QString createLabelStyle(
        int fontSize = FONT_MD,
        const char* color = GRAY_900,
        int fontWeight = WEIGHT_REGULAR
    ) {
        return QString(
            "QLabel {"
            "  font-size: %1px;"
            "  color: %2;"
            "  font-weight: %3;"
            "  line-height: 1.5;"
            "}"
        )
        .arg(fontSize)
        .arg(color)
        .arg(fontWeight);
    }
    
    /**
     * Creates a styled progress bar
     */
    inline QString createProgressBarStyle(
        const char* barColor = PRIMARY_500,
        const char* bgColor = GRAY_100
    ) {
        return QString(
            "QProgressBar {"
            "  border: 1px solid %1;"
            "  border-radius: %2px;"
            "  text-align: center;"
            "  background: %3;"
            "  font-weight: %4;"
            "  color: %5;"
            "}"
            "QProgressBar::chunk {"
            "  background: %6;"
            "  border-radius: %7px;"
            "}"
        )
        .arg(GRAY_300)
        .arg(RADIUS_MD)
        .arg(bgColor)
        .arg(WEIGHT_SEMIBOLD)
        .arg(GRAY_700)
        .arg(barColor)
        .arg(RADIUS_MD - 1);
    }
    
    /**
     * Creates a feedback/alert box style
     */
    inline QString createAlertStyle(
        const char* bgColor,
        const char* textColor,
        const char* borderColor
    ) {
        return QString(
            "QLabel {"
            "  background: %1;"
            "  color: %2;"
            "  border: 1px solid %3;"
            "  border-radius: %4px;"
            "  padding: %5px %6px;"
            "  font-size: %7px;"
            "  font-weight: %8;"
            "}"
        )
        .arg(bgColor)
        .arg(textColor)
        .arg(borderColor)
        .arg(RADIUS_MD)
        .arg(SPACING_MD)
        .arg(SPACING_LG)
        .arg(FONT_MD)
        .arg(WEIGHT_MEDIUM);
    }
    
} // namespace Theme

#endif // THEME_H
