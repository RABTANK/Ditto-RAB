#include "stdafx.h"
#include ".\theme.h"
#include "..\Shared\TextConvert.h"
#include "Misc.h"
#include "Options.h"
#include "..\Shared\Tokenizer.h"
#include "CP_Main.h"
#include "Win11Style.h"

CTheme::CTheme(void)
{
	m_lFileVersion = 0;
	m_LastWriteTime = 0;
	m_lastTheme = _T("");

	LoadDefaults();
}

CTheme::~CTheme(void)
{
}


void CTheme::LoadDefaults()
{
	// Windows 11 Fluent Light defaults
	m_isDark = false;
	m_useWin11Style = true;
	m_accentColor = RGB(0, 103, 192);

	m_CaptionLeft = RGB(243, 243, 243);
	m_CaptionRight = RGB(243, 243, 243);

	m_Border = RGB(214, 214, 214);
	m_BorderTopMost = m_accentColor;
	m_BorderNotConnected = RGB(217, 119, 6);

	m_CaptionLeftTopMost = RGB(243, 243, 243);
	m_CaptionRightTopMost = RGB(243, 243, 243);

	m_CaptionLeftNotConnected = RGB(253, 243, 231);
	m_CaptionRightNotConnected = RGB(253, 243, 231);

	m_CaptionTextColor = RGB(26, 26, 26);
	m_ListBoxOddRowsBG = RGB(255, 255, 255);
	m_ListBoxEvenRowsBG = RGB(252, 252, 252);
	m_ListBoxOddRowsText = RGB(26, 26, 26);
	m_ListBoxEvenRowsText = RGB(26, 26, 26);
	m_ListBoxSelectedBG = RGB(232, 241, 250);
	m_ListBoxSelectedNoFocusBG = RGB(234, 234, 234);
	m_ListBoxSelectedText = RGB(26, 26, 26);
	m_ListBoxSelectedNoFocusText = RGB(26, 26, 26);
	m_listBoxHoverBG = RGB(240, 240, 240);
	m_listBoxCardBorder = RGB(229, 229, 229);

	m_clipPastedColor = RGB(15, 123, 15);
	m_listSmallQuickPasteIndexColor = RGB(97, 97, 97);
	m_subtleTextColor = RGB(97, 97, 97);
	m_dividerColor = RGB(229, 229, 229);

	m_mainWindowBG = RGB(243, 243, 243);
	m_searchTextBoxBG = RGB(255, 255, 255);
	m_searchTextBoxBorder = RGB(220, 220, 220);
	m_searchTextBoxFocusBG = RGB(255, 255, 255);
	m_searchTextBoxFocusText = RGB(26, 26, 26);
	m_searchTextBoxFocusBorder = m_accentColor;
	m_searchTextHighlight = m_accentColor;

	m_groupTreeBG = RGB(243, 243, 243);
	m_groupTreeText = RGB(26, 26, 26);

	m_descriptionWindowBG = RGB(249, 249, 249);
	m_descriptionWindowText = RGB(26, 26, 26);

	m_captionButtonHoverBG = RGB(229, 229, 229);
	m_captionCloseHoverBG = RGB(196, 43, 28);

	// Modern scrollbar defaults - slim Win11 pill look
	m_scrollBarThumb = RGB(138, 138, 138);
	m_scrollBarThumbHover = RGB(102, 102, 102);
	m_scrollBarTrack = RGB(243, 243, 243);

	m_captionSize = 32;
	m_captionFontSize = 13;
	m_cornerRadius = 6;
}

