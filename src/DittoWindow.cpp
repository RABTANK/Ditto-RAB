#include "stdafx.h"
#include ".\dittowindow.h"
#include "CP_Main.h"
#include "Options.h"
#include "Win11Style.h"
#include <ShellScalingAPI.h>

CDittoWindow::CDittoWindow(void)
{
	m_captionBorderWidth = m_dpi.Scale(32);
	m_captionFontSize = 13;

	m_borderSize = 1;
	m_bMouseOverChevron = false;
	m_bMouseDownOnChevron = false;
	m_bMouseDownOnClose = false;
	m_bMouseOverClose = false;
	m_bMouseDownOnMinimize = false;
	m_bMouseOverMinimize = false;
	m_bMouseDownOnMaximize = false;
	m_bMouseOverMaximize = false;
	m_bTrackingNcLeave = false;
	m_bDrawClose = true;
	m_bDrawChevron = true;
	m_bDrawMaximize = true;
	m_bDrawMinimize = true;
	m_bMinimized = false;
	m_crCloseBT.SetRectEmpty();
	m_crChevronBT.SetRectEmpty();
	m_crMaximizeBT.SetRectEmpty();
	m_crMinimizeBT.SetRectEmpty();
	m_CaptionColorLeft = RGB(243, 243, 243);
	m_CaptionColorRight = RGB(243, 243, 243);
	m_CaptionTextColor = RGB(26, 26, 26);
	m_border = RGB(214, 214, 214);
	m_sendWMClose = true;
	m_customWindowTitle = _T("");
	m_useCustomWindowTitle = false;
	m_buttonDownOnCaption = false;
	m_crFullSizeWindow.SetRectEmpty();	
	m_captionPosition = CAPTION_RIGHT;
	
}

CDittoWindow::~CDittoWindow(void)
{
}

void CDittoWindow::DoCreate(CWnd *pWnd)
{
	m_dpi.SetHwnd(pWnd->m_hWnd);
	m_borderSize = max(1, m_dpi.Scale(1));

	LPCTSTR fontName = Win11Style::GetCaptionFontName();

	m_VertFont.CreateFont(-m_dpi.Scale(m_captionFontSize), 0, -900, 0, FW_MEDIUM, FALSE, FALSE, 0, DEFAULT_CHARSET,
							OUT_DEFAULT_PRECIS,	CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, 
							DEFAULT_PITCH|FF_SWISS, fontName);

	m_HorFont.CreateFont(-m_dpi.Scale(m_captionFontSize), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, 0, DEFAULT_CHARSET,
						OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,
						DEFAULT_PITCH|FF_SWISS, fontName);

	SetTitleTextHeight(pWnd);

	Win11Style::ApplyWindowFrame(pWnd->GetSafeHwnd(), CGetSetOptions::m_Theme.IsDark(), m_border, CGetSetOptions::m_Theme.UseWin11Style());
	
	m_closeButton.LoadStdImageDPI(m_dpi.GetDPI(), Close_Black_16_16, Close_Black_20_20, Close_Black_24_24, Close_Black_28, Close_Black_32_32, _T("PNG"), close_36, close_40, close_44, close_48, close_52, close_56);
	m_chevronRightButton.LoadStdImageDPI(m_dpi.GetDPI(), ChevronRight_Black_16_16, ChevronRight_Black_20_20, ChevronRight_Black_24_24, ChevronRight_Black_28, ChevronRight_Black_32_32, _T("PNG"), ChevronRight_Black_36, ChevronRight_Black_40, ChevronRight_Black_44, ChevronRight_Black_48, ChevronRight_Black_52, ChevronRight_Black_56);
	m_chevronLeftButton.LoadStdImageDPI(m_dpi.GetDPI(), ChevronLeft_Black_16_16, ChevronLeft_Black_20_20, ChevronLeft_Black_24_24, ChevronLeft_Black_28, ChevronLeft_Black_32_32, _T("PNG"), ChevronLeft_Black_36, ChevronLeft_Black_40, ChevronLeft_Black_44, ChevronLeft_Black_48, ChevronLeft_Black_52, ChevronLeft_Black_56);
	m_maximizeButton.LoadStdImageDPI(m_dpi.GetDPI(), IDB_MAXIMIZE_16_16, maximize_20, maximize_24, maximize_28, maximize_32, _T("PNG"), maximize_36, maximize_40, maximize_44, maximize_48, maximize_52, maximize_56);
	m_minimizeButton.LoadStdImageDPI(m_dpi.GetDPI(), minimize_16, minimize_20, minimize_24, minimize_28, minimize_32, _T("PNG"), minimize_36, minimize_40, minimize_44, minimize_48, minimize_52, minimize_56);
	//m_windowIcon.LoadStdImageDPI(NewWindowIcon_24_14, NewWindowIcon_30, NewWindowIcon_36, NewWindowIcon_48, _T("PNG"));
}

void CDittoWindow::DoNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS FAR* lpncsp)
{
	//Decrease the client area	
	if (m_captionPosition == CAPTION_LEFT)
		lpncsp->rgrc[0].left += m_captionBorderWidth;
	else
		lpncsp->rgrc[0].left += m_borderSize;

	if (m_captionPosition == CAPTION_TOP)
		lpncsp->rgrc[0].top += m_captionBorderWidth;
	else
		lpncsp->rgrc[0].top += m_borderSize;

	if (m_captionPosition == CAPTION_RIGHT)
		lpncsp->rgrc[0].right -= m_captionBorderWidth;
	else
		lpncsp->rgrc[0].right -= m_borderSize;

	if (m_captionPosition == CAPTION_BOTTOM)
		lpncsp->rgrc[0].bottom -= m_captionBorderWidth;
	else
		lpncsp->rgrc[0].bottom -= m_borderSize;
}

