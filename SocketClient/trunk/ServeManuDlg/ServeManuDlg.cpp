//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ServeManuDlg.h"
CServeManuDlg::CServeManuDlg():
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
void CServeManuDlg::initDlg(UINT infouid, HWND _hWnd)
{
	uCreateInfo=infouid;
}
//Dlg 생성 초기화(이미지파일 직접로딩)
void CServeManuDlg::initDlg(LPCTSTR infoui, HWND _hWnd)
{
}
//Dlg Show
void CServeManuDlg::DlgShow(int nCmdShow, int _startImage)
{

}
//이미지 선택
void CServeManuDlg::ImageChange(int _ImageNum)
{

}
//배경 애니메이션
void CServeManuDlg::DrawAnimation()
{
	if(staanilist.IsEmpty()==FALSE)
	{
		POSITION pos = staanilist.GetStartPosition();
		while (pos)
		{
			StaAniListPair bitpair = NULL;
			bitpair = staanilist.GetNext(pos);
			bitpair->m_value->SetAnimation();
		}
	}
	if(stapushlist.IsEmpty()==FALSE)
	{
		POSITION pos = stapushlist.GetStartPosition();
		while (pos)
		{
			StaPushListPair bitpair = NULL;
			bitpair = stapushlist.GetNext(pos);
			bitpair->m_value->SetAnimation();
		}
	}
	if(stapushselectlist.IsEmpty()==FALSE)
	{
		POSITION pos = stapushselectlist.GetStartPosition();
		while (pos)
		{
			StaPushSelectListPair bitpair = NULL;
			bitpair = stapushselectlist.GetNext(pos);
			bitpair->m_value->SetAnimation();
		}
	}
	if(mediaplaylist.IsEmpty()==FALSE)
	{
		POSITION pos = mediaplaylist.GetStartPosition();
		while (pos)
		{
			MediaListPair bitpair = NULL;
			bitpair = mediaplaylist.GetNext(pos);
			bitpair->m_value->ThreadLoopFunction(bitpair->m_value);
		}
	}
}
//생성 타임 가져오기
DWORD CServeManuDlg::GetShowTime()
{
	return 0;
}
//파괴
void CServeManuDlg::DestoryDlg()
{
	if(mediaplaylist.IsEmpty()==FALSE)
	{
		POSITION pos = mediaplaylist.GetStartPosition();
		while (pos)
		{
			MediaListPair bitpair = NULL;
			bitpair = mediaplaylist.GetNext(pos);
			bitpair->m_value->ReleaseDShow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		mediaplaylist.RemoveAll();
	}
}
//모달 close
void CServeManuDlg::ModalClose()
{

}
//활성화 상태
BOOL CServeManuDlg::isActive()
{
	return bDestoryFlag!=TRUE;
}
//dlg 메시지
BOOL CServeManuDlg::Msg(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return FALSE;
}
LRESULT CServeManuDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	DragAcceptFiles();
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

	strBackgrand=ServeManuInfo[1];
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad((imageload+strBackgrand).GetBuffer(0));
	CBitmap backimage = pBitmap.GetWinBitmap();
	SIZE bmSize;
	backimage.GetSize(bmSize);
	SetWindowPos(NULL,locationX,locationY,bmSize.cx, bmSize.cy,SWP_SHOWWINDOW);

	vector<CString> ControlStrToken;
	UINT funckind;
	UINT xpos;
	UINT ypos;
	for (int i = 2; i < (int)ServeManuInfo.size(); i++)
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
		case 0:
			{
				CSuperButton* pBtn=NULL;
				pBtn=new CSuperButton();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[4], CtrlId);
				pBtn->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pBtn->initSuperButton(imageload+ControlStrToken[3]);
				btnlist[CtrlId]=pBtn;
			}break;
		case 1:
			{
				CSuperButton* pBtn=NULL;
				pBtn=new CSuperButton();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[5], CtrlId);
				pBtn->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pBtn->initRgnSuperButton(imageload+ControlStrToken[3], imageload+ControlStrToken[4]);
				btnlist[CtrlId]=pBtn;
			}break;
		case 2:
			{
				CSuperStatic* pSta=NULL;
				pSta=new CSuperStatic();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[4], CtrlId);
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pSta->initSuperStatic(imageload+ControlStrToken[3]);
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
		case 4:
			{
				CSuperStaticDivide* pSta=NULL;
				pSta=new CSuperStaticDivide();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[5], CtrlId);
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pSta->initSuperStatic(imageload+ControlStrToken[3], imageload+ControlStrToken[4]);
				stadividelist[CtrlId]=pSta;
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
		case 6:
			{
				CDShowPlay* MediaPlay = new CDShowPlay();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[4], CtrlId);
				MediaPlay->initDShow(imageload+ControlStrToken[3], m_hWnd);
				mediaplaylist[CtrlId]=MediaPlay;
			}break;
		case 7:
			{
				CSuperStaticPush* pSta=NULL;
				pSta=new CSuperStaticPush();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[5], CtrlId);
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pSta->initSuperStatic(imageload+ControlStrToken[3], imageload+ControlStrToken[4], TRUE);
				stapushlist[CtrlId]=pSta;
			}break;
		case 8:
			{
				CSuperStatic* pSta=NULL;
				pSta=new CSuperStatic();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[5], CtrlId);
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pSta->initRgnSuperStatic(imageload+ControlStrToken[3], imageload+ControlStrToken[4]);
				pSta->StaticCtrlShow(SW_HIDE);
				checklist[CtrlId]=pSta;
			}break;
		case 9:
			{
				CSuperStaticPushSelect* pSta=NULL;
				pSta=new CSuperStaticPushSelect();
				UINT CtrlId=0;
				CTypeChangHelp::stringtoUINT(ControlStrToken[5], CtrlId);
				pSta->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
				pSta->initSuperStatic(imageload+ControlStrToken[3], imageload+ControlStrToken[4], TRUE);
				stapushselectlist[CtrlId]=pSta;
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
LRESULT CServeManuDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);

	bDestoryFlag=TRUE;
	if(btnlist.IsEmpty()==FALSE)
	{
		POSITION pos = btnlist.GetStartPosition();
		while (pos)
		{
			BtnListPair bitpair = NULL;
			bitpair = btnlist.GetNext(pos);
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		btnlist.RemoveAll();
	}
	if(staanilist.IsEmpty()==FALSE)
	{
		POSITION pos = staanilist.GetStartPosition();
		while (pos)
		{
			StaAniListPair bitpair = NULL;
			bitpair = staanilist.GetNext(pos);
			if(bitpair->m_value)
			{
				bitpair->m_value->StaticDeleteItem();
				bitpair->m_value->DestroyWindow();
				delete bitpair->m_value; bitpair->m_value=NULL;
			}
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
			bitpair->m_value->StaticDeleteItem();
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		stalist.RemoveAll();
	}
	if(checklist.IsEmpty()==FALSE)
	{
		POSITION pos = checklist.GetStartPosition();
		while (pos)
		{
			StaListPair bitpair = NULL;
			bitpair = checklist.GetNext(pos);
			bitpair->m_value->StaticDeleteItem();
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		checklist.RemoveAll();
	}
	if(stadividelist.IsEmpty()==FALSE)
	{
		POSITION pos = stadividelist.GetStartPosition();
		while (pos)
		{
			StaDivListPair bitpair = NULL;
			bitpair = stadividelist.GetNext(pos);
			bitpair->m_value->StaticDeleteItem();
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		stadividelist.RemoveAll();
	}
	if(stapushlist.IsEmpty()==FALSE)
	{
		POSITION pos = stapushlist.GetStartPosition();
		while (pos)
		{
			StaPushListPair bitpair = NULL;
			bitpair = stapushlist.GetNext(pos);
			bitpair->m_value->StaticDeleteItem();
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		stapushlist.RemoveAll();
	}
	if(stapushselectlist.IsEmpty()==FALSE)
	{
		POSITION pos = stapushselectlist.GetStartPosition();
		while (pos)
		{
			StaPushSelectListPair bitpair = NULL;
			bitpair = stapushselectlist.GetNext(pos);
			bitpair->m_value->StaticDeleteItem();
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		stapushselectlist.RemoveAll();
	}
	if(stagiflist.IsEmpty()==FALSE)
	{
		POSITION pos = stagiflist.GetStartPosition();
		while (pos)
		{
			StaGifListPair bitpair = NULL;
			bitpair = stagiflist.GetNext(pos);
			bitpair->m_value->GifUnLoad();
			bitpair->m_value->StaticDeleteItem();
			bitpair->m_value->DestroyWindow();
			delete bitpair->m_value;
		}
		//리스트에서 모두 삭제
		stagiflist.RemoveAll();
	}
	return 0;
}
LRESULT CServeManuDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeManuDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeManuDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeManuDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	if(stapushselectlist.IsEmpty()==FALSE)
	{
		GetParent().PostMessage(WM_MULTITAGSELECT, nID);
	}
 	else
 	{
		GetParent().PostMessage(WM_SERVEDLGMANUMESSAGE, nID);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeManuDlg::OnEraseBkgnd(CDCHandle dc)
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
void CServeManuDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	BOOL bPosFind = FALSE;
	if(mediaplaylist.IsEmpty()==FALSE)
	{
		POSITION pos = mediaplaylist.GetStartPosition();
		while (pos)
		{
			MediaListPair bitpair = NULL;
			bitpair = mediaplaylist.GetNext(pos);
			GetParent().PostMessage(WM_SERVEDLGMANUMESSAGE, bitpair->m_value->GetMediaId());
			break;
		}
	}
	if(bPosFind == FALSE)
	{
		if(stagiflist.IsEmpty()==FALSE)
		{
			POSITION pos = stagiflist.GetStartPosition();
			while (pos)
			{
				StaGifListPair bitpair = NULL;
				bitpair = stagiflist.GetNext(pos);
				UINT uid = 0;
				if(bitpair->m_value->GetId(point, uid))
				{
					GetParent().PostMessage(WM_SERVEDLGMANUMESSAGE, uid);
					break;
				}
			}
		}
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CServeManuDlg::OnMediaEvent(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	if(mediaplaylist.IsEmpty()==FALSE)
	{
		POSITION pos = mediaplaylist.GetStartPosition();
		while (pos)
		{
			MediaListPair bitpair = NULL;
			bitpair = mediaplaylist.GetNext(pos);
			if(bitpair->m_value->GetMediaId()==lParam)
			{
				bitpair->m_value->MediaPlayLoop(wParam, lParam);
				break;
			}
		}
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeManuDlg::OnLButtonUp(UINT nFlags, CPoint point)
{

}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeManuDlg::OnDropFiles(HDROP hDropInfo)
{

}
//--------------------------------------------------------------
//|
//|그리기 함수
//|
//---------------------------------------------------------------
LRESULT CServeManuDlg::OnPaint(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CPaintDC dc(m_hWnd);
	// 여기서 뭔가를 실제로 그려준다.
	if(mediaplaylist.IsEmpty()==FALSE)
	{
		POSITION pos = mediaplaylist.GetStartPosition();
		while (pos)
		{
			MediaListPair bitpair = NULL;
			bitpair = mediaplaylist.GetNext(pos);
			bitpair->m_value->RePaintVideo();
		}
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeManuDlg::MediaStop()
{
	if(mediaplaylist.IsEmpty()==FALSE)
	{
		POSITION pos = mediaplaylist.GetStartPosition();
		while (pos)
		{
			MediaListPair bitpair = NULL;
			bitpair = mediaplaylist.GetNext(pos);
			bitpair->m_value->MediaStop();
		}
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CServeManuDlg::MediaRun()
{
	if(mediaplaylist.IsEmpty()==FALSE)
	{
		POSITION pos = mediaplaylist.GetStartPosition();
		while (pos)
		{
			MediaListPair bitpair = NULL;
			bitpair = mediaplaylist.GetNext(pos);
			bitpair->m_value->MediaRun();
		}
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CServeManuDlg::tagSelectClear()
{
	BOOL b = FALSE;
	if(stapushselectlist.IsEmpty()==FALSE)
	{
		POSITION pos = stapushselectlist.GetStartPosition();
		while (pos)
		{
			StaPushSelectListPair bitpair = NULL;
			bitpair = stapushselectlist.GetNext(pos);
			bitpair->m_value->tagSelectClear();
		}
	}
	return b;
}