void CTheme::LoadWin11DarkDefaults()
{
	// Windows 11 Fluent Dark defaults
	m_isDark = true;
	m_useWin11Style = true;
	m_accentColor = RGB(96, 205, 255);

	m_CaptionLeft = RGB(32, 32, 32);
	m_CaptionRight = RGB(32, 32, 32);

	m_Border = RGB(61, 61, 61);
	m_BorderTopMost = m_accentColor;
	m_BorderNotConnected = RGB(245, 158, 11);

	m_CaptionLeftTopMost = RGB(32, 32, 32);
	m_CaptionRightTopMost = RGB(32, 32, 32);

	m_CaptionLeftNotConnected = RGB(54, 42, 27);
	m_CaptionRightNotConnected = RGB(54, 42, 27);

	m_CaptionTextColor = RGB(243, 243, 243);
	m_ListBoxOddRowsBG = RGB(43, 43, 43);
	m_ListBoxEvenRowsBG = RGB(39, 39, 39);
	m_ListBoxOddRowsText = RGB(243, 243, 243);
	m_ListBoxEvenRowsText = RGB(243, 243, 243);
	m_ListBoxSelectedBG = RGB(51, 63, 77);
	m_ListBoxSelectedNoFocusBG = RGB(53, 53, 53);
	m_ListBoxSelectedText = RGB(255, 255, 255);
	m_ListBoxSelectedNoFocusText = RGB(229, 229, 229);
	m_listBoxHoverBG = RGB(50, 50, 50);
	m_listBoxCardBorder = RGB(56, 56, 56);

	m_clipPastedColor = RGB(108, 203, 95);
	m_listSmallQuickPasteIndexColor = RGB(176, 176, 176);
	m_subtleTextColor = RGB(176, 176, 176);
	m_dividerColor = RGB(54, 54, 54);

	m_mainWindowBG = RGB(32, 32, 32);
	m_searchTextBoxBG = RGB(43, 43, 43);
	m_searchTextBoxBorder = RGB(61, 61, 61);
	m_searchTextBoxFocusBG = RGB(31, 31, 31);
	m_searchTextBoxFocusText = RGB(255, 255, 255);
	m_searchTextBoxFocusBorder = m_accentColor;
	m_searchTextHighlight = m_accentColor;

	m_groupTreeBG = RGB(32, 32, 32);
	m_groupTreeText = RGB(243, 243, 243);

	m_descriptionWindowBG = RGB(36, 36, 36);
	m_descriptionWindowText = RGB(243, 243, 243);

	m_captionButtonHoverBG = RGB(56, 56, 56);
	m_captionCloseHoverBG = RGB(196, 43, 28);

	// Modern scrollbar defaults - slim Win11 pill look
	m_scrollBarThumb = RGB(111, 111, 111);
	m_scrollBarThumbHover = RGB(158, 158, 158);
	m_scrollBarTrack = RGB(32, 32, 32);

	m_captionSize = 32;
	m_captionFontSize = 13;
	m_cornerRadius = 6;
}