UINT CDittoWindow::DoNcHitTest(CWnd *pWnd, CPoint point) 
{
	CRect crWindow;
	pWnd->GetWindowRect(crWindow);

	if(crWindow.PtInRect(point) == false)
	{
		return -1;
	}
	
	int x = point.x - crWindow.left;
	int y = point.y - crWindow.top;

	CPoint myLocal(x, y);

	//http://stackoverflow.com/questions/521147/the-curious-problem-of-the-missing-wm-nclbuttonup-message-when-a-window-isnt-ma
	//workaround for l button up not coming after a lbutton down
	if (m_crCloseBT.PtInRect(myLocal) ||
		m_crChevronBT.PtInRect(myLocal) ||
		m_crMinimizeBT.PtInRect(myLocal) ||
		m_crMaximizeBT.PtInRect(myLocal))
	{
		return HTBORDER;;
	}

	int resizeGrip = max(m_dpi.Scale(5), m_borderSize * 4);
	if(m_bMinimized == false)
	{
		if ((point.y < crWindow.top + resizeGrip) &&
			(point.x < crWindow.left + resizeGrip))
			return HTTOPLEFT;
		else if ((point.y < crWindow.top + resizeGrip) &&
			(point.x > crWindow.right - resizeGrip))
			return HTTOPRIGHT;
		else if ((point.y > crWindow.bottom - resizeGrip) &&
			(point.x > crWindow.right - resizeGrip))
			return HTBOTTOMRIGHT;
		else if ((point.y > crWindow.bottom - resizeGrip) &&
			(point.x < crWindow.left + resizeGrip))
			return HTBOTTOMLEFT;
	}

	int edgeGrip = max(m_dpi.Scale(3), m_borderSize * 2);
	if((((m_captionPosition == CAPTION_TOP) || (m_captionPosition == CAPTION_BOTTOM)) &&
		(m_bMinimized)) == false)
	{
		if (point.y < crWindow.top + edgeGrip)
			return HTTOP;
		if (point.y > crWindow.bottom - edgeGrip)
			return HTBOTTOM;
	}

	if((((m_captionPosition == CAPTION_LEFT) || (m_captionPosition == CAPTION_RIGHT)) &&
		(m_bMinimized)) == false)
	{
		if (point.x > crWindow.right - edgeGrip)
			return HTRIGHT;
		if (point.x < crWindow.left + edgeGrip)
			return HTLEFT;
	}

	if (m_captionPosition == CAPTION_RIGHT)
	{
		if (point.x > crWindow.right - m_captionBorderWidth)
			return HTCAPTION;
	}
	if (m_captionPosition == CAPTION_BOTTOM)
	{
		if(point.y > crWindow.bottom - m_captionBorderWidth)
			return HTCAPTION;
	}
	if (m_captionPosition == CAPTION_LEFT)
	{
		if (point.x < crWindow.left + m_captionBorderWidth)
			return HTCAPTION;
	}
	if (m_captionPosition == CAPTION_TOP)
	{
		if (point.y < crWindow.top + m_captionBorderWidth)
			return HTCAPTION;
	}

	return -1;
}

int CDittoWindow::IndexToPos(int index, bool horizontal)
{
	switch (index)
	{
	case 0:
		if (horizontal)
		{
			return m_dpi.Scale(24);
		}
		else
		{
			return m_dpi.Scale(8);
		}
		break;
	case 1:
		if (horizontal)
		{
			return m_dpi.Scale(48);
		}
		else
		{
			return m_dpi.Scale(32);
		}
		break;
	case 2:

		if (horizontal)
		{
			return m_dpi.Scale(72);
		}
		else
		{
			return m_dpi.Scale(56);
		}
		break;
	case 3:
		if (horizontal)
		{
			return m_dpi.Scale(96);
		}
		else
		{
			return m_dpi.Scale(80);
		}
		break;
	case 4:
		if (horizontal)
		{
			return m_dpi.Scale(104);
		}
		else
		{
			return m_dpi.Scale(104);
		}
		break;
	}

	return 0;
}

