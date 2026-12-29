#pragma once

#include <gdiplus.h>

enum class FluentGlyphType
{
	None = 0,
	Close,
	ChevronRight,
	ChevronLeft,
	ChevronDown,
	Minimize,
	Maximize,
	Restore,
	Search,
	Folder,
	MoreHorizontal,
	Back,
	Settings,
	Pin
};

namespace Win11Style
{
	// OS & color utilities
	bool IsWindows11OrGreater();
	bool IsDarkColor(COLORREF color);
	COLORREF BlendColor(COLORREF base, COLORREF overlay, float alpha);
	COLORREF AdjustLuminance(COLORREF color, int delta);
	COLORREF GetSystemAccentColor(bool isDark);

	// Preferred Fluent fonts (cached once)
	LPCTSTR GetPreferredFontName();
	LPCTSTR GetCaptionFontName();

	// Dynamic DWM & UxTheme integration (no extra .lib dependencies)
	void ApplyWindowFrame(HWND hWnd, bool isDark, COLORREF borderColor, bool roundCorners = true);
	void SetDarkScrollBarTheme(HWND hWnd, bool isDark);

	// GDI+ anti-aliased rounded rectangle helpers
	void AddRoundRectPath(Gdiplus::GraphicsPath& path, const Gdiplus::RectF& rect, float radius);
	void FillRoundRect(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, float radius, COLORREF color, BYTE alpha = 255);
	void DrawRoundRect(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, float radius, COLORREF color, float strokeWidth = 1.0f, BYTE alpha = 255);
	void FillRoundRectWithBorder(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, float radius, COLORREF fillColor, BYTE fillAlpha, COLORREF borderColor, BYTE borderAlpha, float borderWidth = 1.0f);

	// Crisp DPI-independent Fluent vector glyphs
	void DrawFluentGlyph(Gdiplus::Graphics& g, FluentGlyphType glyph, const Gdiplus::RectF& rect, COLORREF color, float strokeWidth = 1.4f, BYTE alpha = 255);
	void DrawFluentGlyph(CDC* pDC, FluentGlyphType glyph, const CRect& rect, COLORREF color, float strokeWidth = 1.4f, BYTE alpha = 255);
}
