//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "../QRCode/qrencoder.h"
#include "../QRCode/QRCode.h"
#include "ServePopDlg.h"

#define POPID_STATICIMAGE 1000
#define POPID_GIGIMAGE    1001
#define POPID_QRCODE		1002
#define POPID_CLOSE		1005

CServePopDlg::CServePopDlg():
bDestoryFlag(TRUE)
{

}
////////////////////////////interface 재정의///////////////////////////////
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
void CServePopDlg::initDlg(UINT infouid, HWND _hWnd)
{
	uCreateInfo=infouid; bDestoryFlag=FALSE;
}
//Dlg 생성 초기화(이미지파일 직접로딩)
void CServePopDlg::initDlg(LPCTSTR infoui, HWND _hWnd)
{
	popimage=infoui;  bDestoryFlag=FALSE;
}
//Dlg Show
void CServePopDlg::DlgShow(int nCmdShow, int _startImage)
{

}
//이미지 선택
void CServePopDlg::ImageChange(int _ImageNum)
{

}
//배경 애니메이션
void CServePopDlg::DrawAnimation()
{

}
//생성 타임 가져오기
DWORD CServePopDlg::GetShowTime()
{
	return 0;
}
//파괴
void CServePopDlg::DestoryDlg()
{

}
//모달 close
void CServePopDlg::ModalClose()
{
	if(bDestoryFlag==FALSE)
		PostMessage(WM_CLOSE);
	bDestoryFlag=TRUE;
}
//활성화 상태
BOOL CServePopDlg::isActive()
{
	return bDestoryFlag!=TRUE;
}
//dlg 메시지
BOOL CServePopDlg::Msg(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return FALSE;
}
LRESULT CServePopDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	int iX  = GetSystemMetrics(SM_CXSCREEN);
	int iY  = GetSystemMetrics(SM_CYSCREEN);

	vector<CString> ImgToken;
	CTypeChangHelp::Tokenize(popimage.GetBuffer(0), ImgToken);
	UINT QRStringNum;
	if(CTypeChangHelp::stringtoUINT(ImgToken[4], QRStringNum))
	{
		
	}
	//팝업 이미지(static Image)
	pPopItem.Create(m_hWnd, CRect(0, 0, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, POPID_STATICIMAGE);
	//pPopItem.initSuperStatic(UIRoot+_T("\\")+ImgToken[0], TRUE);
	//버튼 또는 static 이미지 클릭 이벤트 받기 위해서 
	pPopItem.EnableWindow(FALSE);
	//위 이미지(static 이미지)
	CSize bmSize = pPopItem.GetImageSize();
	//GIF 이미지(GIF 애니메이션)
	int Gifcy=0;
	if(ImgToken[1].Compare(_T("0"))!=0)
	{
		pGifSub.Create(m_hWnd, CRect(0, bmSize.cy, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, POPID_GIGIMAGE);
		//pGifSub.initSuperStaticGif(UIRoot+_T("\\")+ImgToken[1]);
		CSize gifsize = pGifSub.GetImageSize();
		Gifcy = gifsize.cy;
	}
	if(ImgToken.size()>6)
	{
		UINT xpos=0;
		UINT ypos=0;
		CTypeChangHelp::stringtoUINT(ImgToken[6], xpos);
		CTypeChangHelp::stringtoUINT(ImgToken[7], ypos);
		PopClose.Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, POPID_CLOSE);
		//PopClose.initSuperButton(UIRoot+_T("\\")+ImgToken[8]);
	}

	CTypeChangHelp::stringtoUINT(ImgToken[5], dwTimeOutContent);
// 	//종료 타이머
	if(dwTimeOutContent)
	{
		m_Timer.SetTimerOwner(this); 
		if(!m_Timer.SetInterval(dwTimeOutContent)) 
		{ 
			return FALSE; 
		} 
		m_Timer.SetCount(1); 
		m_Timer.StartTimer(); 
	}

	SetWindowPos(NULL,0,iY-(bmSize.cy+Gifcy),bmSize.cx , bmSize.cy+Gifcy ,SWP_SHOWWINDOW);
	bDestoryFlag=FALSE;
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServePopDlg::OnMMTimer(UINT uID)
{
	ModalClose();
}
LRESULT CServePopDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	m_Timer.StopTimer();
	EndDialog(wID);
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServePopDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServePopDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CServePopDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	// unregister message filtering and idle updates
	
	if(QRCode.IsWindow())
		QRCode.DestroyWindow();
	if(pPopItem.IsWindow())
		pPopItem.DestroyWindow();
 	if(pGifSub.m_hWnd && pGifSub.IsWindow())
 	{
		pGifSub.GifUnLoad();
 		pGifSub.DestroyWindow();
 	}
	if(PopClose.IsWindow())
		PopClose.DestroyWindow();
	bDestoryFlag=TRUE;
	m_Timer.StopTimer();

	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServePopDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServePopDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	if((point.x>0 && point.x<50)&& (point.y>0 && point.y<50))
	{
		ModalClose();
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServePopDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	switch (nID)
	{
	case POPID_CLOSE:
		{
			ModalClose();
		}
		break;
	}

}