void CDittoWindow::DoNcPaint(CWnd *pWnd)
{
	CWindowDC dc(pWnd);

	CRect rcFrame;
	pWnd->GetWindowRect(rcFrame);
	int lWidth = rcFrame.Width();
	int lHeight = rcFrame.Height();

	if (lWidth <= 0 || lHeight <= 0)
		return;

	bool useWin11 = CGetSetOptions::m_Theme.UseWin11Style();
	int border = m_borderSize;

	// Draw crisp outer border
	CRect rcBorder(0, 0, lWidth, lHeight);
	for (int x = 0; x < border; x++)
	{
		dc.Draw3dRect(rcBorder, m_border, m_border);
		rcBorder.DeflateRect(1, 1, 1, 1);
	}

	m_crCloseBT.SetRectEmpty();
	m_crChevronBT.SetRectEmpty();
	m_crMaximizeBT.SetRectEmpty();
	m_crMinimizeBT.SetRectEmpty();

	int index = 0;
	int closeIndex = -1;
	int chevronIndex = -1;
	int minIndex = -1;
	int maxIndex = -1;

	if (m_bDrawClose)
		closeIndex = index++;
	if (m_bDrawChevron)
		chevronIndex = index++;
	if (m_bDrawMaximize)
		maxIndex = index++;
	if (m_bDrawMinimize)
		minIndex = index++;

	int captionThickness = max(1, m_captionBorderWidth - border);
	BOOL bVertical = (m_captionPosition == CAPTION_LEFT || m_captionPosition == CAPTION_RIGHT);

	CRect captionRect;
	CRect dividerRect;
	CRect textRect;

	int btnPad = m_dpi.Scale(3);
	int btnStepH = m_dpi.Scale(34);
	int btnStepV = m_dpi.Scale(28);
	int btnSizeH = m_dpi.Scale(30);
	int btnSizeV = m_dpi.Scale(24);

	if (m_captionPosition == CAPTION_RIGHT)
	{
		captionRect.SetRect(rcBorder.right - captionThickness, rcBorder.top, rcBorder.right, rcBorder.bottom);
		dividerRect.SetRect(captionRect.left, captionRect.top, captionRect.left + m_dpi.Scale(1), captionRect.bottom);

		int btnLeft = captionRect.left + btnPad;
		int btnRight = captionRect.right - btnPad;
		int topBase = captionRect.top + m_dpi.Scale(4);

		if (closeIndex >= 0) m_crCloseBT.SetRect(btnLeft, topBase + closeIndex * btnStepV, btnRight, topBase + closeIndex * btnStepV + btnSizeV);
		if (chevronIndex >= 0) m_crChevronBT.SetRect(btnLeft, topBase + chevronIndex * btnStepV, btnRight, topBase + chevronIndex * btnStepV + btnSizeV);
		if (maxIndex >= 0) m_crMaximizeBT.SetRect(btnLeft, topBase + maxIndex * btnStepV, btnRight, topBase + maxIndex * btnStepV + btnSizeV);
		if (minIndex >= 0) m_crMinimizeBT.SetRect(btnLeft, topBase + minIndex * btnStepV, btnRight, topBase + minIndex * btnStepV + btnSizeV);

		int textTop = topBase + index * btnStepV + m_dpi.Scale(10);
		textRect.SetRect(captionRect.right, textTop, captionRect.left, captionRect.bottom - m_dpi.Scale(8));
		m_crWindowIconBT.SetRect(captionRect.left, captionRect.bottom - m_dpi.Scale(28), captionRect.right, captionRect.bottom);
	}
	else if (m_captionPosition == CAPTION_LEFT)
	{
		captionRect.SetRect(rcBorder.left, rcBorder.top, rcBorder.left + captionThickness, rcBorder.bottom);
		dividerRect.SetRect(captionRect.right - m_dpi.Scale(1), captionRect.top, captionRect.right, captionRect.bottom);

		int btnLeft = captionRect.left + btnPad;
		int btnRight = captionRect.right - btnPad;
		int topBase = captionRect.top + m_dpi.Scale(4);

		if (closeIndex >= 0) m_crCloseBT.SetRect(btnLeft, topBase + closeIndex * btnStepV, btnRight, topBase + closeIndex * btnStepV + btnSizeV);
		if (chevronIndex >= 0) m_crChevronBT.SetRect(btnLeft, topBase + chevronIndex * btnStepV, btnRight, topBase + chevronIndex * btnStepV + btnSizeV);
		if (maxIndex >= 0) m_crMaximizeBT.SetRect(btnLeft, topBase + maxIndex * btnStepV, btnRight, topBase + maxIndex * btnStepV + btnSizeV);
		if (minIndex >= 0) m_crMinimizeBT.SetRect(btnLeft, topBase + minIndex * btnStepV, btnRight, topBase + minIndex * btnStepV + btnSizeV);

		int textTop = topBase + index * btnStepV + m_dpi.Scale(10);
		textRect.SetRect(captionRect.right, textTop, captionRect.left, captionRect.bottom - m_dpi.Scale(8));
		m_crWindowIconBT.SetRect(captionRect.left, captionRect.bottom - m_dpi.Scale(28), captionRect.right, captionRect.bottom);
	}
	else if (m_captionPosition == CAPTION_TOP)
	{
		captionRect.SetRect(rcBorder.left, rcBorder.top, rcBorder.right, rcBorder.top + captionThickness);
		dividerRect.SetRect(captionRect.left, captionRect.bottom - m_dpi.Scale(1), captionRect.right, captionRect.bottom);

		int btnTop = captionRect.top + btnPad;
		int btnBottom = captionRect.bottom - btnPad;
		int rightBase = captionRect.right - m_dpi.Scale(4);

		if (closeIndex >= 0) m_crCloseBT.SetRect(rightBase - (closeIndex + 1) * btnStepH + (btnStepH - btnSizeH), btnTop, rightBase - closeIndex * btnStepH, btnBottom);
		if (chevronIndex >= 0) m_crChevronBT.SetRect(rightBase - (chevronIndex + 1) * btnStepH + (btnStepH - btnSizeH), btnTop, rightBase - chevronIndex * btnStepH, btnBottom);
		if (maxIndex >= 0) m_crMaximizeBT.SetRect(rightBase - (maxIndex + 1) * btnStepH + (btnStepH - btnSizeH), btnTop, rightBase - maxIndex * btnStepH, btnBottom);
		if (minIndex >= 0) m_crMinimizeBT.SetRect(rightBase - (minIndex + 1) * btnStepH + (btnStepH - btnSizeH), btnTop, rightBase - minIndex * btnStepH, btnBottom);

		int buttonsLeft = rightBase - index * btnStepH - m_dpi.Scale(8);
		textRect.SetRect(captionRect.left + m_dpi.Scale(12), captionRect.top, buttonsLeft, captionRect.bottom - m_dpi.Scale(1));
		m_crWindowIconBT.SetRect(captionRect.left + m_dpi.Scale(10), captionRect.top, captionRect.left + m_dpi.Scale(34), captionRect.bottom);
	}
	else if (m_captionPosition == CAPTION_BOTTOM)
	{
		captionRect.SetRect(rcBorder.left, rcBorder.bottom - captionThickness, rcBorder.right, rcBorder.bottom);
		dividerRect.SetRect(captionRect.left, captionRect.top, captionRect.right, captionRect.top + m_dpi.Scale(1));

		int btnTop = captionRect.top + btnPad;
		int btnBottom = captionRect.bottom - btnPad;
		int rightBase = captionRect.right - m_dpi.Scale(4);

		if (closeIndex >= 0) m_crCloseBT.SetRect(rightBase - (closeIndex + 1) * btnStepH + (btnStepH - btnSizeH), btnTop, rightBase - closeIndex * btnStepH, btnBottom);
		if (chevronIndex >= 0) m_crChevronBT.SetRect(rightBase - (chevronIndex + 1) * btnStepH + (btnStepH - btnSizeH), btnTop, rightBase - chevronIndex * btnStepH, btnBottom);
		if (maxIndex >= 0) m_crMaximizeBT.SetRect(rightBase - (maxIndex + 1) * btnStepH + (btnStepH - btnSizeH), btnTop, rightBase - maxIndex * btnStepH, btnBottom);
		if (minIndex >= 0) m_crMinimizeBT.SetRect(rightBase - (minIndex + 1) * btnStepH + (btnStepH - btnSizeH), btnTop, rightBase - minIndex * btnStepH, btnBottom);

		int buttonsLeft = rightBase - index * btnStepH - m_dpi.Scale(8);
		textRect.SetRect(captionRect.left + m_dpi.Scale(12), captionRect.top + m_dpi.Scale(1), buttonsLeft, captionRect.bottom);
		m_crWindowIconBT.SetRect(captionRect.left + m_dpi.Scale(10), captionRect.top, captionRect.left + m_dpi.Scale(34), captionRect.bottom);
	}

	// Fill seamless unified caption background
	if (useWin11)
	{
		dc.FillSolidRect(captionRect, m_CaptionColorLeft);
		dc.FillSolidRect(dividerRect, CGetSetOptions::m_Theme.DividerColor());
	}
	else
	{
		dc.FillSolidRect(captionRect, m_CaptionColorLeft);
	}

	// Draw caption title text
	int nOldBKMode = dc.SetBkMode(TRANSPARENT);
	COLORREF oldColor = dc.SetTextColor(m_CaptionTextColor);

	CFont *pOldFont = bVertical ? dc.SelectObject(&m_VertFont) : dc.SelectObject(&m_HorFont);

	CString csText = m_customWindowTitle;
	if (m_useCustomWindowTitle == false)
	{
		pWnd->GetWindowText(csText);
	}

	if (!bVertical)
	{
		if (useWin11 && !csText.IsEmpty())
		{
			// Draw a subtle accent status indicator pill before the title on horizontal captions
			int dotSize = m_dpi.Scale(6);
			int dotX = textRect.left;
			int dotY = textRect.top + (textRect.Height() - dotSize) / 2;
			COLORREF dotColor = theApp.GetConnectCV() ? CGetSetOptions::m_Theme.AccentColor() : CGetSetOptions::m_Theme.BorderNotConnected();
			Gdiplus::Graphics g(dc.GetSafeHdc());
			g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
			Gdiplus::SolidBrush dotBrush(Gdiplus::Color(255, GetRValue(dotColor), GetGValue(dotColor), GetBValue(dotColor)));
			g.FillEllipse(&dotBrush, static_cast<float>(dotX), static_cast<float>(dotY), static_cast<float>(dotSize), static_cast<float>(dotSize));
			textRect.left += dotSize + m_dpi.Scale(8);
		}
		dc.DrawText(csText, textRect, DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_END_ELLIPSIS | DT_NOPREFIX);
	}
	else
	{
		int rectWidth = captionRect.Width();
		int centerOffset = (rectWidth - m_titleTextHeight) / 2;
		CRect vRect(captionRect.right - centerOffset, textRect.top, captionRect.left, textRect.bottom);
		dc.DrawText(csText, vRect, DT_SINGLELINE | DT_NOPREFIX);
	}

	dc.SelectObject(pOldFont);
	dc.SetTextColor(oldColor);
	dc.SetBkMode(nOldBKMode);

	DrawWindowIcon(dc, pWnd);
	DrawChevronBtn(dc, pWnd);
	DrawCloseBtn(dc, pWnd);
	DrawMaximizeBtn(dc, pWnd);
	DrawMinimizeBtn(dc, pWnd);
}