void CTheme::DeriveMissingWin11Colors(bool loadedHover, bool loadedCardBorder, bool loadedAccent,
	bool loadedSubtleText, bool loadedDivider, bool loadedSearchBG, bool loadedSearchBorder,
	bool loadedCaptionBtnHover, bool loadedScrollThumb, bool loadedScrollThumbHover, bool loadedScrollTrack)
{
	m_isDark = Win11Style::IsDarkColor(m_mainWindowBG);

	if (!loadedAccent)
	{
		m_accentColor = m_isDark ? RGB(96, 205, 255) : RGB(0, 103, 192);
	}
	if (!loadedHover)
	{
		m_listBoxHoverBG = m_isDark
			? Win11Style::BlendColor(m_ListBoxOddRowsBG, RGB(255, 255, 255), 0.06f)
			: Win11Style::BlendColor(m_ListBoxOddRowsBG, RGB(0, 0, 0), 0.04f);
	}
	if (!loadedCardBorder)
	{
		m_listBoxCardBorder = m_isDark
			? Win11Style::BlendColor(m_mainWindowBG, RGB(255, 255, 255), 0.09f)
			: Win11Style::BlendColor(m_mainWindowBG, RGB(0, 0, 0), 0.07f);
	}
	if (!loadedSubtleText)
	{
		m_subtleTextColor = Win11Style::BlendColor(m_ListBoxOddRowsText, m_ListBoxOddRowsBG, 0.42f);
		m_listSmallQuickPasteIndexColor = m_subtleTextColor;
	}
	else
	{
		m_listSmallQuickPasteIndexColor = m_subtleTextColor;
	}
	if (!loadedDivider)
	{
		m_dividerColor = m_isDark
			? Win11Style::BlendColor(m_mainWindowBG, RGB(255, 255, 255), 0.10f)
			: Win11Style::BlendColor(m_mainWindowBG, RGB(0, 0, 0), 0.08f);
	}
	if (!loadedSearchBG)
	{
		m_searchTextBoxBG = m_isDark
			? Win11Style::BlendColor(m_mainWindowBG, RGB(255, 255, 255), 0.05f)
			: Win11Style::BlendColor(m_mainWindowBG, RGB(255, 255, 255), 0.90f);
	}
	if (!loadedSearchBorder)
	{
		m_searchTextBoxBorder = m_dividerColor;
	}
	if (!loadedCaptionBtnHover)
	{
		m_captionButtonHoverBG = m_isDark
			? Win11Style::BlendColor(m_CaptionRight, RGB(255, 255, 255), 0.10f)
			: Win11Style::BlendColor(m_CaptionRight, RGB(0, 0, 0), 0.07f);
	}
	if (!loadedScrollTrack)
	{
		m_scrollBarTrack = m_mainWindowBG;
	}
	if (!loadedScrollThumb)
	{
		m_scrollBarThumb = m_isDark
			? Win11Style::BlendColor(m_mainWindowBG, RGB(255, 255, 255), 0.32f)
			: Win11Style::BlendColor(m_mainWindowBG, RGB(0, 0, 0), 0.35f);
	}
	if (!loadedScrollThumbHover)
	{
		m_scrollBarThumbHover = m_isDark
			? Win11Style::BlendColor(m_mainWindowBG, RGB(255, 255, 255), 0.52f)
			: Win11Style::BlendColor(m_mainWindowBG, RGB(0, 0, 0), 0.55f);
	}
}

