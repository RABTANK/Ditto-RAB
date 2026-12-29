#include "stdafx.h"
#include "Win11Style.h"
#include <algorithm>
#include <cmath>

namespace Win11Style
{
	// DWM attributes (declared locally to avoid SDK version assumptions)
	constexpr DWORD kDWMWA_USE_IMMERSIVE_DARK_MODE = 20;
	constexpr DWORD kDWMWA_WINDOW_CORNER_PREFERENCE = 33;
	constexpr DWORD kDWMWA_BORDER_COLOR = 34;
	constexpr DWORD kDWMWA_COLOR_DEFAULT = 0xFFFFFFFF;
	constexpr DWORD kDWMWCP_DEFAULT = 0;
	constexpr DWORD kDWMWCP_DONOTROUND = 1;
	constexpr DWORD kDWMWCP_ROUND = 2;

	typedef HRESULT(WINAPI* PFN_DwmSetWindowAttribute)(HWND, DWORD, LPCVOID, DWORD);
	typedef HRESULT(WINAPI* PFN_SetWindowTheme)(HWND, LPCWSTR, LPCWSTR);
	typedef LONG(WINAPI* PFN_RtlGetVersion)(POSVERSIONINFOW);

	static int g_fontCheckDone = 0;
	static bool g_hasSegoeVarText = false;
	static bool g_hasSegoeVarDisplay = false;

	static int CALLBACK EnumFontCheckProc(const LOGFONT* lpelfe, const TEXTMETRIC*, DWORD, LPARAM lParam)
	{
		bool* pFound = reinterpret_cast<bool*>(lParam);
		if (pFound)
		{
			*pFound = true;
		}
		return 0; // stop enumeration
	}

	static bool IsFontInstalled(LPCTSTR fontName)
	{
		HDC hdc = ::GetDC(NULL);
		if (!hdc)
			return false;

		LOGFONT lf = {};
		lf.lfCharSet = DEFAULT_CHARSET;
		_tcsncpy_s(lf.lfFaceName, fontName, _TRUNCATE);

		bool found = false;
		::EnumFontFamiliesEx(hdc, &lf, EnumFontCheckProc, reinterpret_cast<LPARAM>(&found), 0);
		::ReleaseDC(NULL, hdc);
		return found;
	}

	static void EnsureFontCache()
	{
		if (g_fontCheckDone == 0)
		{
			g_hasSegoeVarText = IsFontInstalled(_T("Segoe UI Variable Text"));
			g_hasSegoeVarDisplay = IsFontInstalled(_T("Segoe UI Variable Display"));
			g_fontCheckDone = 1;
		}
	}

	LPCTSTR GetPreferredFontName()
	{
		EnsureFontCache();
		return g_hasSegoeVarText ? _T("Segoe UI Variable Text") : _T("Segoe UI");
	}

	LPCTSTR GetCaptionFontName()
	{
		EnsureFontCache();
		if (g_hasSegoeVarDisplay)
			return _T("Segoe UI Variable Display");
		return g_hasSegoeVarText ? _T("Segoe UI Variable Text") : _T("Segoe UI");
	}

	bool IsWindows11OrGreater()
	{
		static int s_cached = -1;
		if (s_cached >= 0)
			return s_cached == 1;

		bool isWin11 = false;
		HMODULE hNtdll = ::GetModuleHandle(_T("ntdll.dll"));
		if (hNtdll)
		{
			PFN_RtlGetVersion pRtlGetVersion = reinterpret_cast<PFN_RtlGetVersion>(::GetProcAddress(hNtdll, "RtlGetVersion"));
			if (pRtlGetVersion)
			{
				OSVERSIONINFOW osvi = {};
				osvi.dwOSVersionInfoSize = sizeof(osvi);
				if (pRtlGetVersion(&osvi) == 0)
				{
					isWin11 = (osvi.dwMajorVersion > 10) || (osvi.dwMajorVersion == 10 && osvi.dwBuildNumber >= 22000);
				}
			}
		}

		s_cached = isWin11 ? 1 : 0;
		return isWin11;
	}

	bool IsDarkColor(COLORREF color)
	{
		int r = GetRValue(color);
		int g = GetGValue(color);
		int b = GetBValue(color);
		double luminance = 0.299 * r + 0.587 * g + 0.114 * b;
		return luminance < 128.0;
	}