static void DrawFluentCaptionButton(CWindowDC& dc, CDPI& dpi, const CRect& rc, FluentGlyphType glyph,
	bool mouseOver, bool mouseDown, bool isClose)
{
	if (rc.IsRectEmpty())
		return;

	Gdiplus::Graphics g(dc.GetSafeHdc());
	g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

	float radius = static_cast<float>(dpi.Scale(5));
	Gdiplus::RectF btnRect(static_cast<float>(rc.left), static_cast<float>(rc.top),
		static_cast<float>(rc.Width()), static_cast<float>(rc.Height()));

	COLORREF iconColor = CGetSetOptions::m_Theme.CaptionTextColor();

	if (isClose && (mouseOver || mouseDown))
	{
		COLORREF bg = CGetSetOptions::m_Theme.CaptionCloseHoverBG();
		if (mouseDown)
		{
			bg = Win11Style::AdjustLuminance(bg, -20);
		}
		Win11Style::FillRoundRect(g, btnRect, radius, bg, 255);
		iconColor = RGB(255, 255, 255);
	}
	else if (mouseOver || mouseDown)
	{
		COLORREF bg = CGetSetOptions::m_Theme.CaptionButtonHoverBG();
		if (mouseDown)
		{
			bg = CGetSetOptions::m_Theme.IsDark()
				? Win11Style::AdjustLuminance(bg, -12)
				: Win11Style::AdjustLuminance(bg, -16);
		}
		Win11Style::FillRoundRect(g, btnRect, radius, bg, 255);
	}

	float glyphSize = static_cast<float>(dpi.Scale(13));
	Gdiplus::RectF glyphRect(
		btnRect.X + (btnRect.Width - glyphSize) * 0.5f,
		btnRect.Y + (btnRect.Height - glyphSize) * 0.5f,
		glyphSize, glyphSize);
	float stroke = max(1.1f, static_cast<float>(dpi.Scale(12)) / 10.0f);
	Win11Style::DrawFluentGlyph(g, glyph, glyphRect, iconColor, stroke, 255);
}