bool CTheme::Load(CString csTheme, bool bHeaderOnly, bool bCheckLastWriteTime)
{
	bool followWindows10Theme = false;
	if (csTheme.IsEmpty())
	{
		followWindows10Theme = true;

		if (DarkAppWindows10Setting())
		{
			csTheme = _T("Win11Dark");
			Log(_T("Loading Win11Dark theme based on windows dark mode setting"));
		}
	}

	if (csTheme.IsEmpty() || csTheme == _T("Ditto") || csTheme == _T("(Default)") || csTheme == _T("(Ditto)"))
	{
		LoadDefaults();

		if (followWindows10Theme)
		{
			LoadWindowsAccentColor();
		}

		m_LastWriteTime = 0;
		m_lastTheme = _T("");

		Log(_T("Loading default Windows 11 Light values for themes"));

		return false;
	}

	CString csPath = CGetSetOptions::GetPath(PATH_THEMES);
	csPath += csTheme;
	csPath += ".xml";

	__int64 LastWrite = GetLastWriteTime(csPath);

	if(bCheckLastWriteTime)
	{	
		if(m_lastTheme == csTheme &&
			LastWrite == m_LastWriteTime)
		{
			return true;
		}
	}

	if (csTheme.CompareNoCase(_T("Win11Dark")) == 0)
	{
		LoadWin11DarkDefaults();
	}
	else
	{
		LoadDefaults();
	}

	m_LastWriteTime = LastWrite;
	m_lastTheme = csTheme;

	Log(StrF(_T("Loading Theme %s"), csPath));

	TiXmlDocument doc;
	if(!doc.LoadFile(csPath.GetBuffer()))
	{
		m_csLastError.Format(_T("Error loading Theme %s - reason = %s"), csPath, doc.ErrorDesc());
		Log(m_csLastError);

		// Graceful built-in fallback for Win11 presets when XML file isn't deployed yet
		if (csTheme.CompareNoCase(_T("Win11Dark")) == 0)
		{
			LoadWin11DarkDefaults();
			if (followWindows10Theme)
			{
				LoadWindowsAccentColor();
			}
			return true;
		}
		if (csTheme.CompareNoCase(_T("Win11Light")) == 0)
		{
			LoadDefaults();
			if (followWindows10Theme)
			{
				LoadWindowsAccentColor();
			}
			return true;
		}

		ASSERT(!m_csLastError);
		return false;
	}

	TiXmlElement *ItemHeader = doc.FirstChildElement("Ditto_Theme_File");
	if(!ItemHeader)
	{
		m_csLastError.Format(_T("Error finding the section Ditto_Theme_File"));
		ASSERT(!m_csLastError);
		Log(m_csLastError);
		return false;
	}

	CString csVersion = ItemHeader->Attribute("Version");
	m_lFileVersion = ATOI(csVersion);
	m_csAuthor = ItemHeader->Attribute("Author");
	m_csNotes = ItemHeader->Attribute("Notes");

	if(bHeaderOnly)
		return true;

	int useWin11Int = 1;
	if (LoadInt(ItemHeader, "UseWin11Style", useWin11Int))
	{
		m_useWin11Style = (useWin11Int != 0);
	}

	LoadColor(ItemHeader, "CaptionLeft", m_CaptionLeft);
	LoadColor(ItemHeader, "CaptionRight", m_CaptionRight);
	LoadColor(ItemHeader, "CaptionLeftTopMost", m_CaptionLeftTopMost);
	LoadColor(ItemHeader, "CaptionRightTopMost", m_CaptionRightTopMost);
	LoadColor(ItemHeader, "CaptionLeftNotConnected", m_CaptionLeftNotConnected);
	LoadColor(ItemHeader, "CaptionRightNotConnected", m_CaptionRightNotConnected);
	LoadColor(ItemHeader, "CaptionTextColor", m_CaptionTextColor);
	LoadColor(ItemHeader, "ListBoxOddRowsBG", m_ListBoxOddRowsBG);
	LoadColor(ItemHeader, "ListBoxEvenRowsBG", m_ListBoxEvenRowsBG);
	LoadColor(ItemHeader, "ListBoxOddRowsText", m_ListBoxOddRowsText);
	LoadColor(ItemHeader, "ListBoxEvenRowsText", m_ListBoxEvenRowsText);
	LoadColor(ItemHeader, "ListBoxSelectedBG", m_ListBoxSelectedBG);
	LoadColor(ItemHeader, "ListBoxSelectedNoFocusBG", m_ListBoxSelectedNoFocusBG);
	LoadColor(ItemHeader, "ListBoxSelectedText", m_ListBoxSelectedText);
	LoadColor(ItemHeader, "ListBoxSelectedNoFocusText", m_ListBoxSelectedNoFocusText);
	bool loadedHover = LoadColor(ItemHeader, "ListBoxHoverBG", m_listBoxHoverBG);
	bool loadedCardBorder = LoadColor(ItemHeader, "ListBoxCardBorder", m_listBoxCardBorder);
	LoadColor(ItemHeader, "ClipPastedColor", m_clipPastedColor);
	bool loadedAccent = LoadColor(ItemHeader, "AccentColor", m_accentColor);
	bool loadedSubtleText = LoadColor(ItemHeader, "SubtleTextColor", m_subtleTextColor);
	bool loadedDivider = LoadColor(ItemHeader, "DividerColor", m_dividerColor);
	LoadColor(ItemHeader, "MainWindowBG", m_mainWindowBG);
	bool loadedSearchBG = LoadColor(ItemHeader, "SearchTextBoxBG", m_searchTextBoxBG);
	bool loadedSearchBorder = LoadColor(ItemHeader, "SearchTextBoxBorder", m_searchTextBoxBorder);
	LoadColor(ItemHeader, "SearchTextBoxFocusBG", m_searchTextBoxFocusBG);
	LoadColor(ItemHeader, "SearchTextBoxFocusText", m_searchTextBoxFocusText);
	LoadColor(ItemHeader, "SearchTextBoxFocusBorder", m_searchTextBoxFocusBorder);
	LoadColor(ItemHeader, "SearchTextHighlight", m_searchTextHighlight);

	LoadColor(ItemHeader, "Border", m_Border);
	LoadColor(ItemHeader, "BorderTopMost", m_BorderTopMost);
	LoadColor(ItemHeader, "BorderNotConnected", m_BorderNotConnected);

	LoadColor(ItemHeader, "GroupTreeBG", m_groupTreeBG);
	LoadColor(ItemHeader, "GroupTreeText", m_groupTreeText);
	
	LoadInt(ItemHeader, "CaptionSize", m_captionSize);
	LoadInt(ItemHeader, "CaptionFontSize", m_captionFontSize);
	LoadInt(ItemHeader, "CornerRadius", m_cornerRadius);

	LoadColor(ItemHeader, "DescriptionWindowBG", m_descriptionWindowBG);
	LoadColor(ItemHeader, "DescriptionWindowText", m_descriptionWindowText);

	bool loadedCaptionBtnHover = LoadColor(ItemHeader, "CaptionButtonHoverBG", m_captionButtonHoverBG);
	LoadColor(ItemHeader, "CaptionCloseHoverBG", m_captionCloseHoverBG);

	// Modern scrollbar colors
	bool loadedScrollThumb = LoadColor(ItemHeader, "ScrollBarThumb", m_scrollBarThumb);
	bool loadedScrollThumbHover = LoadColor(ItemHeader, "ScrollBarThumbHover", m_scrollBarThumbHover);
	bool loadedScrollTrack = LoadColor(ItemHeader, "ScrollBarTrack", m_scrollBarTrack);

	DeriveMissingWin11Colors(loadedHover, loadedCardBorder, loadedAccent,
		loadedSubtleText, loadedDivider, loadedSearchBG, loadedSearchBorder,
		loadedCaptionBtnHover, loadedScrollThumb, loadedScrollThumbHover, loadedScrollTrack);

	if (followWindows10Theme)
	{
		LoadWindowsAccentColor();
	}

	return true;
}