	COLORREF BlendColor(COLORREF base, COLORREF overlay, float alpha)
	{
		alpha = max(0.0f, min(1.0f, alpha));
		float inv = 1.0f - alpha;
		BYTE r = static_cast<BYTE>(GetRValue(base) * inv + GetRValue(overlay) * alpha + 0.5f);
		BYTE g = static_cast<BYTE>(GetGValue(base) * inv + GetGValue(overlay) * alpha + 0.5f);
		BYTE b = static_cast<BYTE>(GetBValue(base) * inv + GetBValue(overlay) * alpha + 0.5f);
		return RGB(r, g, b);
	}

	COLORREF AdjustLuminance(COLORREF color, int delta)
	{
		int r = max(0, min(255, static_cast<int>(GetRValue(color)) + delta));
		int g = max(0, min(255, static_cast<int>(GetGValue(color)) + delta));
		int b = max(0, min(255, static_cast<int>(GetBValue(color)) + delta));
		return RGB(r, g, b);
	}

	COLORREF GetSystemAccentColor(bool isDark)
	{
		HKEY hkKey = NULL;
		if (::RegOpenKeyEx(HKEY_CURRENT_USER, _T("Software\\Microsoft\\Windows\\DWM"), 0, KEY_READ, &hkKey) == ERROR_SUCCESS)
		{
			DWORD accent = 0;
			DWORD len = sizeof(accent);
			DWORD type = 0;

			// Windows 10/11 AccentColor is stored as ABGR (exact COLORREF RGB byte order in lower 24 bits)
			if (::RegQueryValueEx(hkKey, _T("AccentColor"), 0, &type, reinterpret_cast<LPBYTE>(&accent), &len) == ERROR_SUCCESS && type == REG_DWORD)
			{
				::RegCloseKey(hkKey);
				COLORREF color = RGB(accent & 0xFF, (accent >> 8) & 0xFF, (accent >> 16) & 0xFF);
				if (isDark && IsDarkColor(color))
				{
					color = BlendColor(color, RGB(255, 255, 255), 0.35f);
				}
				return color;
			}

			// Fallback to ColorizationColor (ARGB)
			if (::RegQueryValueEx(hkKey, _T("ColorizationColor"), 0, &type, reinterpret_cast<LPBYTE>(&accent), &len) == ERROR_SUCCESS && type == REG_DWORD)
			{
				::RegCloseKey(hkKey);
				COLORREF color = RGB((accent >> 16) & 0xFF, (accent >> 8) & 0xFF, accent & 0xFF);
				if (isDark && IsDarkColor(color))
				{
					color = BlendColor(color, RGB(255, 255, 255), 0.35f);
				}
				return color;
			}

			::RegCloseKey(hkKey);
		}

		// Fluent default accent colors
		return isDark ? RGB(96, 205, 255) : RGB(0, 103, 192);
	}

	void ApplyWindowFrame(HWND hWnd, bool isDark, COLORREF borderColor, bool roundCorners)
	{
		if (!hWnd || !::IsWindow(hWnd))
			return;

		static HMODULE s_hDwmapi = ::LoadLibrary(_T("dwmapi.dll"));
		if (!s_hDwmapi)
			return;

		static PFN_DwmSetWindowAttribute s_pDwmSetAttr =
			reinterpret_cast<PFN_DwmSetWindowAttribute>(::GetProcAddress(s_hDwmapi, "DwmSetWindowAttribute"));
		if (!s_pDwmSetAttr)
			return;

		BOOL dark = isDark ? TRUE : FALSE;
		s_pDwmSetAttr(hWnd, kDWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));