void CDittoWindow::DrawChevronBtn(CWindowDC &dc, CWnd *pWnd)
{
	if(m_bDrawChevron == false)
	{
		return;
	}

	if (CGetSetOptions::m_Theme.UseWin11Style())
	{
		FluentGlyphType glyph = m_bMinimized ? FluentGlyphType::ChevronLeft : FluentGlyphType::ChevronRight;
		if (m_captionPosition == CAPTION_LEFT)
			glyph = m_bMinimized ? FluentGlyphType::ChevronRight : FluentGlyphType::ChevronLeft;
		else if (m_captionPosition == CAPTION_TOP)
			glyph = m_bMinimized ? FluentGlyphType::ChevronDown : FluentGlyphType::Minimize;
		DrawFluentCaptionButton(dc, m_dpi, m_crChevronBT, glyph, m_bMouseOverChevron, m_bMouseDownOnChevron, false);
		return;
	}
		
	if(this->m_bMinimized)
	{
		m_chevronLeftButton.Draw(&dc, m_dpi, pWnd, m_crChevronBT, m_bMouseOverChevron, m_bMouseDownOnChevron);
	}
	else
	{
		m_chevronRightButton.Draw(&dc, m_dpi, pWnd, m_crChevronBT, m_bMouseOverChevron, m_bMouseDownOnChevron);
	}
}

void CDittoWindow::DrawWindowIcon(CWindowDC &dc, CWnd *pWnd)
{
	//m_windowIcon.Draw(&dc, pWnd, m_crWindowIconBT.left, m_crWindowIconBT.top, false, false);
}

void CDittoWindow::DrawCloseBtn(CWindowDC &dc, CWnd *pWnd)
{
	if(m_bDrawClose == false)
	{
		return;
	}

	if (CGetSetOptions::m_Theme.UseWin11Style())
	{
		DrawFluentCaptionButton(dc, m_dpi, m_crCloseBT, FluentGlyphType::Close, m_bMouseOverClose, m_bMouseDownOnClose, true);
		return;
	}
	
	m_closeButton.Draw(&dc, m_dpi, pWnd, m_crCloseBT, m_bMouseOverClose, m_bMouseDownOnClose);
}

void CDittoWindow::DrawMinimizeBtn(CWindowDC &dc, CWnd *pWnd)
{
	if(m_bDrawMinimize == false)
	{
		return;
	}

	if (CGetSetOptions::m_Theme.UseWin11Style())
	{
		DrawFluentCaptionButton(dc, m_dpi, m_crMinimizeBT, FluentGlyphType::Minimize, m_bMouseOverMinimize, m_bMouseDownOnMinimize, false);
		return;
	}

	m_minimizeButton.Draw(&dc, m_dpi, pWnd, m_crMinimizeBT, m_bMouseOverMinimize, m_bMouseDownOnMinimize);
}

void CDittoWindow::DrawMaximizeBtn(CWindowDC &dc, CWnd *pWnd)
{
	if(m_bDrawMaximize == false)
	{
		return;
	}

	if (CGetSetOptions::m_Theme.UseWin11Style())
	{
		FluentGlyphType glyph = (pWnd && (pWnd->GetStyle() & WS_MAXIMIZE)) ? FluentGlyphType::Restore : FluentGlyphType::Maximize;
		DrawFluentCaptionButton(dc, m_dpi, m_crMaximizeBT, glyph, m_bMouseOverMaximize, m_bMouseDownOnMaximize, false);
		return;
	}

	m_maximizeButton.Draw(&dc, m_dpi, pWnd, m_crMaximizeBT, m_bMouseOverMaximize, m_bMouseDownOnMaximize);
}

