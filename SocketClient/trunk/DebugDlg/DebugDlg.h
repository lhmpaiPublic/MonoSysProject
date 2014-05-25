// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CDebugDlg : public CDialogImpl<CDebugDlg>, public CMessageFilter
{
	//Listbox 스크롤 크기
	int ListboxHorizonLen;
	void SetListBoxHorizonalScroll(CString strMaxData);

	HWND hWnd;
	//리스트에 출력
	CListBox DebugMessage;
public:
	//
	static CDebugDlg* Obj;
	static BOOL CreateObj(HWND _hWnd);
	static void DestroyObj();
	enum { IDD = IDD_DEBUGDLG};

	BEGIN_MSG_MAP(CDebugDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_CODE_HANDLER_EX(BN_CLICKED, OnButtonClickedEvent)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()
	//======================================================//
	//			
	//======================================================//
	//생성자
	CDebugDlg();
	//소멸자
	~CDebugDlg();
	//======================================================//
	//			초기화
	//======================================================//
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
	BOOL PreTranslateMessage(MSG* pMsg);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void Write(CString debugstr);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl);
};
