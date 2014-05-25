
#ifndef __SUPERSTATICGIF_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __SUPERSTATICGIF_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
//버튼 이미지 개수


class CSuperStaticGif : public CWindowImpl<CSuperStaticGif, CStatic>, public COwnerDraw<CSuperStaticGif>,public CMessageFilter
{
	LONG xpos;
	LONG ypos;
	LONG width;
	LONG Height;
	//GIF 파일 구성
	CPictureExWnd m_wndBanner;
public:
	DECLARE_WND_SUPERCLASS(_T("SuperStatic"), _T("STATIC"))
	BEGIN_MSG_MAP_EX(CSuperStaticGif)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MSG_WM_CREATE(OnCreate)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		MSG_WM_LBUTTONDOWN(OnLButtonDown)
		MSG_WM_GETMINMAXINFO(OnGetMinMaxInfo) 
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		CHAIN_MSG_MAP_ALT(COwnerDraw<CSuperStaticGif>, 1)
		DEFAULT_REFLECTION_HANDLER()
		END_MSG_MAP()
	//생성자
	CSuperStaticGif(void);
	//소멸자
	~CSuperStaticGif(void);
	//
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnMouseMove(UINT nFlags, CPoint point);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnLButtonDown(UINT nFlags, CPoint point);
	//GIF 생성 함수
	void initSuperStaticGif(CString strbit);
	//서브클래싱 함수
	BOOL SubclassWindow(HWND hWnd);
	HWND UnsubclassWindow(BOOL bForce = FALSE);
	//버튼 생성
	int OnCreate(LPCREATESTRUCT lpCreateStruct);
	BOOL OnEraseBkgnd(CDCHandle dc);
	//이미지 사이즈
	CSize GetImageSize();
	//
	void GifUnLoad();
	void OnGetMinMaxInfo(LPMINMAXINFO lpMMI);

	BOOL GetId(CPoint point, UINT& _uid);

	//아이템 삭제
	void StaticDeleteItem();
};
#endif// __SUPERSTATICGIF_B7A15A9D01DC403996FC45F7F92F52D3_H__