int CDittoWindow::DoNcLButtonDown(CWnd *pWnd, UINT nHitTest, CPoint point) 
{
	switch (nHitTest)
	{
	case HTCAPTION:
		m_buttonDownOnCaption = true;
		break;
	default:
		m_buttonDownOnCaption = false;
	}

	int buttonPressed = 0;
	CRect crWindow;
	pWnd->GetWindowRect(crWindow);
	CPoint clPoint(point.x - crWindow.left, point.y - crWindow.top);

	if(m_crCloseBT.PtInRect(clPoint))
	{
		m_bMouseDownOnClose = true;
		RedrawWindow(pWnd->m_hWnd, NULL, NULL, RDW_FRAME | RDW_INVALIDATE);
		buttonPressed = BUTTON_CLOSE;
	}
	else if(m_crChevronBT.PtInRect(clPoint))
	{
		m_bMouseDownOnChevron = true;
		RedrawWindow(pWnd->m_hWnd, NULL, NULL, RDW_FRAME | RDW_INVALIDATE);
		buttonPressed = BUTTON_CHEVRON;
	}
	else if(m_crMinimizeBT.PtInRect(clPoint))
	{
		m_bMouseDownOnMinimize = true;
		RedrawWindow(pWnd->m_hWnd, NULL, NULL, RDW_FRAME | RDW_INVALIDATE);
		buttonPressed = BUTTON_MINIMIZE;
	}
	else if(m_crMaximizeBT.PtInRect(clPoint))
	{
		m_bMouseDownOnMaximize = true;
		RedrawWindow(pWnd->m_hWnd, NULL, NULL, RDW_FRAME | RDW_INVALIDATE);
		buttonPressed = BUTTON_MAXIMIZE;
	}

	return buttonPressed;
}

long CDittoWindow::DoNcLButtonUp(CWnd *pWnd, UINT nHitTest, CPoint point) 
{
	m_buttonDownOnCaption = false;

	CRect crWindow;
	pWnd->GetWindowRect(crWindow);

	CPoint localPoint(point.x - crWindow.left, point.y - crWindow.top);

	long lRet = 0;
	if(m_bMouseDownOnClose)
	{
		m_bMouseDownOnClose = false;
		m_bMouseOverClose = false;

		RedrawWindow(pWnd->m_hWnd, NULL, NULL, RDW_FRAME | RDW_INVALIDATE);
		
		if(m_crCloseBT.PtInRect(localPoint))
		{
			if(m_sendWMClose)
			{
				pWnd->SendMessage(WM_CLOSE, 0, 0);
			}
			lRet = BUTTON_CLOSE;
		}
	}
	else if(m_bMouseDownOnChevron)
	{
		m_bMouseDownOnChevron = false;
		m_bMouseOverChevron = false;

		RedrawWindow(pWnd->m_hWnd, NULL, NULL, RDW_FRAME | RDW_INVALIDATE);

		if(m_crChevronBT.PtInRect(localPoint))
		{
			lRet = BUTTON_CHEVRON;
		}
	}
	else if(m_bMouseDownOnMinimize)
	{
		m_bMouseDownOnMinimize = false;
		m_bMouseOverMinimize = false;

		RedrawWindow(pWnd->m_hWnd, NULL, NULL, RDW_FRAME | RDW_INVALIDATE);

		if(m_crMinimizeBT.PtInRect(localPoint))
		{
			pWnd->ShowWindow(SW_MINIMIZE);
			lRet = BUTTON_MINIMIZE;
		}
	}
	else if(m_bMouseDownOnMaximize)
	{
		m_bMouseDownOnMaximize = false;
		m_bMouseOverMaximize = false;

		RedrawWindow(pWnd->m_hWnd, NULL, NULL, RDW_FRAME | RDW_INVALIDATE);

		if(m_crMaximizeBT.PtInRect(localPoint))
		{
			if(pWnd->GetStyle() & WS_MAXIMIZE)
				pWnd->ShowWindow(SW_RESTORE);
			else
				pWnd->ShowWindow(SW_SHOWMAXIMIZED);

			lRet = BUTTON_MAXIMIZE;
		}
	}

	return lRet;
}

void CDittoWindow::DoNcMouseMove(CWnd *pWnd, UINT nHitTest, CPoint point) 
{
	if (!pWnd || !pWnd->GetSafeHwnd())
		return;

	if (!m_bTrackingNcLeave)
	{
		TRACKMOUSEEVENT tme = {};
		tme.cbSize = sizeof(tme);
		tme.dwFlags = TME_LEAVE | TME_NONCLIENT;
		tme.hwndTrack = pWnd->m_hWnd;
		::TrackMouseEvent(&tme);
		m_bTrackingNcLeave = true;
	}

	CRect crWindow;
	pWnd->GetWindowRect(crWindow);
	CPoint localPoint(point.x - crWindow.left, point.y - crWindow.top);

	bool needRedraw = false;

	bool overClose = m_bDrawClose && m_crCloseBT.PtInRect(localPoint);
	if (overClose != m_bMouseOverClose) { m_bMouseOverClose = overClose; needRedraw = true; }

	bool overChevron = m_bDrawChevron && m_crChevronBT.PtInRect(localPoint);
	if (overChevron != m_bMouseOverChevron) { m_bMouseOverChevron = overChevron; needRedraw = true; }

	bool overMin = m_bDrawMinimize && m_crMinimizeBT.PtInRect(localPoint);
	if (overMin != m_bMouseOverMinimize) { m_bMouseOverMinimize = overMin; needRedraw = true; }

	bool overMax = m_bDrawMaximize && m_crMaximizeBT.PtInRect(localPoint);
	if (overMax != m_bMouseOverMaximize) { m_bMouseOverMaximize = overMax; needRedraw = true; }

	if (needRedraw)
	{
		RedrawWindow(pWnd->m_hWnd, NULL, NULL, RDW_FRAME | RDW_INVALIDATE);
	}
}