void CTheme::LoadWindowsAccentColor()
{
	COLORREF accent = Win11Style::GetSystemAccentColor(m_isDark);
	m_accentColor = accent;
	m_BorderTopMost = accent;
	m_searchTextBoxFocusBorder = accent;
	m_searchTextHighlight = accent;
	if (!m_isDark)
	{
		m_ListBoxSelectedBG = Win11Style::BlendColor(m_ListBoxOddRowsBG, accent, 0.11f);
	}
	else
	{
		m_ListBoxSelectedBG = Win11Style::BlendColor(m_ListBoxOddRowsBG, accent, 0.18f);
	}
}

COLORREF HslToRgb(float h, float s, float l)
{
	if (s == 0.0f)
	{
		// Grayscale, achromatic
		BYTE gray = static_cast<BYTE>(l * 255.0f + 0.5f);
		return RGB(gray, gray, gray);
	}

	auto hueToRgb = [](float p, float q, float t) -> float
	{
		if (t < 0.0f) t += 1.0f;
		if (t > 1.0f) t -= 1.0f;
		if (t < 1.0f / 6.0f) return p + (q - p) * 6.0f * t;
		if (t < 1.0f / 2.0f) return q;
		if (t < 2.0f / 3.0f) return p + (q - p) * (2.0f / 3.0f - t) * 6.0f;
		return p;
	};

	float q = l < 0.5f ? l * (1.0f + s) : l + s - l * s;
	float p = 2.0f * l - q;
	float h_norm = h / 360.0f;

	float r_f = hueToRgb(p, q, h_norm + 1.0f / 3.0f);
	float g_f = hueToRgb(p, q, h_norm);
	float b_f = hueToRgb(p, q, h_norm - 1.0f / 3.0f);

	BYTE r = static_cast<BYTE>(r_f * 255.0f + 0.5f);
	BYTE g = static_cast<BYTE>(g_f * 255.0f + 0.5f);
	BYTE b = static_cast<BYTE>(b_f * 255.0f + 0.5f);

	return RGB(r, g, b);
}

