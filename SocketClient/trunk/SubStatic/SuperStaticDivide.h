
#ifndef __SUPERSTATICDIVIDE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __SUPERSTATICDIVIDE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
//버튼 이미지 개수


class CSuperStaticDivide : public CWindowImpl<CSuperStaticDivide, CStatic>, public COwnerDraw<CSuperStaticDivide>,public CMessageFilter
{
	LONG xpos;
	LONG ypos;
	LONG width;
	LONG Height;
	//
	typedef vector<CBitmapHandle> VECBITHANDLE;
	//폰트 설정
	LOGFONT fontinfo;
	//폰트 칼라
	COLORREF fontcolor;
	BOOL bNeedImage;
	int mgnum;
	//비트맵 버튼 이미지 저장
	VECBITHANDLE staticimage;
	CRgnHandle m_hRgn;

	CAtlListRectId eventpos;
public:
	DECLARE_WND_SUPERCLASS(_T("SuperStatic"), _T("STATIC"))
	BEGIN_MSG_MAP_EX(CSuperStaticDivide)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MSG_WM_CREATE(OnCreate)
		MSG_WM_LBUTTONDOWN(OnLButtonDown)
		MSG_WM_GETMINMAXINFO(OnGetMinMaxInfo) 
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		CHAIN_MSG_MAP_ALT(COwnerDraw<CSuperStaticDivide>, 1)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		DEFAULT_REFLECTION_HANDLER()
		END_MSG_MAP()
	//생성자
	CSuperStaticDivide(void);
	//소멸자
	~CSuperStaticDivide(void);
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
	void OnGetMinMaxInfo(LPMINMAXINFO lpMMI);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnLButtonDown(UINT nFlags, CPoint point);
	//버튼 초기화 함수
	void initSuperStatic(UINT ImageId, CString EventPos, BOOL bOwnerDraw=TRUE);
	//버튼 초기화 함수
	void initSuperStatic(CString strbit, CString EventPos, BOOL bOwnerDraw=TRUE);
	//버튼 초기화 함수
	void initSuperStatic(HINSTANCE hResDll, UINT ImageId, CString EventPos, BOOL bOwnerDraw=TRUE);
#ifdef WINCE
	void initSuperStatic(UINT ImageId, LPCWSTR type, CString EventPos, BOOL bOwnerDraw=TRUE);
#endif //WINCE
	void initSuperStatic(CBitmapHandle bit, CString EventPos, BOOL bOwnerDraw=TRUE);
	//Rgn  초기화 함수
	void initRgnSuperStatic(UINT ImageId, UINT MaskId, CString EventPos, BOOL bOwnerDraw=TRUE);
	//Owner Draw 호출 함수
	void DrawItem(LPDRAWITEMSTRUCT lpdis);
	//버튼 그리기;
	void DrawStatic(CDC * pDC, UINT state);
	//텍스트를 쓰는 함수
	void DrawWhiteText(CDC* pDC, SIZE bmSize);
	//서브클래싱 함수
	BOOL SubclassWindow(HWND hWnd);
	HWND UnsubclassWindow(BOOL bForce = FALSE);
	//버튼 생성
	int OnCreate(LPCREATESTRUCT lpCreateStruct);
	BOOL OnEraseBkgnd(CDCHandle dc);
	//폰트 설정
	void SetSuperStaticFont(LOGFONT* fontinfo=NULL,COLORREF* fontcolor=NULL);
	//이미지 삭제
	void StaticClear();
	//
	BOOL DivideHbitmap(CBitmapHandle hbit);
	//
	BOOL DivideHbitmap(CString strbit);
	//Rgn 
	BOOL RgnDivideHbitmap(CBitmapHandle hbit);
	//이미지 추가 함수
	void AddImagedata(CBitmapHandle bit);
	//
	void AddImagedata(UINT ImageId);
	//Rgn 이미지 추가
	void AddImagedataRgn(UINT ImageId, UINT MaskId);

	//
	void SetChangeXPos(HDWP _hdwp, int posof);
	//
	BOOL MoveXAnimation(HDWP _hdwp, int& xmove);
	//
	void SetChangeYPos(HDWP _hdwp,  int posof);
	//
	BOOL MoveYAnimation(HDWP _hdwp, int& ymove);
	//이미지 사이즈
	CSize GetImageSize();
#ifdef WINCE
	BOOL MakeResource(HMODULE hMod, UINT resId, LPCWSTR type);
#endif //WINCE
	//아이템 삭제
	void StaticDeleteItem();
};
#endif// __SUPERSTATICDIVIDE_B7A15A9D01DC403996FC45F7F92F52D3_H__
