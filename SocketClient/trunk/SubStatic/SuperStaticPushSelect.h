
#ifndef __SUPERSTATICPUSHSELECT_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __SUPERSTATICPUSHSELECT_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
//버튼 이미지 개수


class CSuperStaticPushSelect : public CWindowImpl<CSuperStaticPushSelect, CStatic>, public COwnerDraw<CSuperStaticPushSelect>,public CMessageFilter
{
	LONG xpos;
	LONG ypos;
	float width;
	float Height;
	BOOL baniTime;
	DWORD MAXAniTime;
	CPoint DownAni;
	DWORD dwMmove;
	BOOL bMMove;
	//push check 해서 push 하지 않도록 설정할 것인가
	BOOL bPushCheck;
	//
	typedef vector<CBitmapHandle> VECBITHANDLE;
	typedef vector<CRgnHandle> VECRGNHANDLE;
	//폰트 설정
	LOGFONT fontinfo;
	//폰트 칼라
	COLORREF fontcolor;
	BOOL bNeedImage;
	int mgnum;
	//비트맵 버튼 이미지 저장
	CString m_strbit;
	VECBITHANDLE staticimage;
	CRgnHandle m_hRgn;
	VECRGNHANDLE staticrgn;
	//이미지 카운트
	UINT imgcount;
	//자르는 방향
	BOOL bXCount;
	//클릭 이벤트 아이디
	// CAtlMap UIRoot Event Data 정의 파일
	CAtlListRectId eventpos;
	// Push 영역
	CAtlListRectId pushpos;
	//
	CAtlListTagSelect tagSelect;
public:
	DECLARE_WND_SUPERCLASS(_T("SuperStaticAnimation"), _T("STATIC"))
	BEGIN_MSG_MAP_EX(CSuperStaticPushSelect)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MSG_WM_CREATE(OnCreate)
		MSG_WM_LBUTTONDOWN(OnLButtonDown)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		MSG_WM_LBUTTONUP(OnLButtonUp)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		CHAIN_MSG_MAP_ALT(COwnerDraw<CSuperStaticPushSelect>, 1)
		DEFAULT_REFLECTION_HANDLER()
		END_MSG_MAP()
	//생성자
	CSuperStaticPushSelect(void);
	//소멸자
	~CSuperStaticPushSelect(void);
	//
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnLButtonDown(UINT nFlags, CPoint point);

	void OnLButtonUp(UINT nFlags, CPoint point);
	//
	void OnMouseMove(UINT nFlags, CPoint point);

	//버튼 초기화 함수
	void initSuperStatic(UINT ImageId, CString EventSet,  BOOL _bXCount=FALSE, BOOL bOwnerDraw=TRUE);
	//버튼 초기화 함수
	void initSuperStatic(CString strbit, CString EventSet, BOOL _bXCount=FALSE, BOOL bOwnerDraw=TRUE);
	//버튼 초기화 함수
	void initSuperStatic(HINSTANCE hResDll, UINT ImageId, CString EventSet,  BOOL _bXCount=FALSE, BOOL bOwnerDraw=TRUE);
#ifdef WINCE
	void initSuperStatic(UINT ImageId, LPCWSTR type, UINT imgcount, BOOL _bXCount=FALSE, BOOL bOwnerDraw=TRUE);
#endif //WINCE
	void initSuperStatic(CBitmapHandle bit, CString EventSet,  BOOL _bXCount=FALSE, BOOL bOwnerDraw=TRUE);
	//Rgn  초기화 함수
	void initRgnSuperStatic(UINT ImageId, UINT MaskId, CString EventSet,  BOOL _bXCount=FALSE, BOOL bOwnerDraw=TRUE);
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
	BOOL DivideHbitmap(CBitmapHandle hbit, UINT imgcount, BOOL _bXCount);
	//
	//BOOL DivideHbitmap(CString strbit, UINT imgcount, BOOL _bXCount);
	//Rgn 
	BOOL RgnDivideHbitmap(CBitmapHandle hbit, UINT imgcount, BOOL _bXCount);
	//Div Rgn 만들기
	//BOOL DivideHRgn(CBitmapHandle hbit, UINT imgcount, BOOL _bXCount);
	//
	BOOL SetAnimation();
	//마우스 클릭 Y 포인트 이미지 넘버
	UINT GetImageID();
#ifdef WINCE
	BOOL MakeResource(HMODULE hMod, UINT resId, LPCWSTR type);
#endif //WINCE

	//아이템 삭제
	void StaticDeleteItem();
	// 선택 아이템 전체 클리어
	void tagSelectClear();
};
#endif// __SUPERSTATICPUSHSELECT_B7A15A9D01DC403996FC45F7F92F52D3_H__
