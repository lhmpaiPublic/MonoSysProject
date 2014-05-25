
#include "stdAfx.h"

//--------------------------------------------------------------
//|
//|버튼 멤버 함수
//|
//---------------------------------------------------------------
//
#ifdef WINCE
//#include <InitGuid.h>
#include <imaging.h>
#endif //WINCE
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CSuperStaticDivide::CSuperStaticDivide(void):
mgnum(0),
bNeedImage(TRUE)
{
	staticimage.clear();
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CSuperStaticDivide::~CSuperStaticDivide(void)
{
}
//--------------------------------------------------------------
//|
//|서브 클래싱 함수
//|
//---------------------------------------------------------------
BOOL CSuperStaticDivide::SubclassWindow(HWND hWnd)
{
	ATLASSERT(::IsWindow(hWnd));
	BOOL bRet = CWindowImpl<CSuperStaticDivide, CStatic>::SubclassWindow(hWnd);
	return bRet;
}
//--------------------------------------------------------------
//|
//|초기화 함수
//|
//---------------------------------------------------------------
void CSuperStaticDivide::initSuperStatic(UINT ImageId, CString EventPos, BOOL bOwnerDraw)
{
	fontinfo.lfHeight   = 12;
	fontinfo.lfWeight   = 0;
	fontinfo.lfEscapement  = 0;
	fontinfo.lfOrientation  = 0;
	fontinfo.lfWeight   = FW_BOLD;
	fontinfo.lfItalic   = FALSE;
	fontinfo.lfUnderline  = FALSE;
	fontinfo.lfStrikeOut  = FALSE;
	fontinfo.lfCharSet   = DEFAULT_CHARSET;
	fontinfo.lfClipPrecision = CLIP_CHARACTER_PRECIS;
	fontinfo.lfQuality   = DEFAULT_QUALITY;
	fontinfo.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
	_tcscpy_s(fontinfo.lfFaceName, sizeof(fontinfo.lfFaceName)/sizeof(fontinfo.lfFaceName[0]), _T("굴림체"));
	fontcolor=0;
	vecFileStreamString EventposInfo;
	if(GAFileStream::CreateLineReadFile(EventPos, EventposInfo))
	{
		vector<CString> Token;
		for (int i = 0; i < (int) EventposInfo.size(); i++)
		{
			Token.clear();
			CTypeChangHelp::Tokenize(EventposInfo[i].GetBuffer(0), Token);
			if(Token[0].Compare(_T("id"))==0)
			{
				UINT _storagekey=0;
				UINT EventId=0;
				UINT EventLeft=0;
				UINT EventTop=0;
				UINT EventRight=0;
				UINT EventBottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], EventId);
				CTypeChangHelp::stringtoUINT(Token[3], EventLeft);
				CTypeChangHelp::stringtoUINT(Token[4], EventTop);
				CTypeChangHelp::stringtoUINT(Token[5], EventRight);
				CTypeChangHelp::stringtoUINT(Token[6], EventBottom);
				eventpos.AddData(_storagekey, EventId, CRect(EventLeft, EventTop, EventRight, EventBottom));
			}
			else if(Token[0].Compare(_T("keysize"))==0)
			{
				UINT keycount;
				CTypeChangHelp::stringtoUINT(Token[1], keycount);
				eventpos.initRectId(keycount);
			}
		}
	}
	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(ImageId,"PNG");
	CBitmap bit = pBitmap.GetWinBitmap();
	if(DivideHbitmap(HBITMAP(bit)))
	{
		SIZE bmSize;
		staticimage[0].GetSize(bmSize);
		SetWindowPos(NULL, 0,0, bmSize.cx,bmSize.cy,SWP_NOMOVE|SWP_NOOWNERZORDER);
		if(bOwnerDraw)
		{
			ModifyStyle (0x0FL, SS_OWNERDRAW|SS_NOTIFY , SWP_FRAMECHANGED);
		}
		//자신의 위치 저장
		CRect rc;
		CRect Parentrc;
		GetParent().GetWindowRect(Parentrc);
		GetWindowRect(&rc);
		xpos = rc.left;
		ypos = rc.top-Parentrc.top;
	}
}
//--------------------------------------------------------------
//|
//|초기화 함수
//|
//---------------------------------------------------------------
void CSuperStaticDivide::initSuperStatic(CString strbit, CString EventPos, BOOL bOwnerDraw)
{
	fontinfo.lfHeight   = 12;
	fontinfo.lfWeight   = 0;
	fontinfo.lfEscapement  = 0;
	fontinfo.lfOrientation  = 0;
	fontinfo.lfWeight   = FW_BOLD;
	fontinfo.lfItalic   = FALSE;
	fontinfo.lfUnderline  = FALSE;
	fontinfo.lfStrikeOut  = FALSE;
	fontinfo.lfCharSet   = DEFAULT_CHARSET;
	fontinfo.lfClipPrecision = CLIP_CHARACTER_PRECIS;
	fontinfo.lfQuality   = DEFAULT_QUALITY;
	fontinfo.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
	_tcscpy_s(fontinfo.lfFaceName, sizeof(fontinfo.lfFaceName)/sizeof(fontinfo.lfFaceName[0]), _T("굴림체"));
	fontcolor=0;

	vecFileStreamString EventposInfo;
	if(GAFileStream::CreateLineReadFile(EventPos, EventposInfo))
	{
		vector<CString> Token;
		for (int i = 0; i < (int) EventposInfo.size(); i++)
		{
			Token.clear();
			CTypeChangHelp::Tokenize(EventposInfo[i].GetBuffer(0), Token);
			if(Token[0].Compare(_T("id"))==0)
			{
				UINT _storagekey=0;
				UINT EventId=0;
				UINT EventLeft=0;
				UINT EventTop=0;
				UINT EventRight=0;
				UINT EventBottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], EventId);
				CTypeChangHelp::stringtoUINT(Token[3], EventLeft);
				CTypeChangHelp::stringtoUINT(Token[4], EventTop);
				CTypeChangHelp::stringtoUINT(Token[5], EventRight);
				CTypeChangHelp::stringtoUINT(Token[6], EventBottom);
				eventpos.AddData(_storagekey, EventId, CRect(EventLeft, EventTop, EventRight, EventBottom));
			}
			else if(Token[0].Compare(_T("keysize"))==0)
			{
				UINT keycount;
				CTypeChangHelp::stringtoUINT(Token[1], keycount);
				eventpos.initRectId(keycount);
			}
		}
	}

	if(DivideHbitmap(strbit))
	{
		SIZE bmSize;
		staticimage[0].GetSize(bmSize);
		SetWindowPos(NULL, 0,0, bmSize.cx,bmSize.cy,SWP_NOMOVE|SWP_NOOWNERZORDER);
		if(bOwnerDraw)
		{
			ModifyStyle (0x0FL, SS_OWNERDRAW|SS_NOTIFY , SWP_FRAMECHANGED);
		}
		//자신의 위치 저장
		CRect rc;
		CRect Parentrc;
		GetParent().GetWindowRect(Parentrc);
		GetWindowRect(&rc);
		xpos = rc.left;
		ypos = rc.top-Parentrc.top;
	}
}
//--------------------------------------------------------------
//|
//|초기화 함수
//|
//---------------------------------------------------------------
void CSuperStaticDivide::initSuperStatic(HINSTANCE hResDll, UINT ImageId, CString EventPos, BOOL bOwnerDraw)
{
	fontinfo.lfHeight   = 12;
	fontinfo.lfWeight   = 0;
	fontinfo.lfEscapement  = 0;
	fontinfo.lfOrientation  = 0;
	fontinfo.lfWeight   = FW_BOLD;
	fontinfo.lfItalic   = FALSE;
	fontinfo.lfUnderline  = FALSE;
	fontinfo.lfStrikeOut  = FALSE;
	fontinfo.lfCharSet   = DEFAULT_CHARSET;
	fontinfo.lfClipPrecision = CLIP_CHARACTER_PRECIS;
	fontinfo.lfQuality   = DEFAULT_QUALITY;
	fontinfo.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
	_tcscpy_s(fontinfo.lfFaceName, sizeof(fontinfo.lfFaceName)/sizeof(fontinfo.lfFaceName[0]), _T("굴림체"));
	fontcolor=0;

	vecFileStreamString EventposInfo;
	if(GAFileStream::CreateLineReadFile(EventPos, EventposInfo))
	{
		vector<CString> Token;
		for (int i = 0; i < (int) EventposInfo.size(); i++)
		{
			Token.clear();
			CTypeChangHelp::Tokenize(EventposInfo[i].GetBuffer(0), Token);
			if(Token[0].Compare(_T("id"))==0)
			{
				UINT _storagekey=0;
				UINT EventId=0;
				UINT EventLeft=0;
				UINT EventTop=0;
				UINT EventRight=0;
				UINT EventBottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], EventId);
				CTypeChangHelp::stringtoUINT(Token[3], EventLeft);
				CTypeChangHelp::stringtoUINT(Token[4], EventTop);
				CTypeChangHelp::stringtoUINT(Token[5], EventRight);
				CTypeChangHelp::stringtoUINT(Token[6], EventBottom);
				eventpos.AddData(_storagekey, EventId, CRect(EventLeft, EventTop, EventRight, EventBottom));
			}
			else if(Token[0].Compare(_T("keysize"))==0)
			{
				UINT keycount;
				CTypeChangHelp::stringtoUINT(Token[1], keycount);
				eventpos.initRectId(keycount);
			}
		}
	}
	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(ImageId,"PNG", hResDll);
	CBitmap bit = pBitmap.GetWinBitmap();
	if(DivideHbitmap(HBITMAP(bit)))
	{
		SIZE bmSize;
		staticimage[0].GetSize(bmSize);
		SetWindowPos(NULL, 0,0, bmSize.cx,bmSize.cy,SWP_NOMOVE|SWP_NOOWNERZORDER);
		if(bOwnerDraw)
		{
			ModifyStyle (0x0FL, SS_OWNERDRAW|SS_NOTIFY , SWP_FRAMECHANGED);
		}
		//자신의 위치 저장
		CRect rc;
		CRect Parentrc;
		GetParent().GetWindowRect(Parentrc);
		GetWindowRect(&rc);
		xpos = rc.left;
		ypos = rc.top-Parentrc.top;
	}
}
#ifdef WINCE
//--------------------------------------------------------------
//|
//|초기화 함수
//|
//---------------------------------------------------------------
void CSuperStaticDivide::initSuperStatic(UINT ImageId, LPCWSTR type, CString EventPos, BOOL bOwnerDraw)
{
	fontinfo.lfHeight   = 12;
	fontinfo.lfWeight   = 0;
	fontinfo.lfEscapement  = 0;
	fontinfo.lfOrientation  = 0;
	fontinfo.lfWeight   = FW_BOLD;
	fontinfo.lfItalic   = FALSE;
	fontinfo.lfUnderline  = FALSE;
	fontinfo.lfStrikeOut  = FALSE;
	fontinfo.lfCharSet   = DEFAULT_CHARSET;
	fontinfo.lfClipPrecision = CLIP_CHARACTER_PRECIS;
	fontinfo.lfQuality   = DEFAULT_QUALITY;
	fontinfo.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
	_tcscpy_s(fontinfo.lfFaceName, sizeof(fontinfo.lfFaceName)/sizeof(fontinfo.lfFaceName[0]), _T("굴림체"));
	fontcolor=0;

	if(MakeResource(GetModuleHandle(NULL),ImageId,type))
	{
		SIZE bmSize;
		staticimage[0].GetSize(bmSize);
		SetWindowPos(NULL, 0,0, bmSize.cx,bmSize.cy,SWP_NOMOVE|SWP_NOOWNERZORDER);
		if(bOwnerDraw)
		{
			ModifyStyle (0x0FL, SS_OWNERDRAW|SS_NOTIFY , SWP_FRAMECHANGED);
		}
		//자신의 위치 저장
		CRect rc;
		CRect Parentrc;
		GetParent().GetWindowRect(Parentrc);
		GetWindowRect(&rc);
		xpos = rc.left;
		ypos = rc.top-Parentrc.top;
	}
}
#endif //WINCE
//--------------------------------------------------------------
//|
//|초기화 함수
//|
//---------------------------------------------------------------
void CSuperStaticDivide::initSuperStatic(CBitmapHandle bit, CString EventPos, BOOL bOwnerDraw)
{
	fontinfo.lfHeight   = 12;
	fontinfo.lfWeight   = 0;
	fontinfo.lfEscapement  = 0;
	fontinfo.lfOrientation  = 0;
	fontinfo.lfWeight   = FW_BOLD;
	fontinfo.lfItalic   = FALSE;
	fontinfo.lfUnderline  = FALSE;
	fontinfo.lfStrikeOut  = FALSE;
	fontinfo.lfCharSet   = DEFAULT_CHARSET;
	//CE에서 안되는 부분이다
#ifndef WINCE
	fontinfo.lfOutPrecision = OUT_CHARACTER_PRECIS;
#endif //WINCE
	fontinfo.lfClipPrecision = CLIP_CHARACTER_PRECIS;
	fontinfo.lfQuality   = DEFAULT_QUALITY;
	fontinfo.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
	_tcscpy_s(fontinfo.lfFaceName, sizeof(fontinfo.lfFaceName)/sizeof(fontinfo.lfFaceName[0]), _T("굴림체"));
	fontcolor=0;

	vecFileStreamString EventposInfo;
	if(GAFileStream::CreateLineReadFile(EventPos, EventposInfo))
	{
		vector<CString> Token;
		for (int i = 0; i < (int) EventposInfo.size(); i++)
		{
			Token.clear();
			CTypeChangHelp::Tokenize(EventposInfo[i].GetBuffer(0), Token);
			if(Token[0].Compare(_T("id"))==0)
			{
				UINT _storagekey=0;
				UINT EventId=0;
				UINT EventLeft=0;
				UINT EventTop=0;
				UINT EventRight=0;
				UINT EventBottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], EventId);
				CTypeChangHelp::stringtoUINT(Token[3], EventLeft);
				CTypeChangHelp::stringtoUINT(Token[4], EventTop);
				CTypeChangHelp::stringtoUINT(Token[5], EventRight);
				CTypeChangHelp::stringtoUINT(Token[6], EventBottom);
				eventpos.AddData(_storagekey, EventId, CRect(EventLeft, EventTop, EventRight, EventBottom));
			}
			else if(Token[0].Compare(_T("keysize"))==0)
			{
				UINT keycount;
				CTypeChangHelp::stringtoUINT(Token[1], keycount);
				eventpos.initRectId(keycount);
			}
		}
	}
	if(DivideHbitmap(bit))
	{
		SIZE bmSize;
		staticimage[0].GetSize(bmSize);
		SetWindowPos(NULL, 0,0, bmSize.cx,bmSize.cy,SWP_NOMOVE|SWP_NOOWNERZORDER);
		if(bOwnerDraw)
		{
			ModifyStyle (0x0FL, SS_OWNERDRAW|SS_NOTIFY , SWP_FRAMECHANGED);
		}
	}
	//자신의 위치 저장
	CRect rc;
	CRect Parentrc;
	GetParent().GetWindowRect(Parentrc);
	GetWindowRect(&rc);
	xpos = rc.left;
	ypos = rc.top-Parentrc.top;
}
//--------------------------------------------------------------
//|
//|초기화 함수
//|
//---------------------------------------------------------------
void CSuperStaticDivide::initRgnSuperStatic(UINT ImageId, UINT MaskId, CString EventPos, BOOL bOwnerDraw)
{
	fontinfo.lfHeight   = 12;
	fontinfo.lfWeight   = 0;
	fontinfo.lfEscapement  = 0;
	fontinfo.lfOrientation  = 0;
	fontinfo.lfWeight   = FW_BOLD;
	fontinfo.lfItalic   = FALSE;
	fontinfo.lfUnderline  = FALSE;
	fontinfo.lfStrikeOut  = FALSE;
	fontinfo.lfCharSet   = DEFAULT_CHARSET;
	fontinfo.lfClipPrecision = CLIP_CHARACTER_PRECIS;
	fontinfo.lfQuality   = DEFAULT_QUALITY;
	fontinfo.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
	_tcscpy_s(fontinfo.lfFaceName, sizeof(fontinfo.lfFaceName)/sizeof(fontinfo.lfFaceName[0]), _T("굴림체"));
	fontcolor=0;

	//Rgn 이미지 저장
	_GARgn::ImageLoadRgn(_Module.GetResourceInstance(),MaskId ,"PNG",m_hRgn);

	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(ImageId,"PNG");
	CBitmap bit = pBitmap.GetWinBitmap();
	if(bit && RgnDivideHbitmap(HBITMAP(bit)))
	{
		SIZE bmSize;
		staticimage[0].GetSize(bmSize);
		SetWindowPos(NULL, 0,0, bmSize.cx,bmSize.cy,SWP_NOMOVE|SWP_NOOWNERZORDER);
		if(bOwnerDraw)
		{
			ModifyStyle (0x0FL, SS_OWNERDRAW|SS_NOTIFY , SWP_FRAMECHANGED);
		}
		//자신의 위치 저장
		CRect rc;
		CRect Parentrc;
		GetParent().GetWindowRect(Parentrc);
		GetWindowRect(&rc);
		xpos = rc.left;
		ypos = rc.top-Parentrc.top;
	}
}
//--------------------------------------------------------------
//|
//|이미지 추가 함수
//|
//---------------------------------------------------------------
void CSuperStaticDivide::AddImagedata(CBitmapHandle bit)
{
	if(DivideHbitmap(bit))
	{
	}
	//CBitmapHandle h32BitBmp = (HBITMAP)CopyImage((HANDLE)bit, IMAGE_BITMAP, 0,0, LR_COPYRETURNORG);
	//staticimage.push_back(h32BitBmp);
}
//--------------------------------------------------------------
//|
//|이미지 추가 함수
//|
//---------------------------------------------------------------
void CSuperStaticDivide::AddImagedata(UINT ImageId)
{
	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(ImageId,"PNG");
	CBitmap bit = pBitmap.GetWinBitmap();
	if(DivideHbitmap(HBITMAP(bit)))
	{
	}
	//CBitmapHandle h32BitBmp = (HBITMAP)CopyImage((HANDLE)bit, IMAGE_BITMAP, 0,0, LR_COPYRETURNORG);
	//staticimage.push_back(h32BitBmp);
}
//--------------------------------------------------------------
//|
//|rgn + 이미지 추가 함수
//|
//---------------------------------------------------------------
void CSuperStaticDivide::AddImagedataRgn(UINT ImageId, UINT MaskId)
{
	//Rgn
	CRgnHandle hRgn;
	_GARgn::ImageLoadRgn(_Module.GetResourceInstance(),MaskId ,"PNG",hRgn);
	SetWindowRgn(hRgn, true);

	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(ImageId,"PNG");
	CBitmap bit = pBitmap.GetWinBitmap();
	if(RgnDivideHbitmap(HBITMAP(bit)))
	{
	}
	//CBitmapHandle h32BitBmp = (HBITMAP)CopyImage((HANDLE)bit, IMAGE_BITMAP, 0,0, LR_COPYRETURNORG);
	//staticimage.push_back(h32BitBmp);
}
//--------------------------------------------------------------
//|
//|오너 드로우 함수
//|
//---------------------------------------------------------------
void CSuperStaticDivide::DrawItem(LPDRAWITEMSTRUCT lpdis)
{
	CDC dc = lpdis->hDC;
#ifndef WINCE
	dc.SaveDC();
#endif //WINCE
	if(bNeedImage)
	{
		CDC * pMemDC = new CDC;
		pMemDC -> CreateCompatibleDC(lpdis->hDC);
		for(int staticset = 0; staticset<(int)staticimage.size(); staticset++)
		{
			CBitmapHandle pOldBitmap = pMemDC -> SelectBitmap(staticimage[staticset]);
			SIZE bmSize;
			staticimage[staticset].GetSize(bmSize);
			DrawWhiteText(pMemDC,bmSize);
			pMemDC -> SelectBitmap(pOldBitmap);
		}
		delete pMemDC;
		bNeedImage=FALSE;
	}
	DrawStatic(&dc,lpdis->itemState);
}
//--------------------------------------------------------------
//|
//|그려주는 함수
//|
//---------------------------------------------------------------
void CSuperStaticDivide::DrawStatic(CDC * pDC, UINT state)
{
	if(staticimage.size()==0)
		return;
	// create memory DC
	pDC->SetBkColor(RGB(255,0,0));
	CDC * pMemDC = new CDC;
	pMemDC -> CreateCompatibleDC(pDC->m_hDC);
	CBitmapHandle pOldBitmap;

	HRGN hRgn;
	if(m_hRgn)
	{
		// get region
		SetWindowRgn(m_hRgn, true);
		hRgn = CreateRectRgn(0, 0, 0, 0);
		GetWindowRgn(hRgn);
		::SelectClipRgn(pDC ->m_hDC, hRgn);
	}
	SIZE bmSize;
	staticimage[mgnum].GetSize(bmSize);
	pOldBitmap = pMemDC -> SelectBitmap(staticimage[mgnum]);
	pDC -> BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
	if(m_hRgn)
	{
		::SelectClipRgn(pDC -> m_hDC, NULL);
		// clean up
		DeleteObject(hRgn);
	}
	pMemDC -> SelectBitmap(pOldBitmap);
	delete pMemDC;
}
//--------------------------------------------------------------
//|
//|폰트 설정
//|
//---------------------------------------------------------------
void CSuperStaticDivide::SetSuperStaticFont(LOGFONT* _fontinfo,COLORREF* _fontcolor)
{
	BOOL b=FALSE;
	if(_fontinfo)
	{
		fontinfo.lfHeight   = _fontinfo->lfHeight;
		fontinfo.lfWeight   = _fontinfo->lfWeight;
		fontinfo.lfEscapement  = _fontinfo->lfEscapement;
		fontinfo.lfOrientation  = _fontinfo->lfOrientation ;
		fontinfo.lfWeight   = _fontinfo->lfWeight;
		fontinfo.lfItalic   = _fontinfo->lfItalic;
		fontinfo.lfUnderline  = _fontinfo->lfUnderline;
		fontinfo.lfStrikeOut  = _fontinfo->lfStrikeOut;
		fontinfo.lfCharSet   = _fontinfo->lfCharSet;
#ifndef WINCE
		fontinfo.lfOutPrecision = _fontinfo->lfOutPrecision;
#endif //WINCE
		fontinfo.lfClipPrecision = _fontinfo->lfClipPrecision;
		fontinfo.lfQuality   = _fontinfo->lfQuality;
		fontinfo.lfPitchAndFamily = _fontinfo->lfPitchAndFamily;
		_tcscpy_s(fontinfo.lfFaceName,sizeof(fontinfo.lfFaceName)/sizeof(fontinfo.lfFaceName[0]), _fontinfo->lfFaceName);
		b=TRUE;
	}
	if(_fontcolor)
	{
		fontcolor=*_fontcolor;
		b=TRUE;
	}
	if(b)
		bNeedImage=TRUE;
}
//--------------------------------------------------------------
//|
//|텍스트 쓴다
//|
//---------------------------------------------------------------
void CSuperStaticDivide::DrawWhiteText(CDC* pDC, SIZE bmSize)
{
	CString title;
	GetWindowText( title );
	if(title.GetLength())
	{
		CFont font;
		font.CreateFontIndirect(&fontinfo);
		int nOldMode = pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(fontcolor);
		HFONT hOldFont  = pDC->SelectFont (font);
		CRect textrc(30,0,bmSize.cx,bmSize.cy);
		pDC->DrawText (title, -1, textrc, DT_SINGLELINE | DT_LEFT |	DT_VCENTER);

		pDC->SelectFont (hOldFont);
		pDC->SetBkMode(nOldMode);
		title.ReleaseBuffer();
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CSuperStaticDivide::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|서브 클래싱 해제
//|
//---------------------------------------------------------------
HWND CSuperStaticDivide::UnsubclassWindow(BOOL bForce /*= FALSE*/)
{
	return CWindowImpl<CSuperStaticDivide, CStatic>::UnsubclassWindow(bForce);
}
//--------------------------------------------------------------
//|
//|버튼 Create 함수 
//|
//---------------------------------------------------------------
int CSuperStaticDivide::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	//프리트랜스 메시지
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	return 0;
}
//--------------------------------------------------------------
//|
//|배경 그려주는 함수(투명)
//|
//---------------------------------------------------------------
BOOL CSuperStaticDivide::OnEraseBkgnd(CDCHandle dc)
{
// 	if(staticimage.size()!=0)
// 	{
// 		// create memory DC
// 		dc.SetBkColor(RGB(255,0,0));
// 		CDC * pMemDC = new CDC;
// 		pMemDC -> CreateCompatibleDC(dc.m_hDC);
// 		CBitmapHandle pOldBitmap;
// 
// 		SIZE bmSize;
// 		staticimage[mgnum].GetSize(bmSize);
// 		pOldBitmap = pMemDC -> SelectBitmap(staticimage[mgnum]);
// 		dc.BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
// 		pMemDC -> SelectBitmap(pOldBitmap);
// 		delete pMemDC;
// 	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|Create 했으면 Desroy 아니면 이상 발생(종료시)
//|
//---------------------------------------------------------------
LRESULT CSuperStaticDivide::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	//버튼 미리 만들어 둔 이미지 삭제
	StaticClear();
	return 0;
}
//--------------------------------------------------------------
//|
//|버튼에 쓰이는 이미지 삭제
//|
//---------------------------------------------------------------
void CSuperStaticDivide::StaticClear()
{
	for (int staticImg=0; staticImg<(int)staticimage.size(); staticImg++)
	{
		DeleteObject(staticimage[staticImg]);
	}
	staticimage.clear();
	if(m_hRgn)
	{
		m_hRgn.DeleteObject();
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CSuperStaticDivide::DivideHbitmap(CBitmapHandle hbit)
{
	SIZE bmSize;
	if(hbit.GetSize(bmSize))
	{
		width=bmSize.cx;
		Height=bmSize.cy;
		BITMAPINFOHEADER Header32Bit;
		::memset(&Header32Bit, 0, sizeof(Header32Bit));
		Header32Bit.biSize   = sizeof(BITMAPINFOHEADER);
		Header32Bit.biWidth   = width;
		Header32Bit.biHeight  = Height;
		Header32Bit.biPlanes  = 1;
		Header32Bit.biBitCount  = 32;
		Header32Bit.biCompression = BI_RGB;

		HDC hdc = GetDC();
		HDC hMemDC = ::CreateCompatibleDC(hdc);
		HDC hBmpDC = ::CreateCompatibleDC(hMemDC);
		CBitmapHandle hOldBmp2 = (HBITMAP)::SelectObject(hBmpDC, hbit);
		void *pBmpBits = NULL;
		CBitmapHandle h32BitBmp;
		if(h32BitBmp.CreateDIBSection(hMemDC,(BITMAPINFO*)&Header32Bit,DIB_RGB_COLORS,&pBmpBits,NULL,0))
		{
			BITMAP bmpInfo32;
			::GetObject(h32BitBmp, sizeof(bmpInfo32), &bmpInfo32);
			if(bmpInfo32.bmWidthBytes % 4 > 0)
				bmpInfo32.bmWidthBytes += (4 - (bmpInfo32.bmWidthBytes % 4));
			CBitmapHandle hOldBmp = (HBITMAP)::SelectObject(hMemDC, h32BitBmp);
			::StretchBlt(hMemDC, 0, 0, bmpInfo32.bmWidth, bmpInfo32.bmHeight,hBmpDC, 0, 0, width,Height, SRCCOPY);
			::SelectObject(hMemDC, hOldBmp);
			staticimage.push_back(h32BitBmp);
		}
		::SelectObject(hBmpDC, hOldBmp2);
		::DeleteDC(hBmpDC);
		::DeleteDC(hMemDC);
		::DeleteDC(hdc);
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CSuperStaticDivide::DivideHbitmap(CString strbit)
{
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad((strbit).GetBuffer(0));
	CBitmap hbit = pBitmap.GetWinBitmap();
	SIZE bmSize;
	if(hbit.GetSize(bmSize))
	{
		width=bmSize.cx;
		Height=bmSize.cy;
		BITMAPINFOHEADER Header32Bit;
		::memset(&Header32Bit, 0, sizeof(Header32Bit));
		Header32Bit.biSize   = sizeof(BITMAPINFOHEADER);
		Header32Bit.biWidth   = width;
		Header32Bit.biHeight  = Height;
		Header32Bit.biPlanes  = 1;
		Header32Bit.biBitCount  = 32;
		Header32Bit.biCompression = BI_RGB;

		HDC hdc = GetDC();
		HDC hMemDC = ::CreateCompatibleDC(hdc);
		HDC hBmpDC = ::CreateCompatibleDC(hMemDC);
		CBitmapHandle hOldBmp2 = (HBITMAP)::SelectObject(hBmpDC, hbit);
		void *pBmpBits = NULL;
		CBitmapHandle h32BitBmp;
		if(h32BitBmp.CreateDIBSection(hMemDC,(BITMAPINFO*)&Header32Bit,DIB_RGB_COLORS,&pBmpBits,NULL,0))
		{
			BITMAP bmpInfo32;
			::GetObject(h32BitBmp, sizeof(bmpInfo32), &bmpInfo32);
			if(bmpInfo32.bmWidthBytes % 4 > 0)
				bmpInfo32.bmWidthBytes += (4 - (bmpInfo32.bmWidthBytes % 4));
			CBitmapHandle hOldBmp = (HBITMAP)::SelectObject(hMemDC, h32BitBmp);
			::StretchBlt(hMemDC, 0, 0, bmpInfo32.bmWidth, bmpInfo32.bmHeight,hBmpDC, 0, 0, width,Height, SRCCOPY);
			::SelectObject(hMemDC, hOldBmp);
			staticimage.push_back(h32BitBmp);
		}
		::SelectObject(hBmpDC, hOldBmp2);
		::DeleteDC(hBmpDC);
		::DeleteDC(hMemDC);
		::DeleteDC(hdc);
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CSuperStaticDivide::RgnDivideHbitmap(CBitmapHandle hbit)
{
	SIZE bmSize;
	if(hbit.GetSize(bmSize))
	{
		width=bmSize.cx;
		Height=bmSize.cy;
		BITMAPINFOHEADER Header32Bit;
		::memset(&Header32Bit, 0, sizeof(Header32Bit));
		Header32Bit.biSize   = sizeof(BITMAPINFOHEADER);
		Header32Bit.biWidth   = width;
		Header32Bit.biHeight  = Height;
		Header32Bit.biPlanes  = 1;
		Header32Bit.biBitCount  = 32;
		Header32Bit.biCompression = BI_RGB;

		HDC hdc = GetDC();
		HDC hMemDC = ::CreateCompatibleDC(hdc);
		HDC hBmpDC = ::CreateCompatibleDC(hMemDC);
		CBitmapHandle hOldBmp2 = (HBITMAP)::SelectObject(hBmpDC, hbit);
		void *pBmpBits = NULL;
		CBitmapHandle h32BitBmp;
		if(h32BitBmp.CreateDIBSection(hMemDC,(BITMAPINFO*)&Header32Bit,DIB_RGB_COLORS,&pBmpBits,NULL,0))
		{
			BITMAP bmpInfo32;
			::GetObject(h32BitBmp, sizeof(bmpInfo32), &bmpInfo32);
			if(bmpInfo32.bmWidthBytes % 4 > 0)
				bmpInfo32.bmWidthBytes += (4 - (bmpInfo32.bmWidthBytes % 4));
			CBitmapHandle hOldBmp = (HBITMAP)::SelectObject(hMemDC, h32BitBmp);

			//최종 이미지 만들기
			::StretchBlt(hMemDC, 0, 0, bmpInfo32.bmWidth, bmpInfo32.bmHeight,hBmpDC, 0, 0, width,Height, SRCCOPY);
			::SelectObject(hMemDC, hOldBmp);
			staticimage.push_back(h32BitBmp);
		}
		::SelectObject(hBmpDC, hOldBmp2);
		::DeleteDC(hBmpDC);
		::DeleteDC(hMemDC);
		::DeleteDC(hdc);
		return TRUE;
	}
	return FALSE;
}
//
void CSuperStaticDivide::SetChangeXPos(HDWP _hdwp, int posof)
{
	xpos-=width;
	if(xpos<0)
	{
		xpos=width*posof;
	}
	//MoveWindow(xpos,ypos, width, Height,TRUE);
	DeferWindowPos(_hdwp, HWND_TOP,xpos,ypos, width, Height,SWP_NOSIZE);
}
//
BOOL CSuperStaticDivide::MoveXAnimation(HDWP _hdwp, int& xmove)
{
	BOOL b=FALSE;
	if(xmove>width)
	{
		xmove=width;
		b = TRUE;
	}
	//MoveWindow(xpos-xmove,ypos, width, Height,TRUE);
	DeferWindowPos(_hdwp, HWND_TOP,xpos-xmove,ypos, width, Height,SWP_NOSIZE);
	return b;
}
//
void CSuperStaticDivide::SetChangeYPos(HDWP _hdwp, int posof)
{
	ypos-=Height;
	if(ypos<0)
	{
		ypos=Height*posof;
	}
	DeferWindowPos(_hdwp, HWND_TOP,xpos,ypos, width, Height,SWP_NOSIZE);
	//MoveWindow(xpos,ypos, width, Height,TRUE);
}
//
BOOL CSuperStaticDivide::MoveYAnimation(HDWP _hdwp, int& ymove)
{
	BOOL b=FALSE;
	if(ymove>Height)
	{
		ymove=Height;
		b = TRUE;
	}
	//MoveWindow(xpos, ypos-ymove, width, Height,TRUE);
	DeferWindowPos(_hdwp, HWND_TOP,xpos, ypos-ymove, width, Height,SWP_NOSIZE);
	return b;
}
CSize CSuperStaticDivide::GetImageSize()
{
	return CSize(width, Height);
}
#ifdef WINCE
//--------------------------------------------------------------
//|
//|CE 이미지 로드(리소스에서 이미지 로드, png 파일)
//|
//---------------------------------------------------------------
BOOL CSuperStaticDivide::MakeResource(HMODULE hMod, UINT resId, LPCWSTR type)
{
	BOOL b = FALSE;
	HRSRC hResInfo = FindResource(hMod, MAKEINTRESOURCE(resId), type);
	if(hResInfo != NULL)
	{        
		DWORD dwImageSize = SizeofResource(hMod, hResInfo);
		HGLOBAL hResData = LoadResource(hMod, hResInfo);
		LPVOID data = LockResource(hResData);

		IImagingFactory *pImgFactory = NULL;
		IImage *pImage = NULL;
		ImageInfo imageInfo;
		//CoInitializeEx(NULL, COINIT_MULTITHREADED);

		if(SUCCEEDED(CoCreateInstance(CLSID_ImagingFactory, 
			NULL, 
			CLSCTX_INPROC_SERVER, 
			IID_IImagingFactory, 
			(void **)&pImgFactory)))
		{
			pImgFactory->CreateImageFromBuffer(data, 
				(UINT)dwImageSize, 
				BufferDisposalFlagNone, 
				&pImage);
			pImage->GetImageInfo(&imageInfo);

			LONG width=imageInfo.Width;///BUT_MAXNUM;
			LONG Height=imageInfo.Height;
			BITMAPINFOHEADER Header32Bit;
			::memset(&Header32Bit, 0, sizeof(Header32Bit));
			Header32Bit.biSize   = sizeof(BITMAPINFOHEADER);
			Header32Bit.biWidth   = width;
			Header32Bit.biHeight  = Height;
			Header32Bit.biPlanes  = 1;
			Header32Bit.biBitCount  = 32;
			Header32Bit.biCompression = BI_RGB;

			HDC hdc = GetDC();
			HDC hMemDC = ::CreateCompatibleDC(hdc);

			void *pBmpBits = NULL;
			CBitmap h32BitBmp;
			if(h32BitBmp.CreateDIBSection(hMemDC,(BITMAPINFO*)&Header32Bit,DIB_RGB_COLORS,&pBmpBits,NULL,0))
			{
				BITMAP bmpInfo32;
				::GetObject(h32BitBmp, sizeof(bmpInfo32), &bmpInfo32);
				if(bmpInfo32.bmWidthBytes % 4 > 0)
					bmpInfo32.bmWidthBytes += (4 - (bmpInfo32.bmWidthBytes % 4));
				CBitmapHandle hOldBmp = (HBITMAP)::SelectObject(hMemDC, h32BitBmp);
				RECT dstRect;
				SetRect(&dstRect,0, 0, bmpInfo32.bmWidth, bmpInfo32.bmHeight);
				pImage->Draw(hMemDC, &dstRect, NULL); //화면에 바로 그려주는 부분. 속도 개선을 위해 메모리에 그려주고 그것을
				::SelectObject(hMemDC, hOldBmp);
				staticimage.push_back(h32BitBmp);
				b = TRUE;
			}
			::DeleteDC(hMemDC);
			::DeleteDC(hdc);
			pImage->Release();
			pImgFactory->Release();
		}
		//CoUninitialize();
	}
	return b;
}
#endif //WINCE
void CSuperStaticDivide::OnGetMinMaxInfo(LPMINMAXINFO lpMMI)
{
// 	CRect rc; 
// 	GetWindowRect( rc ); 
// 
// 	lpMMI->ptMaxSize.x = rc.right - rc.left; 
// 	lpMMI->ptMaxSize.y = rc.bottom - rc.top; 
// 	lpMMI->ptMaxTrackSize.x = rc.right - rc.left; 
// 	lpMMI->ptMaxTrackSize.y = rc.bottom - rc.top; 
// 	lpMMI->ptMinTrackSize.x = rc.right - rc.left; 
// 	lpMMI->ptMinTrackSize.y = rc.bottom - rc.top; 
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CSuperStaticDivide::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	//LPARAM lparam = MAKEWPARAM(point.x, point.y);
	//GetParent().SendMessage(WM_MOUSEMOVE, nFlags, lparam);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CSuperStaticDivide::OnLButtonDown(UINT nFlags, CPoint point)
{
	UINT uid = 0;
	if(eventpos.GetId(0, CRect(point, CSize(0,0)) ,uid))
	{
		WPARAM wparam = MAKEWPARAM(uid,BN_CLICKED);
		GetParent().PostMessage(WM_COMMAND, wparam);
	}
}
//--------------------------------------------------------------
//|
//|//아이템 삭제
//|
//---------------------------------------------------------------
void CSuperStaticDivide::StaticDeleteItem()
{

}