		if (IsWindows11OrGreater())
		{
			DWORD cornerPref = roundCorners ? kDWMWCP_ROUND : kDWMWCP_DONOTROUND;
			s_pDwmSetAttr(hWnd, kDWMWA_WINDOW_CORNER_PREFERENCE, &cornerPref, sizeof(cornerPref));

			DWORD dwmBorder = borderColor;
			s_pDwmSetAttr(hWnd, kDWMWA_BORDER_COLOR, &dwmBorder, sizeof(dwmBorder));
		}
	}

	void SetDarkScrollBarTheme(HWND hWnd, bool isDark)
	{
		if (!hWnd || !::IsWindow(hWnd))
			return;

		static HMODULE s_hUxTheme = ::LoadLibrary(_T("uxtheme.dll"));
		if (!s_hUxTheme)
			return;

		static PFN_SetWindowTheme s_pSetWindowTheme =
			reinterpret_cast<PFN_SetWindowTheme>(::GetProcAddress(s_hUxTheme, "SetWindowTheme"));
		if (!s_pSetWindowTheme)
			return;

		s_pSetWindowTheme(hWnd, isDark ? L"DarkMode_Explorer" : L"Explorer", NULL);
	}

	void AddRoundRectPath(Gdiplus::GraphicsPath& path, const Gdiplus::RectF& rect, float radius)
	{
		if (rect.Width <= 0.0f || rect.Height <= 0.0f)
			return;

		float maxRadius = min(rect.Width, rect.Height) * 0.5f;
		float r = max(0.0f, min(radius, maxRadius));

		if (r <= 0.01f)
		{
			path.AddRectangle(rect);
			return;
		}

		float d = r * 2.0f;
		path.AddArc(rect.X, rect.Y, d, d, 180.0f, 90.0f);
		path.AddArc(rect.GetRight() - d, rect.Y, d, d, 270.0f, 90.0f);
		path.AddArc(rect.GetRight() - d, rect.GetBottom() - d, d, d, 0.0f, 90.0f);
		path.AddArc(rect.X, rect.GetBottom() - d, d, d, 90.0f, 90.0f);
		path.CloseFigure();
	}

	void FillRoundRect(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, float radius, COLORREF color, BYTE alpha)
	{
		if (rect.Width <= 0.0f || rect.Height <= 0.0f)
			return;

		Gdiplus::GraphicsPath path;
		AddRoundRectPath(path, rect, radius);
		Gdiplus::SolidBrush brush(Gdiplus::Color(alpha, GetRValue(color), GetGValue(color), GetBValue(color)));
		g.FillPath(&brush, &path);
	}

	void DrawRoundRect(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, float radius, COLORREF color, float strokeWidth, BYTE alpha)
	{
		if (rect.Width <= 0.0f || rect.Height <= 0.0f)
			return;

		Gdiplus::GraphicsPath path;
		AddRoundRectPath(path, rect, radius);
		Gdiplus::Pen pen(Gdiplus::Color(alpha, GetRValue(color), GetGValue(color), GetBValue(color)), strokeWidth);
		pen.SetAlignment(Gdiplus::PenAlignmentInset);
		g.DrawPath(&pen, &path);
	}

	void FillRoundRectWithBorder(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, float radius, COLORREF fillColor, BYTE fillAlpha, COLORREF borderColor, BYTE borderAlpha, float borderWidth)
	{
		if (rect.Width <= 0.0f || rect.Height <= 0.0f)
			return;

		Gdiplus::GraphicsPath path;
		AddRoundRectPath(path, rect, radius);

		if (fillAlpha > 0)
		{
			Gdiplus::SolidBrush brush(Gdiplus::Color(fillAlpha, GetRValue(fillColor), GetGValue(fillColor), GetBValue(fillColor)));
			g.FillPath(&brush, &path);
		}

		if (borderAlpha > 0 && borderWidth > 0.0f)
		{
			Gdiplus::Pen pen(Gdiplus::Color(borderAlpha, GetRValue(borderColor), GetGValue(borderColor), GetBValue(borderColor)), borderWidth);
			g.DrawPath(&pen, &path);
		}
	}

	void DrawFluentGlyph(Gdiplus::Graphics& g, FluentGlyphType glyph, const Gdiplus::RectF& rect, COLORREF color, float strokeWidth, BYTE alpha)
	{
		if (glyph == FluentGlyphType::None || rect.Width <= 0.0f || rect.Height <= 0.0f)
			return;

		g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
		g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);

		Gdiplus::Pen pen(Gdiplus::Color(alpha, GetRValue(color), GetGValue(color), GetBValue(color)), strokeWidth);
		pen.SetStartCap(Gdiplus::LineCapRound);
		pen.SetEndCap(Gdiplus::LineCapRound);
		pen.SetLineJoin(Gdiplus::LineJoinRound);

		Gdiplus::SolidBrush brush(Gdiplus::Color(alpha, GetRValue(color), GetGValue(color), GetBValue(color)));

		float cx = rect.X + rect.Width * 0.5f;
		float cy = rect.Y + rect.Height * 0.5f;
		float s = min(rect.Width, rect.Height) * 0.5f;

		switch (glyph)
		{
		case FluentGlyphType::Close:
		{
			float d = s * 0.48f;
			g.DrawLine(&pen, cx - d, cy - d, cx + d, cy + d);
			g.DrawLine(&pen, cx + d, cy - d, cx - d, cy + d);
			break;
		}
		case FluentGlyphType::ChevronRight:
		{
			float w = s * 0.28f;
			float h = s * 0.52f;
			Gdiplus::PointF pts[3] = {
				Gdiplus::PointF(cx - w, cy - h),
				Gdiplus::PointF(cx + w, cy),
				Gdiplus::PointF(cx - w, cy + h)
			};
			g.DrawLines(&pen, pts, 3);
			break;
		}
		case FluentGlyphType::ChevronLeft:
		{
			float w = s * 0.28f;
			float h = s * 0.52f;
			Gdiplus::PointF pts[3] = {
				Gdiplus::PointF(cx + w, cy - h),
				Gdiplus::PointF(cx - w, cy),
				Gdiplus::PointF(cx + w, cy + h)
			};
			g.DrawLines(&pen, pts, 3);
			break;
		}
		case FluentGlyphType::ChevronDown:
		{
			float w = s * 0.50f;
			float h = s * 0.26f;
			Gdiplus::PointF pts[3] = {
				Gdiplus::PointF(cx - w, cy - h),
				Gdiplus::PointF(cx, cy + h),
				Gdiplus::PointF(cx + w, cy - h)
			};
			g.DrawLines(&pen, pts, 3);
			break;
		}
		case FluentGlyphType::Minimize:
		{
			float d = s * 0.50f;
			g.DrawLine(&pen, cx - d, cy, cx + d, cy);
			break;
		}
		case FluentGlyphType::Maximize:
		{
			float d = s * 0.46f;
			Gdiplus::RectF box(cx - d, cy - d, d * 2.0f, d * 2.0f);
			DrawRoundRect(g, box, max(1.0f, s * 0.14f), color, strokeWidth, alpha);
			break;
		}
		case FluentGlyphType::Restore:
		{
			float d = s * 0.40f;
			float off = s * 0.16f;
			Gdiplus::RectF front(cx - d - off * 0.4f, cy - d + off * 0.6f, d * 1.85f, d * 1.85f);
			DrawRoundRect(g, front, max(1.0f, s * 0.12f), color, strokeWidth, alpha);
			Gdiplus::PointF back[3] = {
				Gdiplus::PointF(front.X + off * 1.2f, front.Y),
				Gdiplus::PointF(front.X + off * 1.2f, front.Y - off * 1.1f),
				Gdiplus::PointF(front.GetRight() + off * 1.1f, front.Y - off * 1.1f)
			};
			g.DrawLines(&pen, back, 3);
			g.DrawLine(&pen, front.GetRight() + off * 1.1f, front.Y - off * 1.1f, front.GetRight() + off * 1.1f, front.GetBottom() - off * 1.1f);
			g.DrawLine(&pen, front.GetRight(), front.GetBottom() - off * 1.1f, front.GetRight() + off * 1.1f, front.GetBottom() - off * 1.1f);
			break;
		}
		case FluentGlyphType::Search:
		{
			float r = s * 0.44f;
			float ox = cx - s * 0.12f;
			float oy = cy - s * 0.12f;
			g.DrawEllipse(&pen, ox - r, oy - r, r * 2.0f, r * 2.0f);
			float hx = ox + r * 0.72f;
			float hy = oy + r * 0.72f;
			float hlen = s * 0.36f;
			g.DrawLine(&pen, hx, hy, hx + hlen, hy + hlen);
			break;
		}
		case FluentGlyphType::Folder:
		{
			float w = s * 1.28f;
			float h = s * 0.94f;
			float left = cx - w * 0.5f;
			float top = cy - h * 0.5f;
			float tabW = w * 0.42f;
			float tabH = h * 0.22f;
			float r = max(1.2f, s * 0.16f);

			Gdiplus::GraphicsPath path;
			path.AddArc(left, top, r * 2.0f, r * 2.0f, 180.0f, 90.0f);
			path.AddLine(left + r, top, left + tabW - r, top);
			path.AddLine(left + tabW - r, top, left + tabW + tabH * 0.6f, top + tabH);
			path.AddLine(left + tabW + tabH * 0.6f, top + tabH, left + w - r, top + tabH);
			path.AddArc(left + w - r * 2.0f, top + tabH, r * 2.0f, r * 2.0f, 270.0f, 90.0f);
			path.AddArc(left + w - r * 2.0f, top + h - r * 2.0f, r * 2.0f, r * 2.0f, 0.0f, 90.0f);
			path.AddArc(left, top + h - r * 2.0f, r * 2.0f, r * 2.0f, 90.0f, 90.0f);
			path.CloseFigure();
			g.DrawPath(&pen, &path);
			break;
		}
		case FluentGlyphType::MoreHorizontal:
		{
			float dotR = max(1.1f, s * 0.13f);
			float gap = s * 0.48f;
			g.FillEllipse(&brush, cx - gap - dotR, cy - dotR, dotR * 2.0f, dotR * 2.0f);
			g.FillEllipse(&brush, cx - dotR, cy - dotR, dotR * 2.0f, dotR * 2.0f);
			g.FillEllipse(&brush, cx + gap - dotR, cy - dotR, dotR * 2.0f, dotR * 2.0f);
			break;
		}
		case FluentGlyphType::Back:
		{
			float d = s * 0.56f;
			g.DrawLine(&pen, cx - d * 0.7f, cy, cx + d * 0.85f, cy);
			Gdiplus::PointF pts[3] = {
				Gdiplus::PointF(cx - d * 0.05f, cy - d * 0.65f),
				Gdiplus::PointF(cx - d * 0.75f, cy),
				Gdiplus::PointF(cx - d * 0.05f, cy + d * 0.65f)
			};
			g.DrawLines(&pen, pts, 3);
			break;
		}
		case FluentGlyphType::Settings:
		{
			float innerR = s * 0.25f;
			float outerR = s * 0.48f;
			float toothR = s * 0.64f;
			g.DrawEllipse(&pen, cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f);
			g.DrawEllipse(&pen, cx - outerR, cy - outerR, outerR * 2.0f, outerR * 2.0f);
			constexpr float kPi = 3.14159265f;
			for (int i = 0; i < 8; ++i)
			{
				float a = i * (kPi / 4.0f);
				float x1 = cx + cosf(a) * (outerR - 0.5f);
				float y1 = cy + sinf(a) * (outerR - 0.5f);
				float x2 = cx + cosf(a) * toothR;
				float y2 = cy + sinf(a) * toothR;
				g.DrawLine(&pen, x1, y1, x2, y2);
			}
			break;
		}
		case FluentGlyphType::Pin:
		{
			float d = s * 0.45f;
			g.DrawLine(&pen, cx - d * 0.5f, cy - d, cx + d * 0.5f, cy - d);
			g.DrawLine(&pen, cx - d * 0.35f, cy - d, cx - d * 0.6f, cy + d * 0.1f);
			g.DrawLine(&pen, cx + d * 0.35f, cy - d, cx + d * 0.6f, cy + d * 0.1f);
			g.DrawLine(&pen, cx - d * 0.8f, cy + d * 0.1f, cx + d * 0.8f, cy + d * 0.1f);
			g.DrawLine(&pen, cx, cy + d * 0.1f, cx, cy + d);
			break;
		}
		default:
			break;
		}
	}

	void DrawFluentGlyph(CDC* pDC, FluentGlyphType glyph, const CRect& rect, COLORREF color, float strokeWidth, BYTE alpha)
	{
		if (!pDC || !pDC->GetSafeHdc())
			return;

		Gdiplus::Graphics g(pDC->GetSafeHdc());
		Gdiplus::RectF rf(static_cast<float>(rect.left), static_cast<float>(rect.top),
			static_cast<float>(rect.Width()), static_cast<float>(rect.Height()));
		DrawFluentGlyph(g, glyph, rf, color, strokeWidth, alpha);
	}
}
