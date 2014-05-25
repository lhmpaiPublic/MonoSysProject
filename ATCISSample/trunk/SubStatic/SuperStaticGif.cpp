
#include "stdAfx.h"

//--------------------------------------------------------------
//|
//|버튼 멤버 함수
//|
//---------------------------------------------------------------
//
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CSuperStaticGif::CSuperStaticGif(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CSuperStaticGif::~CSuperStaticGif(void)
{
}
//--------------------------------------------------------------
//|
//|서브 클래싱 함수
//|
//---------------------------------------------------------------
BOOL CSuperStaticGif::SubclassWindow(HWND hWnd)
{
	ATLASSERT(::IsWindow(hWnd));
	BOOL bRet = CWindowImpl<CSuperStaticGif, CStatic>::SubclassWindow(hWnd);
	return bRet;
}
//--------------------------------------------------------------
//|
//|초기화 함수
//|
//---------------------------------------------------------------
void CSuperStaticGif::initSuperStaticGif(CString strbit)
{
	if (m_hWnd)
	{
		m_wndBanner.SubclassWindow(m_hWnd);
		if (m_wndBanner.Load(strbit))
		{
			CSize gifsize = m_wndBanner.GetSize();
			CRect rc;
			CRect Parentrc;
			GetParent().GetWindowRect(Parentrc);
			GetWindowRect(&rc);
			xpos = rc.left-Parentrc.left;
			ypos = rc.top-Parentrc.top;
			Height = gifsize.cy;
			width = gifsize.cx;
			m_wndBanner.Draw();
		}
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CSuperStaticGif::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|서브 클래싱 해제
//|
//---------------------------------------------------------------
HWND CSuperStaticGif::UnsubclassWindow(BOOL bForce /*= FALSE*/)
{
	return CWindowImpl<CSuperStaticGif, CStatic>::UnsubclassWindow(bForce);
}
//--------------------------------------------------------------
//|
//|버튼 Create 함수 
//|
//---------------------------------------------------------------
int CSuperStaticGif::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	//프리트랜스 메시지
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	return 0;
}
//--------------------------------------------------------------
//|
//|배경 그려주는 함수(투명)
//|
//---------------------------------------------------------------
BOOL CSuperStaticGif::OnEraseBkgnd(CDCHandle dc)
{
// 	if(staticimage.size()!=0)
// 	{
// 		// create memory DC
// 		dc.SetBkColor(RGB(255,0,0));
// 		CDC * pMemDC = new CDC;
// 		pMemDC -> CreateCompatibleDC(dc.m_hDC);
// 		CBitmapHandle pOldBitmap;
// 
// 		SIZE bmSize;
// 		staticimage[mgnum].GetSize(bmSize);
// 		pOldBitmap = pMemDC -> SelectBitmap(staticimage[mgnum]);
// 		dc.BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
// 		pMemDC -> SelectBitmap(pOldBitmap);
// 		delete pMemDC;
// 	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|Create 했으면 Desroy 아니면 이상 발생(종료시)
//|
//---------------------------------------------------------------
LRESULT CSuperStaticGif::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	return 0;
}

CSize CSuperStaticGif::GetImageSize()
{
	return CSize(width, Height);
}
void CSuperStaticGif::OnGetMinMaxInfo(LPMINMAXINFO lpMMI)
{
	CRect rc; 
	GetWindowRect( rc ); 

	lpMMI->ptMaxSize.x = rc.right - rc.left; 
	lpMMI->ptMaxSize.y = rc.bottom - rc.top; 
	lpMMI->ptMaxTrackSize.x = rc.right - rc.left; 
	lpMMI->ptMaxTrackSize.y = rc.bottom - rc.top; 
	lpMMI->ptMinTrackSize.x = rc.right - rc.left; 
	lpMMI->ptMinTrackSize.y = rc.bottom - rc.top; 
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CSuperStaticGif::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	LPARAM lparam = MAKEWPARAM(point.x, point.y);
	GetParent().SendMessage(WM_MOUSEMOVE, nFlags, lparam);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CSuperStaticGif::GifUnLoad()
{
	if(m_wndBanner.IsPlaying())
	{
		m_wndBanner.UnLoad();
		m_wndBanner.UnsubclassWindow();
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CSuperStaticGif::OnLButtonDown(UINT nFlags, CPoint point)
{
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CSuperStaticGif::GetId(CPoint point, UINT& _uid)
{
	BOOL b = FALSE;
	if((point.x>xpos && point.x < xpos+width) && (point.y>ypos && point.y < ypos+Height) )
	{
		UINT uid = GetDlgCtrlID();
		_uid = uid;
		b = TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|//아이템 삭제
//|
//---------------------------------------------------------------
void CSuperStaticGif::StaticDeleteItem()
{

}