#pragma once

class CHtmlViewDlg : public CDHtmlDialogImpl<CHtmlViewDlg>,public IDlgInterface
{
	CString PathMain;
	CString imageloadinfo;
	//Backgrand image
	CString strBackgrand;

	CString imageload;

	// Active Page Name
	CString ActiveURL; 
	//스트링 저장 CAtlMap //쿠폰, 영상, 멀티쿠폰 아이디 찾기 - ActiveURL로 찾음
	typedef CAtlMap<CString,UINT,CStringElementTraits<CString> > PageEventMap;
	typedef CAtlMap<CString,UINT,CStringElementTraits<CString> >::CPair* PageEventMapPair;
	PageEventMap PageEvent;
public:
	enum { IDD = IDD_HTMLVIEWDLG };

	BEGIN_DHTML_EVENT_MAP(CHtmlViewDlg)
		//DHTML_EVENT_ONCLICK(_T("ButtonOK"), OnClick)
		DHTML_EVENT_ONCLICK(_T("ButtonCancel"), OnClick)
		DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("BUTTON"), OnClick)
		DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("input"), OnClick)
		DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("TD"), OnClick)
		DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("DL"), OnClick)
		DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("DD"), OnClick)
		DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("DT"), OnClick)
		DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("LI"), OnClick)
		DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("SPAN"), OnClick)
		DHTML_EVENT_ONMOUSEMOVE(_T("nav_hm2"), OnMouseMove)
		//DHTML_EVENT_ONMOUSEMOVE(_T("elementid2"), OnMouseMove)
		DHTML_EVENT_ELEMENT(DISPID_HTMLELEMENTEVENTS_ONMOUSEMOVE, _T("search"), OnMouseElementMove) // id?elementid??????????
		DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONMOUSEMOVE, _T("up"), OnMouseClassMove) // class?myclass??????????
		DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONMOUSEMOVE, _T("img"), OnMouseTagMove) // ????DIV????onmouseover?????
		DHTML_EVENT_TAG(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("img"), OnMouseTagClick) // ????DIV????onmouseover?????
		//DHTML_EVENT_AXCONTROL(controlMethodDISPID, _T("objectid"), OnControlMethod) // ActiveX????????
	END_DHTML_EVENT_MAP() 

	BEGIN_EXTERNAL_METHOD_MAP(CHtmlViewDlg)
		//EXTERNAL_METHOD(_T("movechange"), OnMoveChange)  //영상 체인지// html script calls "window.external.about(123, "abc");"
		//EXTERNAL_METHOD(_T("multicoupon"), OnMultiCoupon)  //멀티 쿠폰
		//EXTERNAL_METHOD(_T("selectcoupon"), OnSelectCoupon)  //멀티 쿠폰
		//EXTERNAL_METHOD(_T("tagreplace"), OnTagReplace)  //테그 없애기
		//EXTERNAL_METHOD(_T("SetMultiTid"), OnSetMultiTid)  //테그 id 가져오기 전체
		//EXTERNAL_METHOD(_T("pollStop"), OnTagReplace)  //테그 없애기
		EXTERNAL_METHOD(_T("googlemapevent"), OnGoogleMapEvent)  //테그 없애기
	END_EXTERNAL_METHOD_MAP()

	BEGIN_MSG_MAP(CHtmlViewDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_ID_HANDLER(IDOK, OnBnClickedOk)
		MESSAGE_HANDLER(WM_GESTURE, OnGesture)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()

	CHtmlViewDlg();
/****************************************************************************************************/
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
virtual void initDlg(UINT infouid, HWND _hWnd=NULL);
//Dlg 생성 초기화(이미지파일 직접로딩)
virtual void initDlg(LPCTSTR infoui, HWND _hWnd=NULL);
//Dlg Show
virtual void DlgShow(int nCmdShow, int _startImage=0);
//이미지 선택
virtual void ImageChange(int _ImageNum);
//배경 애니메이션
virtual void DrawAnimation();
//생성 타임 가져오기
virtual DWORD GetShowTime();
//파괴
virtual void DestoryDlg();
//모달 close
virtual void ModalClose();
//활성화 상태
virtual BOOL isActive();
//dlg 메시지
virtual BOOL Msg(UINT uMsg, WPARAM wParam=0, LPARAM lParam=0);

//--------------------------------------------------------------
//|call web page
//---------------------------------------------------------------
void CallWebPage(LPCTSTR urlpage);
//--------------------------------------------------------------
//|
//---------------------------------------------------------------
void CallJSripte(CString callfunc, CString firstvalue=_T(""));

void CallJSripte(CString callfunc, vector<CString> firstvalue);
//--------------------------------------------------------------
//|
//---------------------------------------------------------------
CString HtmlActivePageName();
//--------------------------------------------------------------
//|
//---------------------------------------------------------------
UINT HtmlActivePageid();
/*********************************************************************************************************/
//--------------------------------------------------------------
//|
//---------------------------------------------------------------
virtual void OnBeforeNavigate(LPDISPATCH pDisp, LPCTSTR szUrl);
//--------------------------------------------------------------
//|
//---------------------------------------------------------------
virtual void OnNavigateComplete(LPDISPATCH pDisp, LPCTSTR szUrl);
//--------------------------------------------------------------
//|Web Page 완전히 다운로드 완료 시 이벤트
//---------------------------------------------------------------
virtual void OnDocumentComplete(LPDISPATCH pDisp, LPCTSTR szUrl);

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
	BOOL OnEraseBkgnd(CDCHandle dc);

	CString VariantToString(VARIANT * va);


	HRESULT OnClick(IHTMLElement* p);

	HRESULT OnMouseTagMove(IHTMLElement *pElement);

	HRESULT OnMouseTagClick(IHTMLElement *pElement);

	HRESULT OnMouseClassMove(IHTMLElement *pElement);

	HRESULT OnMouseElementMove(IHTMLElement *pElement);

	HRESULT OnMouseMove(IHTMLElement *pElement);
	//영상 바뀔때
	//void OnMoveChange(VARIANT* para1, VARIANT* para2, VARIANT* para3);
	//멀티 쿠폰
	//void OnMultiCoupon(VARIANT* para1, VARIANT* para2, VARIANT* para3);
	//쿠폰 선택
	//void OnSelectCoupon(VARIANT* para1, VARIANT* para2, VARIANT* para3);
	//
	//void OnTagReplace(VARIANT* para1, VARIANT* para2, VARIANT* para3);
	//
	//void OnSetMultiTid(VARIANT* para1, VARIANT* para2, VARIANT* para3);
	//
	void OnGoogleMapEvent(VARIANT* para1, VARIANT* para2, VARIANT* para3);
	//
	void SetHtmlWindowPos();

	//초기화 함수
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//======================================================//
	//			윈도우 파괴함수
	//======================================================//
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	LRESULT OnBnClickedOk(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	//======================================================//
	//			
	//======================================================//
	LRESULT OnGesture(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
};