void CDittoWindow::DoNcMouseLeave(CWnd *pWnd)
{
	m_bTrackingNcLeave = false;
	bool needRedraw = m_bMouseOverClose || m_bMouseOverChevron || m_bMouseOverMinimize || m_bMouseOverMaximize;
	m_bMouseOverClose = false;
	m_bMouseOverChevron = false;
	m_bMouseOverMinimize = false;
	m_bMouseOverMaximize = false;

	if (needRedraw && pWnd && pWnd->GetSafeHwnd())
	{
		RedrawWindow(pWnd->m_hWnd, NULL, NULL, RDW_FRAME | RDW_INVALIDATE);
	}
}

bool CDittoWindow::DoPreTranslateMessage(MSG* pMsg) 
{
	return true;
}

void CDittoWindow::SetCaptionOn(CWnd *pWnd, int nPos, bool bOnstartup, int captionSize, int captionFontSize)
{
	m_captionFontSize = captionFontSize;

	LPCTSTR fontName = Win11Style::GetCaptionFontName();

	m_VertFont.DeleteObject();
	m_VertFont.CreateFont(-m_dpi.Scale(captionFontSize), 0, -900, 0, FW_MEDIUM, FALSE, FALSE, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
		DEFAULT_PITCH | FF_SWISS, fontName);

	m_HorFont.DeleteObject();
	m_HorFont.CreateFont(-m_dpi.Scale(captionFontSize), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
		DEFAULT_PITCH | FF_SWISS, fontName);

	SetTitleTextHeight(pWnd);

	m_captionPosition = nPos;

	int oldWidth = m_captionBorderWidth;
	m_captionBorderWidth = m_dpi.Scale(captionSize);

	Win11Style::ApplyWindowFrame(pWnd->GetSafeHwnd(), CGetSetOptions::m_Theme.IsDark(), m_border, CGetSetOptions::m_Theme.UseWin11Style());
		
	if(!bOnstartup)
	{
		pWnd->SetWindowPos(NULL, 0, 0, 0, 0, SWP_FRAMECHANGED|SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER);
	}

	pWnd->Invalidate();
	pWnd->RedrawWindow();

	if (oldWidth != m_captionBorderWidth)
	{
		::SetWindowPos(pWnd->m_hWnd, NULL, 0, 0, 0, 0, SWP_DRAWFRAME | SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE);
	}
}

void CDittoWindow::SetTitleTextHeight(CWnd *pWnd)
{
	CWindowDC dc(pWnd);
	CFont *pOldFont = dc.SelectObject(&m_HorFont);
	CRect size(0, 0, 0, 0);
	dc.DrawText(_T("W"), size, DT_CALCRECT);
	m_titleTextHeight = size.Height();
	dc.SelectObject(pOldFont);
}

bool CDittoWindow::SetCaptionColors(COLORREF left, COLORREF right, COLORREF border)
{
	m_CaptionColorLeft = left;
	m_CaptionColorRight = right;
	m_border = border;

	return true;
}

void CDittoWindow::SetCaptionTextColor(COLORREF color)
{
	m_CaptionTextColor = color;
}

