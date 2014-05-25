//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ServeCheckPopDlg.h"
CServeCheckPopDlg::CServeCheckPopDlg():
bDestoryFlag(FALSE),
uCreateInfo(0),
aniFlag(FALSE),
aniTime(0),
imageloadinfo(""),
imageload("")
{

}
////////////////////////////interface 재정의///////////////////////////////
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
void CServeCheckPopDlg::initDlg(UINT infouid, HWND _hWnd)
{
	uCreateInfo=infouid;
}
//Dlg 생성 초기화(이미지파일 직접로딩)
void CServeCheckPopDlg::initDlg(LPCTSTR infoui, HWND _hWnd)
{
}
//Dlg Show
void CServeCheckPopDlg::DlgShow(int nCmdShow, int _startImage)
{

}
//이미지 선택
void CServeCheckPopDlg::ImageChange(int _ImageNum)
{

}
//배경 애니메이션
void CServeCheckPopDlg::DrawAnimation()
{
}
//생성 타임 가져오기
DWORD CServeCheckPopDlg::GetShowTime()
{
	return 0;
}
//파괴
void CServeCheckPopDlg::DestoryDlg()
{
}
//모달 close
void CServeCheckPopDlg::ModalClose()
{

}
//활성화 상태
BOOL CServeCheckPopDlg::isActive()
{
	return bDestoryFlag!=TRUE;
}
//dlg 메시지
BOOL CServeCheckPopDlg::Msg(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return FALSE;
}
LRESULT CServeCheckPopDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	ModifyStyle(0, WS_CLIPCHILDREN|WS_CHILDWINDOW);

	vecFileStreamString ServeManuInfo;
	if(GAFileStream::CreateLineReadFile(imageloadinfo, ServeManuInfo)==FALSE) return 0;
	UINT locationX;
	UINT locationY;
	vector<CString> posToken;
	CTypeChangHelp::Tokenize(ServeManuInfo[0].GetBuffer(0), posToken);
	CTypeChangHelp::stringtoUINT(posToken[0], locationX);
	CTypeChangHelp::stringtoUINT(posToken[1], locationY);

	strBackgrand=ServeManuInfo[1];
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad((imageload+strBackgrand).GetBuffer(0));
	CBitmap backimage = pBitmap.GetWinBitmap();
	SIZE bmSize;
	backimage.GetSize(bmSize);
	SetWindowPos(NULL,locationX,locationY,bmSize.cx, bmSize.cy,SWP_SHOWWINDOW);

	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CServeCheckPopDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);

	bDestoryFlag=TRUE;

	return 0;
}
LRESULT CServeCheckPopDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeCheckPopDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeCheckPopDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeCheckPopDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	GetParent().PostMessage(WM_SERVEDLGMANUMESSAGE, nID);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeCheckPopDlg::OnEraseBkgnd(CDCHandle dc)
{
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad((imageload+strBackgrand).GetBuffer(0));
	CBitmap backimage = pBitmap.GetWinBitmap();
	// create memory DC
	dc.SetBkColor(RGB(255,0,0));
	CDC * pMemDC = new CDC;
	pMemDC -> CreateCompatibleDC(dc.m_hDC);
	CBitmapHandle pOldBitmap;

	SIZE bmSize;
	backimage.GetSize(bmSize);
	pOldBitmap = pMemDC -> SelectBitmap(backimage);
	dc.BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
	pMemDC -> SelectBitmap(pOldBitmap);
	delete pMemDC;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeCheckPopDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	BOOL bPosFind = FALSE;
	
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeCheckPopDlg::OnLButtonUp(UINT nFlags, CPoint point)
{

}
//--------------------------------------------------------------
//|
//|그리기 함수
//|
//---------------------------------------------------------------
LRESULT CServeCheckPopDlg::OnPaint(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CPaintDC dc(m_hWnd);
	// 여기서 뭔가를 실제로 그려준다.
	return 0;
}