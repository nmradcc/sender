#ifndef FUNCTIONTAB_H
#define FUNCTIONTAB_H

#include <cerrno>
#include <cctype>
#include <cstdlib>
#include <string>

static const int FUNCTION_TAB_INDEX = 3;
static const int FUNCTION_TYPE_INDEX = 1;
static const unsigned long REQUIRED_FUNCTION_BIT = 0x10;

static bool
ParseFunctionMask( const std::string &text, unsigned long &mask )
{
	const char *start = text.c_str();
	while ( std::isspace( static_cast<unsigned char>( *start ) ) )
	{
		++start;
	}
	if ( *start == '-' )
	{
		return false;
	}
	char *end;
	errno = 0;
	mask = std::strtoul( start, &end, 16 );
	if ( end == start || errno == ERANGE )
	{
		return false;
	}
	while ( std::isspace( static_cast<unsigned char>( *end ) ) )
	{
		++end;
	}
	return *end == '\0';
}

static bool
FunctionTabEnabled( HWND tab, int typeId )
{
	return SendDlgItemMessage( GetParent( tab ), typeId, CB_GETCURSEL, 0, 0 )
		== FUNCTION_TYPE_INDEX;
}

static LRESULT CALLBACK
FunctionTabProc( HWND tab, UINT msg, WPARAM wParam, LPARAM lParam,
	UINT_PTR, DWORD_PTR typeId )
{
	if ( !FunctionTabEnabled( tab, static_cast<int>( typeId ) ) )
	{
		if ( msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK )
		{
			TCHITTESTINFO hit = {};
			hit.pt.x = static_cast<short>( LOWORD( lParam ) );
			hit.pt.y = static_cast<short>( HIWORD( lParam ) );
			if ( TabCtrl_HitTest( tab, &hit ) == FUNCTION_TAB_INDEX )
			{
				return 0;
			}
		}
		else if ( msg == WM_KEYDOWN && ( wParam == VK_LEFT || wParam == VK_RIGHT ) )
		{
			int step = wParam == VK_LEFT ? -1 : 1;
			int selected = TabCtrl_GetCurSel( tab );
			if ( selected + step == FUNCTION_TAB_INDEX )
			{
				TabCtrl_SetCurFocus( tab, selected + 2 * step );
				return 0;
			}
		}
		else if ( ( msg == TCM_SETCURSEL || msg == TCM_SETCURFOCUS )
			&& static_cast<int>( wParam ) == FUNCTION_TAB_INDEX )
		{
			return msg == TCM_SETCURSEL ? -1 : 0;
		}
	}
	return DefSubclassProc( tab, msg, wParam, lParam );
}

static void
UpdateFunctionTab( HWND hwnd, int tabId, int typeId )
{
	HWND tab = GetDlgItem( hwnd, tabId );
	if ( !FunctionTabEnabled( tab, typeId )
		&& TabCtrl_GetCurSel( tab ) == FUNCTION_TAB_INDEX )
	{
		TabCtrl_SetCurFocus( tab, 0 );
	}
	InvalidateRect( tab, nullptr, TRUE );
}

static void
DrawFunctionTab( const DRAWITEMSTRUCT *draw, int typeId )
{
	char text[80] = "";
	TCITEM item = {};
	item.mask = TCIF_TEXT;
	item.pszText = text;
	item.cchTextMax = sizeof( text );
	TabCtrl_GetItem( draw->hwndItem, draw->itemID, &item );

	SetBkMode( draw->hDC, TRANSPARENT );
	SetTextColor( draw->hDC, GetSysColor(
		draw->itemID == FUNCTION_TAB_INDEX && !FunctionTabEnabled( draw->hwndItem, typeId )
			? COLOR_GRAYTEXT : COLOR_BTNTEXT ) );
	RECT rect = draw->rcItem;
	DrawText( draw->hDC, text, -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE );
	if ( draw->itemState & ODS_FOCUS )
	{
		InflateRect( &rect, -3, -3 );
		DrawFocusRect( draw->hDC, &rect );
	}
}

#endif
