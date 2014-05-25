//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ServeManuTabDlg.h"
CServeManuTabDlg::CServeManuTabDlg():
bDestoryFlag(FALSE),
uCreateInfo(0),
aniFlag(FALSE),
aniTime(0),
imageloadinfo(""),
imageload("")
,dwHidTime(0)
,selectBackgrand(0)
,ShowWin(SW_HIDE)
{

}
CServeManuTabDlg::~CServeManuTabDlg()
{
}
////////////////////////////interface 재정의///////////////////////////////
//Dlg 생성초기화 함수 uid는 string dlg 생성정보
void CServeManuTabDlg::initDlg(UINT infouid, HWND _hWnd)
{
	uCreateInfo=infouid;
}
//Dlg 생성 초기화(이미지파일 직접로딩)
void CServeManuTabDlg::initDlg(LPCTSTR infoui, HWND _hWnd)
{
}
//Dlg Show
void CServeManuTabDlg::DlgShow(int nCmdShow, int _startImage)
{
	if(nCmdShow==SW_SHOW && ShowWin != SW_SHOW)
	{
		//창 생성 타임
		dwDlgActiveTime=GetTickCount();
		ShowWin = SW_SHOW;
		ShowWindow(ShowWin);
	}
	else if(nCmdShow==SW_HIDE && ShowWin != SW_HIDE)
	{
		ShowWin = SW_HIDE;
		ShowWindow(ShowWin);
	}
}
//이미지 선택
void CServeManuTabDlg::ImageChange(int _ImageNum)
{
	if(_ImageNum==0)
	{
		DlgShow(SW_HIDE);
	}
	else
	{
		selectBackgrand=_ImageNum-1;
		if(ShowWin==SW_HIDE)
		{
			DlgShow(SW_SHOW);
			UpdateWindow();
		}
		else
		{
			InvalidateRect(NULL);
		}
	}
}
//배경 애니메이션
void CServeManuTabDlg::DrawAnimation()
{
	if(ShowWin == SW_SHOW)
	{
		if(dwHidTime!=0 && GetTickCount() > dwDlgActiveTime+dwHidTime)
		{
			DlgShow(SW_HIDE);
		}
		if(staanilist.IsEmpty()==FALSE && ShowWin == SW_SHOW)
		{
			POSITION pos = staanilist.GetStartPosition();
			while (pos)
			{
				StaAniListPair bitpair = NULL;
				bitpair = staanilist.GetNext(pos);
				bitpair->m_value->SetAnimation();
			}
		}
	}
}
//생성 타임 가져오기
DWORD CServeManuTabDlg::GetShowTime()
{
	return 0;
}
//윈도우 SW_SHOW 인가
BOOL CServeManuTabDlg::IsWindowShow()
{
	return ShowWin == SW_SHOW;
}
//파괴
void CServeManuTabDlg::DestoryDlg()
{
	if(staanilist.IsEmpty()==FALSE)
	{
		POSITION pos = staanilist.GetStartPosition();
		while (pos)
		{
			StaAniListPair bitpair = NULL;
			bitpair = staanilist.GetNext(pos);
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		staanilist.RemoveAll();
	}
	if(stalist.IsEmpty()==FALSE)
	{
		POSITION pos = stalist.GetStartPosition();
		while (pos)
		{
			StaListPair bitpair = NULL;
			bitpair = stalist.GetNext(pos);
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		stalist.RemoveAll();
	}
	if(stagiflist.IsEmpty()==FALSE)
	{
		POSITION pos = stagiflist.GetStartPosition();
		while (pos)
		{
			StaGifListPair bitpair = NULL;
			bitpair = stagiflist.GetNext(pos);
			bitpair->m_value->GifUnLoad();
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		stagiflist.RemoveAll();
	}
	if(m_hRgn)
	{
		m_hRgn.DeleteObject();
	}
	strBackgrand.clear();
}
//모달 close
void CServeManuTabDlg::ModalClose()
{

}
//활성화 상태
BOOL CServeManuTabDlg::isActive()
{
	return bDestoryFlag!=TRUE;
}
//dlg 메시지
BOOL CServeManuTabDlg::Msg(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return FALSE;
}
LRESULT CServeManuTabDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	//=============================================
	// 
	//=============================================
	ModifyStyle(0, WS_CLIPCHILDREN|WS_CHILDWINDOW);

	vecFileStreamString ServeManuInfo;
	if(GAFileStream::CreateLineReadFile(imageloadinfo, ServeManuInfo)==FALSE) return 0;
	UINT locationX;
	UINT locationY;
	vector<CString> posToken;
	CTypeChangHelp::Tokenize(ServeManuInfo[0].GetBuffer(0), posToken);
	CTypeChangHelp::stringtoUINT(posToken[0], locationX);
	CTypeChangHelp::stringtoUINT(posToken[1], locationY);

	vector<CString> imgToken;
	CTypeChangHelp::Tokenize(ServeManuInfo[2].GetBuffer(0), imgToken);

	if(imgToken[0].Compare(_T("00"))!=0)
	{
		//윈도우 Rgn
		_GARgn::SetShapeBitmap(imageload + imgToken[0],RGB(254,254,254),RGB(255,255,255),m_hRgn);
		SetWindowRgn(m_hRgn, false);
	}

	//hide time
	UINT _hidetime;
	CTypeChangHelp::stringtoUINT(imgToken[1], _hidetime);
	dwHidTime = _hidetime;

	//hide time
	UINT _alpha;
	CTypeChangHelp::stringtoUINT(imgToken[2], _alpha);
	if(_alpha)
	{
		SetWindowLong (GWL_EXSTYLE, GetWindowLong(GWL_EXSTYLE) | WS_EX_LAYERED );
		SetLayeredWindowAttributes(m_hWnd, 0, _alpha, LWA_ALPHA);
	}

	imgToken.clear();
	CTypeChangHelp::Tokenize(ServeManuInfo[1].GetBuffer(0), imgToken);
	for (int i = 0; i < (int)imgToken.size(); i++)
	{
		strBackgrand.push_back(imgToken[i]);
	}
	//배경 이미지
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad((imageload+strBackgrand[0]).GetBuffer(0));
	CBitmap backimage = pBitmap.GetWinBitmap();
	SIZE bmSize;
	backimage.GetSize(bmSize);
	SetWindowPos(NULL,locationX,locationY,bmSize.cx, bmSize.cy,SWP_SHOWWINDOW);

	vector<CString> ControlStrToken;
	UINT funckind;
	UINT xpos;
	UINT ypos;
	for (int i = 3; i < (int)ServeManuInfo.size(); i++)
	{
		ControlStrToken.clear();
		funckind=0;
		xpos=0;
		ypos=0;
		CTypeChangHelp::Tokenize(ServeManuInfo[i].GetBuffer(0), ControlStrToken);
		CTypeChangHelp::stringtoUINT(ControlStrToken[0], funckind);
		CTypeChangHelp::stringtoUINT(ControlStrToken[1], xpos);
		CTypeChangHelp::stringtoUINT(ControlStrToken[2], ypos);
		switch (funckind)
		{
		case 2:
			{
				CSuperStatic* pSta=NULL;
				pSta=new CSuperStatic();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[4], CtrlId);
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pSta->initSuperStatic(imageload+ControlStrToken[3], TRUE);
				stalist[CtrlId]=pSta;
			}break;
		case 3:
			{
				CSuperStaticAnimation* pSta=NULL;
				pSta=new CSuperStaticAnimation();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[5], CtrlId);
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pSta->initSuperStatic(imageload+ControlStrToken[3], imageload+ControlStrToken[4]);
				staanilist[CtrlId]=pSta;
			}break;
		case 5:
			{
				CSuperStaticGif* pSta=NULL;
				pSta=new CSuperStaticGif();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[4], CtrlId);
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pSta->initSuperStaticGif(imageload+ControlStrToken[3]);
				stagiflist[CtrlId]=pSta;
			}break;
		}
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CServeManuTabDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);

	bDestoryFlag=TRUE;

	return 0;
}
LRESULT CServeManuTabDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeManuTabDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeManuTabDlg::OnEraseBkgnd(CDCHandle dc)
{
	if((int) strBackgrand.size() > selectBackgrand && strBackgrand[selectBackgrand].Compare(_T(""))!=0)
	{
		CGdiPlusBitmapResource pBitmap;
		pBitmap.FileLoad((imageload+strBackgrand[selectBackgrand]).GetBuffer(0));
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
	}
	return FALSE;
}