bool CTheme::LoadColor(TiXmlElement *pParent, CStringA csNode, COLORREF &Color)
{
	int intValue = 0;
	return LoadElement(pParent, csNode, Color, intValue);
}

bool CTheme::LoadInt(TiXmlElement *pParent, CStringA csNode, int &intValue)
{
	COLORREF colorValue = 0;
	return LoadElement(pParent, csNode, colorValue, intValue);
}

bool CTheme::LoadElement(TiXmlElement *pParent, CStringA csNode, COLORREF &Color, int &intValue)
{
	TiXmlElement *pColorNode = pParent->FirstChildElement(csNode);
	if(pColorNode == NULL)
	{
		m_csLastError.Format(_T("Theme Load, error loading Node = %s"), csNode);
		Log(m_csLastError);
		return false;
	}

	TiXmlNode *pColor = pColorNode->FirstChild();
	if(pColor == NULL)
	{
		m_csLastError.Format(_T("Theme Load, error getting node text for = %s"), csNode);
		Log(m_csLastError);
		return false;
	}
	
	CString csColor = pColor->Value();
	csColor.Trim();

	if (csColor.IsEmpty())
	{
		return false;
	}

	if (csColor.GetLength() > 4 && csColor.Left(4).CompareNoCase(_T("rgb(")) == 0)
	{
		CString values = csColor.Mid(4, csColor.GetLength() - 5);
		values.Trim();

		CTokenizer token(values, _T(", "));
		CString csR, csG, csB;

		token.Next(csR);
		token.Next(csG);
		token.Next(csB);

		csR.Trim();
		csG.Trim();
		csB.Trim();

		if (!csR.IsEmpty() && csG.IsEmpty() && csB.IsEmpty())
		{
			Color = ATOI(csR);
		}
		else if (!csR.IsEmpty() && !csG.IsEmpty() && !csB.IsEmpty())
		{
			Color = RGB(ATOI(csR), ATOI(csG), ATOI(csB));
		}
		else
		{
			m_csLastError.Format(_T("Theme Load, malformed/incomplete RGB value for Node = %s, Value = %s"), csNode, csColor);
			Log(m_csLastError);
			return false;
		}
	}
	else if (csColor.GetLength() > 4 && csColor.Left(4).CompareNoCase(_T("hsl(")) == 0)
	{
		CString values = csColor.Mid(4, csColor.GetLength() - 5);
		values.Trim();

		CTokenizer token(values, _T(", %"));
		CString csH, csS, csL;

		token.Next(csH);
		token.Next(csS);
		token.Next(csL);

		csH.Trim();
		csS.Trim();
		csL.Trim();

		if (!csH.IsEmpty() && !csS.IsEmpty() && !csL.IsEmpty())
		{
			float h = (float)_tstof(csH);
			float s = (float)_tstof(csS);
			float l = (float)_tstof(csL);

			s = max(0.0f, min(100.0f, s)) / 100.0f;
			l = max(0.0f, min(100.0f, l)) / 100.0f;

			Color = HslToRgb(h, s, l);
		}
		else
		{
			m_csLastError.Format(_T("Theme Load, malformed/incomplete HSL value for Node = %s, Value = %s"), csNode, csColor);
			Log(m_csLastError);
			return false;
		}
	}
	else if (csColor.GetAt(0) == _T('#') && csColor.GetLength() == 7)
	{
		long r = _tcstol(csColor.Mid(1, 2), NULL, 16);
		long g = _tcstol(csColor.Mid(3, 2), NULL, 16);
		long b = _tcstol(csColor.Mid(5, 2), NULL, 16);

		Color = RGB(r, g, b);
	}
	else
	{
		intValue = ATOI(csColor);
		Color = (COLORREF)intValue;
	}

	return true;
}