//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DebugDlg.h"

#ifndef DEBUGVIEWER
 #define  DEBUGDEFAULTFOLDER _T("EXEFileLogMessage")
#endif


CDebugDlg* CDebugDlg::Obj=NULL;

BOOL CDebugDlg::CreateObj(HWND _hWnd)
{
	Obj= new CDebugDlg();
	if(Obj)
	{
		Obj->Create(_hWnd);return TRUE;
	}
	return FALSE;
}
void CDebugDlg::DestroyObj()
{
	delete Obj;
}
CDebugDlg::CDebugDlg():
ListboxHorizonLen(0)
{
	
}
CDebugDlg::~CDebugDlg()
{
}
LRESULT CDebugDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	int nCmdShow;
#ifdef DEBUGVIEWER
	nCmdShow = SW_SHOW;
	DebugMessage.Attach(GetDlgItem(IDC_LIST_DEBUGMESSAGE));
#else
	nCmdShow = SW_HIDE;
	//EXE에서 상태 스트링 Log 출력 폴더
	GAFileStream::FolderMake(DEBUGDEFAULTFOLDER);
#endif
	ShowWindow(nCmdShow);

	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CDebugDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);

	DebugMessage.Detach();


	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDebugDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDebugDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	switch (nID)
	{
	case IDC_BUT_MESSAGECLEAR:
		DebugMessage.ResetContent();
		break;
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDebugDlg::Write(CString debugstr)
{
#ifdef DEBUGVIEWER
	//Listbox 출력
	SetListBoxHorizonalScroll(debugstr);
#else
	//파일 출력
	GAFileStream::DebugWriteFile(DEBUGDEFAULTFOLDER, debugstr+_T("\r\n"));	
#endif	
}
void CDebugDlg::SetListBoxHorizonalScroll(CString strMaxData)
{
	//Listbox에 추가
	DebugMessage.AddString(strMaxData);

	//스크롤 길이 조절
	CDC cdc(DebugMessage.GetDC());
	CSize size;
	if(cdc.GetTextExtent(strMaxData.GetBuffer(0), strMaxData.GetLength(), &size))
	{
		if(size.cx > ListboxHorizonLen)
		{
			ListboxHorizonLen = size.cx;
			DebugMessage.SetHorizontalExtent(ListboxHorizonLen);
		}
	}
	//아이템 마지막 선택
	int listitemlen = DebugMessage.GetCount();
	DebugMessage.SetCurSel(listitemlen-1);
}