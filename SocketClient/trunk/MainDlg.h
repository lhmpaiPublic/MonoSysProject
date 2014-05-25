// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CMainDlg : public CDialogSubclassImpl<CMainDlg>, public CUpdateUI<CMainDlg>,
		public CMessageFilter, public CIdleHandler
{
	CSuperEdit edlist;

	CSuperEdit edlist2;
	//윈도우 배경 이미지파일 정보
	CString UIBackgrand;
	//exe Path
	CString PathMain;
	//Client소켓
	CSocketClient client;
	//스트링 저장 CAtlMap - html Viewer
	CString strTabActive;
	typedef CAtlMap<CString,CHtmlViewDlg*,CStringElementTraits<CString> > HtmlDlgMap;
	typedef CAtlMap<CString,CHtmlViewDlg*,CStringElementTraits<CString> >::CPair* HtmlDlgMapPair;
	HtmlDlgMap HtmlDlg;

	//Root(최상)정보 - 시작정보
	typedef CAtlMap<CString,CString,CStringElementTraits<CString> > RootPathMap;
	typedef CAtlMap<CString,CString,CStringElementTraits<CString> >::CPair* RootPathMapPair;
	RootPathMap _RootPathMap;

	// CAtlMap 버튼 목록
	typedef CAtlMap<int,CSuperButton*> BtnList;
	typedef CAtlMap<int,CSuperButton*>::CPair* BtnListPair;
	BtnList btnlist;

	//스트링 저장 CAtlMap - 입력폼 구성
	typedef CAtlMap<int,CSuperEdit*> InputEditMap;
	typedef CAtlMap<int,CSuperEdit*>::CPair* InputEditMapMapPair;
	InputEditMap Inputedit;

	//스트링 저장 CAtlMap - 입력폼 구성
	typedef CAtlMap<int,CSuperStatic*> StaticTextMap;
	typedef CAtlMap<int,CSuperStatic*>::CPair* StaticTextMapPair;
	StaticTextMap statictext;
public:
	enum { IDD = IDD_MAINDLG };

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnIdle();

	BEGIN_UPDATE_UI_MAP(CMainDlg)
	END_UPDATE_UI_MAP()

	BEGIN_MSG_MAP(CMainDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		MESSAGE_HANDLER(WM_DEVICECMDCALLMESSAGE, OnDeviceCmdCallMessage)
		MESSAGE_HANDLER(WM_COMMANDDEBUGSTRING, OnDebugMessageCall)
		MESSAGE_HANDLER(WM_SERVER_RECEIVEMSG, OnServerReceiveMsg)
		MESSAGE_HANDLER(WM_SERVER_SOCKETERRORMSG, OnServerReceiveMsg)
		MESSAGE_HANDLER(WM_CLIENT_RECEIVEMSG, OnServerReceiveMsg)
		MESSAGE_HANDLER(WM_CLIENT_SOCKETERRORMSG, OnServerReceiveMsg)
		//프로세서 간 통신
		MESSAGE_HANDLER(WM_IPCATOM, OnIpcAtomMessage)
		COMMAND_ID_HANDLER(IDOK, OnOK)
		MSG_WM_COMMAND(OnCommand)
		MSG_WM_GETMINMAXINFO(OnGetMinMaxInfo) 
		MSG_WM_TIMER(OnTimer)
		//컨트롤로 통지 메시지
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()
	//======================================================//
	//			생성자
	//======================================================//
	CMainDlg();
	//======================================================//
	//			동적 생성 객체
	//======================================================//
	//======================================================//
	//			일반 함수
	//======================================================//
	//======================================================//
	//			변수
	//======================================================//

	//===========Class 객체 생성 함수=====================//
	BOOL CreateObject();
	//===========Button 객체 생성 함수=====================//
	BOOL CreateButtonObject();
	//
	BOOL CreateEditObject();
	//
	BOOL CreateStaticTextObject();
	//===========Class 객체 소멸=====================//
	void Release();
	//======================================================//
	//			메시지 함수
	//======================================================//
	//======================================================//
	//			초기화
	//======================================================//
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//======================================================//
	//			윈도우 파괴함수
	//======================================================//
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//======================================================//
	//			종료버튼
	//======================================================//
	LRESULT OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	//======================================================//
	//			종료 함수
	//======================================================//
	void CloseDialog(int nVal);
	//======================================================//
	//			
	//======================================================//
	void OnTimer(UINT_PTR nIDEvent);
	//======================================================//
	//			
	//======================================================//
	void OnMouseMove(UINT nFlags, CPoint point);
	//======================================================//
	//			
	//======================================================//
	LRESULT OnDeviceCmdCallMessage(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/);

	//======================================================//
	//	did app 메시지 함수		
	//======================================================//
	LRESULT OnIpcAtomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/);
	//======================================================//
	//			디버그 스트링 출력 콜 메시지 함수
	//======================================================//
	LRESULT OnDebugMessageCall(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/);
	void OnGetMinMaxInfo(LPMINMAXINFO lpMMI);
	//======================================================//
	//			Server Data Receive Data
	//======================================================//
	LRESULT OnServerReceiveMsg(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/);
	//======================================================//
	//			
	//======================================================//
	void OnCommand(UINT uNotifyCode, int nID, CWindow wndCtl);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	BOOL OnEraseBkgnd(CDCHandle dc);

	int DlpClientProcess(int kind, int num, void* data);

	int  MFEClientProcess(int kind, int num, void* data);
};