void CDittoWindow::MinMaxWindow(CWnd *pWnd, long lOption)
{
	if ((m_bMinimized) && (lOption == FORCE_MIN))
		return;

	if ((m_bMinimized == false) && (lOption == FORCE_MAX))
		return;

	if (m_captionPosition == CAPTION_RIGHT)
	{
		if (m_bMinimized == false)
		{
			pWnd->GetWindowRect(m_crFullSizeWindow);
			pWnd->MoveWindow(m_crFullSizeWindow.right - m_captionBorderWidth,
				m_crFullSizeWindow.top, m_captionBorderWidth,
				m_crFullSizeWindow.Height());
			m_bMinimized = true;
			m_TimeMinimized = COleDateTime::GetCurrentTime();
		}
		else
		{
			CRect cr;
			pWnd->GetWindowRect(cr);
			pWnd->MoveWindow(cr.right - m_crFullSizeWindow.Width(),
				cr.top, m_crFullSizeWindow.Width(), cr.Height());

			m_crFullSizeWindow.SetRectEmpty();
			m_bMinimized = false;
			m_TimeMaximized = COleDateTime::GetCurrentTime();
			::SetForegroundWindow(pWnd->GetSafeHwnd());
		}
	}
	if (m_captionPosition == CAPTION_LEFT)
	{
		if (m_bMinimized == false)
		{
			pWnd->GetWindowRect(m_crFullSizeWindow);
			pWnd->MoveWindow(m_crFullSizeWindow.left,
				m_crFullSizeWindow.top, m_captionBorderWidth,
				m_crFullSizeWindow.Height());
			m_bMinimized = true;
			m_TimeMinimized = COleDateTime::GetCurrentTime();
		}
		else
		{
			CRect cr;
			pWnd->GetWindowRect(cr);
			pWnd->MoveWindow(cr.left, cr.top,
				m_crFullSizeWindow.Width(), cr.Height());

			m_crFullSizeWindow.SetRectEmpty();
			m_bMinimized = false;
			m_TimeMaximized = COleDateTime::GetCurrentTime();
			::SetForegroundWindow(pWnd->GetSafeHwnd());
		}
	}
	if (m_captionPosition == CAPTION_TOP)
	{
		if (m_bMinimized == false)
		{
			pWnd->GetWindowRect(m_crFullSizeWindow);
			pWnd->MoveWindow(m_crFullSizeWindow.left,
				m_crFullSizeWindow.top,
				m_crFullSizeWindow.Width(),
				m_captionBorderWidth);
			m_bMinimized = true;
			m_TimeMinimized = COleDateTime::GetCurrentTime();
		}
		else
		{
			CRect cr;
			pWnd->GetWindowRect(cr);
			pWnd->MoveWindow(cr.left, cr.top,
				cr.Width(), m_crFullSizeWindow.Height());

			m_crFullSizeWindow.SetRectEmpty();
			m_bMinimized = false;
			m_TimeMaximized = COleDateTime::GetCurrentTime();
			::SetForegroundWindow(pWnd->GetSafeHwnd());
		}
	}
	if (m_captionPosition == CAPTION_BOTTOM)
	{
		if (m_bMinimized == false)
		{
			pWnd->GetWindowRect(m_crFullSizeWindow);
			pWnd->MoveWindow(m_crFullSizeWindow.left,
				m_crFullSizeWindow.bottom - m_captionBorderWidth,
				m_crFullSizeWindow.Width(),
				m_captionBorderWidth);
			m_bMinimized = true;
			m_TimeMinimized = COleDateTime::GetCurrentTime();
		}
		else
		{
			CRect cr;
			pWnd->GetWindowRect(cr);
			pWnd->MoveWindow(cr.left,
				cr.bottom - m_crFullSizeWindow.Height(),
				cr.Width(), m_crFullSizeWindow.Height());

			m_crFullSizeWindow.SetRectEmpty();
			m_bMinimized = false;
			m_TimeMaximized = COleDateTime::GetCurrentTime();
			::SetForegroundWindow(pWnd->GetSafeHwnd());
		}
	}
}

void CDittoWindow::OnDpiChanged(CWnd *pParent, int dpi)
{
	m_dpi.Update(dpi);

	m_captionBorderWidth = m_dpi.Scale(CGetSetOptions::m_Theme.GetCaptionSize());
	m_borderSize = max(1, m_dpi.Scale(1));

	LPCTSTR fontName = Win11Style::GetCaptionFontName();

	m_VertFont.DeleteObject();
	m_HorFont.DeleteObject();

	m_VertFont.CreateFont(-m_dpi.Scale(m_captionFontSize), 0, -900, 0, FW_MEDIUM, FALSE, FALSE, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
		DEFAULT_PITCH | FF_SWISS, fontName);

	m_HorFont.CreateFont(-m_dpi.Scale(m_captionFontSize), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, 0, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
		DEFAULT_PITCH | FF_SWISS, fontName);

	m_closeButton.Reset();
	m_closeButton.LoadStdImageDPI(m_dpi.GetDPI(), Close_Black_16_16, Close_Black_20_20, Close_Black_24_24, Close_Black_28, Close_Black_32_32, _T("PNG"), close_36, close_40, close_44, close_48, close_52, close_56);

	m_chevronRightButton.Reset();
	m_chevronRightButton.LoadStdImageDPI(m_dpi.GetDPI(), ChevronRight_Black_16_16, ChevronRight_Black_20_20, ChevronRight_Black_24_24, ChevronRight_Black_28, ChevronRight_Black_32_32, _T("PNG"), ChevronRight_Black_36, ChevronRight_Black_40, ChevronRight_Black_44, ChevronRight_Black_48, ChevronRight_Black_52, ChevronRight_Black_56);
	
	m_chevronLeftButton.Reset();
	m_chevronLeftButton.LoadStdImageDPI(m_dpi.GetDPI(), ChevronLeft_Black_16_16, ChevronLeft_Black_20_20, ChevronLeft_Black_24_24, ChevronLeft_Black_28, ChevronLeft_Black_32_32, _T("PNG"), ChevronLeft_Black_36, ChevronLeft_Black_40, ChevronLeft_Black_44, ChevronLeft_Black_48, ChevronLeft_Black_52, ChevronLeft_Black_56);

	m_maximizeButton.Reset();
	m_maximizeButton.LoadStdImageDPI(m_dpi.GetDPI(), IDB_MAXIMIZE_16_16, maximize_20, maximize_24, maximize_28, maximize_32, _T("PNG"), maximize_36, maximize_40, maximize_44, maximize_48, maximize_52, maximize_56);

	m_minimizeButton.Reset();
	m_minimizeButton.LoadStdImageDPI(m_dpi.GetDPI(), minimize_16, minimize_20, minimize_24, minimize_28, minimize_32, _T("PNG"), minimize_36, minimize_40, minimize_44, minimize_48, minimize_52, minimize_56);

	SetTitleTextHeight(pParent);

	/*pParent->SetWindowPos(NULL, 0, 0, 0, 0, SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);

	pParent->Invalidate();
	pParent->RedrawWindow();*/

	//::SetWindowPos(pParent->m_hWnd, NULL, 0, 0, 0, 0, SWP_DRAWFRAME | SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE);
}