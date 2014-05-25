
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
CSuperStaticPushSelect::CSuperStaticPushSelect(void):
mgnum(0),
bNeedImage(TRUE),
baniTime(FALSE),
MAXAniTime(STATICANIMATION_ANITIME),
dwMmove(0)
,bMMove(FALSE)
,bPushCheck(FALSE)
{
	staticimage.clear();
	staticrgn.clear();
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CSuperStaticPushSelect::~CSuperStaticPushSelect(void)
{
}
//--------------------------------------------------------------
//|
//|서브 클래싱 함수
//|
//---------------------------------------------------------------
BOOL CSuperStaticPushSelect::SubclassWindow(HWND hWnd)
{
	ATLASSERT(::IsWindow(hWnd));
	BOOL bRet = CWindowImpl<CSuperStaticPushSelect, CStatic>::SubclassWindow(hWnd);
	return bRet;
}
//--------------------------------------------------------------
//|
//|초기화 함수
//|
//---------------------------------------------------------------
void CSuperStaticPushSelect::initSuperStatic(HINSTANCE hResDll, UINT ImageId, CString EventSet,  BOOL _bXCount,  BOOL bOwnerDraw)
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

	vecFileStreamString EventsetInfo;
	//이미지 카운트
	imgcount=0;
	bXCount=_bXCount;
	if(GAFileStream::CreateLineReadFile(EventSet, EventsetInfo))
	{
		vector<CString> Token;
		for (int i = 0; i < (int) EventsetInfo.size(); i++)
		{
			Token.clear();
			CTypeChangHelp::Tokenize(EventsetInfo[i].GetBuffer(0), Token);
			if(Token[0].Compare(_T("id"))==0)
			{
				UINT _storagekey=0;
				UINT _id=0;
				UINT _left=0;
				UINT _top=0;
				UINT _right=0;
				UINT _bottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], _id);
				CTypeChangHelp::stringtoUINT(Token[3], _left);
				CTypeChangHelp::stringtoUINT(Token[4], _top);
				CTypeChangHelp::stringtoUINT(Token[5], _right);
				CTypeChangHelp::stringtoUINT(Token[6], _bottom);
				eventpos.AddData(_storagekey, _id, CRect(_left, _top, _right, _bottom));

			}
			else if(Token[0].Compare(_T("push"))==0)
			{
				UINT _storagekey=0;
				UINT _id=0;
				UINT _left=0;
				UINT _top=0;
				UINT _right=0;
				UINT _bottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], _id);
				CTypeChangHelp::stringtoUINT(Token[3], _left);
				CTypeChangHelp::stringtoUINT(Token[4], _top);
				CTypeChangHelp::stringtoUINT(Token[5], _right);
				CTypeChangHelp::stringtoUINT(Token[6], _bottom);
				pushpos.AddData(_storagekey, _id, CRect(_left, _top, _right, _bottom));

			}
			else if(Token[0].Compare(_T("tm"))==0)
			{
				UINT _AniTime=0;
				CTypeChangHelp::stringtoUINT(Token[1], _AniTime);
				if(_AniTime)
				{
					MAXAniTime = _AniTime;
				}
			}
			else if(Token[0].Compare(_T("size"))==0)
			{
				CTypeChangHelp::stringtoUINT(Token[1], imgcount);
				eventpos.initRectId(imgcount);
			}
			else if(Token[0].Compare(_T("pushsize"))==0)
			{
				UINT pushcount;
				CTypeChangHelp::stringtoUINT(Token[1], pushcount);
				pushpos.initRectId(pushcount);
				if(Token.size()>=2)
				{
					UINT pushcheck;
					CTypeChangHelp::stringtoUINT(Token[2], pushcheck);
					bPushCheck = pushcheck;
				}
			}
			else if(Token[0].Compare(_T("tagimage"))==0)
			{
				UINT _id=0;
				UINT _left=0;
				UINT _top=0;

				CTypeChangHelp::stringtoUINT(Token[1], _id);
				CTypeChangHelp::stringtoUINT(Token[2], _left);
				CTypeChangHelp::stringtoUINT(Token[3], _top);
				tagSelect.AddData(_id, CPoint(_left, _top), Token[4], Token[5]);

			}
		}
	}

	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(ImageId,"PNG", hResDll);
	CBitmap bit = pBitmap.GetWinBitmap();
	if(DivideHbitmap(HBITMAP(bit), imgcount, _bXCount))
	{
		SIZE bmSize;
		staticimage[1].GetSize(bmSize);
		SetWindowPos(NULL, 0,0, bmSize.cx,bmSize.cy,SWP_NOMOVE|SWP_NOOWNERZORDER);
		if(bOwnerDraw)
		{
			ModifyStyle (0x0FL, SS_OWNERDRAW , SWP_FRAMECHANGED);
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
void CSuperStaticPushSelect::initSuperStatic(UINT ImageId, CString EventSet,  BOOL _bXCount,  BOOL bOwnerDraw)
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

	vecFileStreamString EventsetInfo;
	//이미지 카운트
	imgcount=0;
	bXCount=_bXCount;
	if(GAFileStream::CreateLineReadFile(EventSet, EventsetInfo))
	{
		vector<CString> Token;
		for (int i = 0; i < (int) EventsetInfo.size(); i++)
		{
			Token.clear();
			CTypeChangHelp::Tokenize(EventsetInfo[i].GetBuffer(0), Token);
			if(Token[0].Compare(_T("id"))==0)
			{
				UINT _storagekey=0;
				UINT _id=0;
				UINT _left=0;
				UINT _top=0;
				UINT _right=0;
				UINT _bottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], _id);
				CTypeChangHelp::stringtoUINT(Token[3], _left);
				CTypeChangHelp::stringtoUINT(Token[4], _top);
				CTypeChangHelp::stringtoUINT(Token[5], _right);
				CTypeChangHelp::stringtoUINT(Token[6], _bottom);
				eventpos.AddData(_storagekey, _id, CRect(_left, _top, _right, _bottom));

			}
			else if(Token[0].Compare(_T("push"))==0)
			{
				UINT _storagekey=0;
				UINT _id=0;
				UINT _left=0;
				UINT _top=0;
				UINT _right=0;
				UINT _bottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], _id);
				CTypeChangHelp::stringtoUINT(Token[3], _left);
				CTypeChangHelp::stringtoUINT(Token[4], _top);
				CTypeChangHelp::stringtoUINT(Token[5], _right);
				CTypeChangHelp::stringtoUINT(Token[6], _bottom);
				pushpos.AddData(_storagekey, _id, CRect(_left, _top, _right, _bottom));

			}
			else if(Token[0].Compare(_T("tm"))==0)
			{
				UINT _AniTime=0;
				CTypeChangHelp::stringtoUINT(Token[1], _AniTime);
				if(_AniTime)
				{
					MAXAniTime = _AniTime;
				}
			}
			else if(Token[0].Compare(_T("size"))==0)
			{
				CTypeChangHelp::stringtoUINT(Token[1], imgcount);
				eventpos.initRectId(imgcount);
			}
			else if(Token[0].Compare(_T("pushsize"))==0)
			{
				UINT pushcount;
				CTypeChangHelp::stringtoUINT(Token[1], pushcount);
				pushpos.initRectId(pushcount);
				if(Token.size()>=2)
				{
					UINT pushcheck;
					CTypeChangHelp::stringtoUINT(Token[2], pushcheck);
					bPushCheck = pushcheck;
				}
			}
		}
	}

	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(ImageId,"PNG");
	CBitmap bit = pBitmap.GetWinBitmap();
	if(DivideHbitmap(HBITMAP(bit), imgcount, _bXCount))
	{
		SIZE bmSize;
		staticimage[0].GetSize(bmSize);
		SetWindowPos(NULL, 0,0, bmSize.cx,bmSize.cy,SWP_NOMOVE|SWP_NOOWNERZORDER);
		if(bOwnerDraw)
		{
			ModifyStyle (0x0FL, SS_OWNERDRAW , SWP_FRAMECHANGED);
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
void CSuperStaticPushSelect::initSuperStatic(CString strbit, CString EventSet,  BOOL _bXCount,  BOOL bOwnerDraw)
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

	vecFileStreamString EventsetInfo;
	//이미지 카운트
	imgcount=0;
	bXCount=_bXCount;
	m_strbit = strbit;
	if(GAFileStream::CreateLineReadFile(EventSet, EventsetInfo))
	{
		vector<CString> Token;
		int phpos = EventSet.ReverseFind(_T('\\'));
		CString MyPath = EventSet.Left(phpos+1);
		for (int i = 0; i < (int) EventsetInfo.size(); i++)
		{
			Token.clear();
			CTypeChangHelp::Tokenize(EventsetInfo[i].GetBuffer(0), Token);
			if(Token[0].Compare(_T("id"))==0)
			{
				UINT _storagekey=0;
				UINT _id=0;
				UINT _left=0;
				UINT _top=0;
				UINT _right=0;
				UINT _bottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], _id);
				CTypeChangHelp::stringtoUINT(Token[3], _left);
				CTypeChangHelp::stringtoUINT(Token[4], _top);
				CTypeChangHelp::stringtoUINT(Token[5], _right);
				CTypeChangHelp::stringtoUINT(Token[6], _bottom);
				eventpos.AddData(_storagekey, _id, CRect(_left, _top, _right, _bottom));

			}
			else if(Token[0].Compare(_T("push"))==0)
			{
				UINT _storagekey=0;
				UINT _id=0;
				UINT _left=0;
				UINT _top=0;
				UINT _right=0;
				UINT _bottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], _id);
				CTypeChangHelp::stringtoUINT(Token[3], _left);
				CTypeChangHelp::stringtoUINT(Token[4], _top);
				CTypeChangHelp::stringtoUINT(Token[5], _right);
				CTypeChangHelp::stringtoUINT(Token[6], _bottom);
				pushpos.AddData(_storagekey, _id, CRect(_left, _top, _right, _bottom));

			}
			else if(Token[0].Compare(_T("tm"))==0)
			{
				UINT _AniTime=0;
				CTypeChangHelp::stringtoUINT(Token[1], _AniTime);
				if(_AniTime)
				{
					MAXAniTime = _AniTime;
				}
			}
			else if(Token[0].Compare(_T("size"))==0)
			{
				CTypeChangHelp::stringtoUINT(Token[1], imgcount);
				eventpos.initRectId(imgcount);
			}
			else if(Token[0].Compare(_T("pushsize"))==0)
			{
				UINT pushcount;
				CTypeChangHelp::stringtoUINT(Token[1], pushcount);
				pushpos.initRectId(pushcount);
				if(Token.size()>=2)
				{
					UINT pushcheck;
					CTypeChangHelp::stringtoUINT(Token[2], pushcheck);
					bPushCheck = pushcheck;
				}
			}
			else if(Token[0].Compare(_T("tagimage"))==0)
			{
				UINT _id=0;
				UINT _left=0;
				UINT _top=0;

				CTypeChangHelp::stringtoUINT(Token[1], _id);
				CTypeChangHelp::stringtoUINT(Token[2], _left);
				CTypeChangHelp::stringtoUINT(Token[3], _top);
				tagSelect.AddData(_id, CPoint(_left, _top), MyPath + Token[4], MyPath + Token[5]);

			}
		}
	}
	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad((strbit).GetBuffer(0));
	CBitmap hbit = pBitmap.GetWinBitmap();
	if(DivideHbitmap(HBITMAP(hbit), imgcount, _bXCount))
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
void CSuperStaticPushSelect::initSuperStatic(UINT ImageId, LPCWSTR type, BOOL _bXCount, BOOL bOwnerDraw)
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
			ModifyStyle (0x0FL, SS_OWNERDRAW , SWP_FRAMECHANGED);
		}
		//자신의 위치 저장
		CRect rc;
		GetWindowRect(&rc);
		xpos = rc.left;
		ypos = rc.top;
	}
}
#endif //WINCE
//--------------------------------------------------------------
//|
//|초기화 함수
//|
//---------------------------------------------------------------
void CSuperStaticPushSelect::initSuperStatic(CBitmapHandle bit, CString EventSet,  BOOL _bXCount,  BOOL bOwnerDraw)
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

	vecFileStreamString EventsetInfo;
	//이미지 카운트
	imgcount=0;
	bXCount=_bXCount;
	if(GAFileStream::CreateLineReadFile(EventSet, EventsetInfo))
	{
		vector<CString> Token;
		for (int i = 0; i < (int) EventsetInfo.size(); i++)
		{
			Token.clear();
			CTypeChangHelp::Tokenize(EventsetInfo[i].GetBuffer(0), Token);
			if(Token[0].Compare(_T("id"))==0)
			{
				UINT _storagekey=0;
				UINT _id=0;
				UINT _left=0;
				UINT _top=0;
				UINT _right=0;
				UINT _bottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], _id);
				CTypeChangHelp::stringtoUINT(Token[3], _left);
				CTypeChangHelp::stringtoUINT(Token[4], _top);
				CTypeChangHelp::stringtoUINT(Token[5], _right);
				CTypeChangHelp::stringtoUINT(Token[6], _bottom);
				eventpos.AddData(_storagekey, _id, CRect(_left, _top, _right, _bottom));

			}
			else if(Token[0].Compare(_T("push"))==0)
			{
				UINT _storagekey=0;
				UINT _id=0;
				UINT _left=0;
				UINT _top=0;
				UINT _right=0;
				UINT _bottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], _id);
				CTypeChangHelp::stringtoUINT(Token[3], _left);
				CTypeChangHelp::stringtoUINT(Token[4], _top);
				CTypeChangHelp::stringtoUINT(Token[5], _right);
				CTypeChangHelp::stringtoUINT(Token[6], _bottom);
				pushpos.AddData(_storagekey, _id, CRect(_left, _top, _right, _bottom));

			}
			else if(Token[0].Compare(_T("tm"))==0)
			{
				UINT _AniTime=0;
				CTypeChangHelp::stringtoUINT(Token[1], _AniTime);
				if(_AniTime)
				{
					MAXAniTime = _AniTime;
				}
			}
			else if(Token[0].Compare(_T("size"))==0)
			{
				CTypeChangHelp::stringtoUINT(Token[1], imgcount);
				eventpos.initRectId(imgcount);
			}
			else if(Token[0].Compare(_T("pushsize"))==0)
			{
				UINT pushcount;
				CTypeChangHelp::stringtoUINT(Token[1], pushcount);
				pushpos.initRectId(pushcount);
				if(Token.size()>=2)
				{
					UINT pushcheck;
					CTypeChangHelp::stringtoUINT(Token[2], pushcheck);
					bPushCheck = pushcheck;
				}
			}
		}
	}

	if(DivideHbitmap(bit, imgcount, _bXCount))
	{
		SIZE bmSize;
		staticimage[0].GetSize(bmSize);
		SetWindowPos(NULL, 0,0, bmSize.cx,bmSize.cy,SWP_NOMOVE|SWP_NOOWNERZORDER);
		if(bOwnerDraw)
		{
			ModifyStyle (0x0FL, SS_OWNERDRAW , SWP_FRAMECHANGED);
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
void CSuperStaticPushSelect::initRgnSuperStatic(UINT ImageId, UINT MaskId, CString EventSet,  BOOL _bXCount,  BOOL bOwnerDraw)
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

	vecFileStreamString EventsetInfo;
	//이미지 카운트
	imgcount=0;
	bXCount=_bXCount;
	if(GAFileStream::CreateLineReadFile(EventSet, EventsetInfo))
	{
		vector<CString> Token;
		for (int i = 0; i < (int) EventsetInfo.size(); i++)
		{
			Token.clear();
			CTypeChangHelp::Tokenize(EventsetInfo[i].GetBuffer(0), Token);
			if(Token[0].Compare(_T("id"))==0)
			{
				UINT _storagekey=0;
				UINT _id=0;
				UINT _left=0;
				UINT _top=0;
				UINT _right=0;
				UINT _bottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], _id);
				CTypeChangHelp::stringtoUINT(Token[3], _left);
				CTypeChangHelp::stringtoUINT(Token[4], _top);
				CTypeChangHelp::stringtoUINT(Token[5], _right);
				CTypeChangHelp::stringtoUINT(Token[6], _bottom);
				eventpos.AddData(_storagekey, _id, CRect(_left, _top, _right, _bottom));

			}
			else if(Token[0].Compare(_T("push"))==0)
			{
				UINT _storagekey=0;
				UINT _id=0;
				UINT _left=0;
				UINT _top=0;
				UINT _right=0;
				UINT _bottom=0;
				CTypeChangHelp::stringtoUINT(Token[1], _storagekey);
				CTypeChangHelp::stringtoUINT(Token[2], _id);
				CTypeChangHelp::stringtoUINT(Token[3], _left);
				CTypeChangHelp::stringtoUINT(Token[4], _top);
				CTypeChangHelp::stringtoUINT(Token[5], _right);
				CTypeChangHelp::stringtoUINT(Token[6], _bottom);
				pushpos.AddData(_storagekey, _id, CRect(_left, _top, _right, _bottom));

			}
			else if(Token[0].Compare(_T("tm"))==0)
			{
				UINT _AniTime=0;
				CTypeChangHelp::stringtoUINT(Token[1], _AniTime);
				if(_AniTime)
				{
					MAXAniTime = _AniTime;
				}
			}
			else if(Token[0].Compare(_T("size"))==0)
			{
				CTypeChangHelp::stringtoUINT(Token[1], imgcount);
				eventpos.initRectId(imgcount);
			}
			else if(Token[0].Compare(_T("pushsize"))==0)
			{
				UINT pushcount;
				CTypeChangHelp::stringtoUINT(Token[1], pushcount);
				pushpos.initRectId(pushcount);
				if(Token.size()>=2)
				{
					UINT pushcheck;
					CTypeChangHelp::stringtoUINT(Token[2], pushcheck);
					bPushCheck = pushcheck;
				}
			}
		}
	}

	//Rgn
	_GARgn::ImageLoadRgn(_Module.GetResourceInstance(),MaskId ,"PNG",m_hRgn);
	CGdiPlusBitmapResource pBitmap;
	pBitmap.Load(ImageId,"PNG");
	CBitmapHandle bit = pBitmap.GetWinBitmap();
	if(bit && RgnDivideHbitmap(bit, imgcount, _bXCount))
	{
		SIZE bmSize;
		staticimage[0].GetSize(bmSize);
		SetWindowPos(NULL, 0,0, bmSize.cx,bmSize.cy,SWP_NOMOVE|SWP_NOOWNERZORDER);
		if(bOwnerDraw)
		{
			ModifyStyle (0x0FL, SS_OWNERDRAW , SWP_FRAMECHANGED);
		}
		//자신의 위치 저장
		CRect rc;
		GetWindowRect(&rc);
		xpos = rc.left;
		ypos = rc.top;
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CSuperStaticPushSelect::SetAnimation()
{
	BOOL b=FALSE;
	if(baniTime)
	{
		if(++mgnum%MAXAniTime==0)
		{
			b=TRUE;
			if(mgnum>(int)staticimage.size()-1)
				mgnum=0;
		}

		InvalidateRect(NULL);
		//InvalidateRect를 강제로 바로 실행 하기 위해존제..
		UpdateWindow();
		if(b)
		{
			baniTime = 0; bMMove=FALSE;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|마우스 클릭 이미지 넘버 넘긴다
//|
//---------------------------------------------------------------
UINT CSuperStaticPushSelect::GetImageID()
{
	UINT uid = 	GetDlgCtrlID();
	uid +=  mgnum/MAXAniTime;
	return uid;
}
//--------------------------------------------------------------
//|
//|오너 드로우 함수
//|
//---------------------------------------------------------------
void CSuperStaticPushSelect::DrawItem(LPDRAWITEMSTRUCT lpdis)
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
void CSuperStaticPushSelect::DrawStatic(CDC * pDC, UINT state)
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
void CSuperStaticPushSelect::SetSuperStaticFont(LOGFONT* _fontinfo,COLORREF* _fontcolor)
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
void CSuperStaticPushSelect::DrawWhiteText(CDC* pDC, SIZE bmSize)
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
BOOL CSuperStaticPushSelect::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|서브 클래싱 해제
//|
//---------------------------------------------------------------
HWND CSuperStaticPushSelect::UnsubclassWindow(BOOL bForce /*= FALSE*/)
{
	return CWindowImpl<CSuperStaticPushSelect, CStatic>::UnsubclassWindow(bForce);
}
//--------------------------------------------------------------
//|
//|버튼 Create 함수 
//|
//---------------------------------------------------------------
int CSuperStaticPushSelect::OnCreate(LPCREATESTRUCT lpCreateStruct) 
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
BOOL CSuperStaticPushSelect::OnEraseBkgnd(CDCHandle dc)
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
// 	CRect rc;
// 	GetClientRect(&rc);
// 	dc.FillSolidRect(rc, RGB(0, 0, 0));
	return TRUE;
}
//--------------------------------------------------------------
//|
//|Create 했으면 Desroy 아니면 이상 발생(종료시)
//|
//---------------------------------------------------------------
LRESULT CSuperStaticPushSelect::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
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
void CSuperStaticPushSelect::StaticClear()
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
	for (int staticRgn=0; staticRgn<(int)staticrgn.size(); staticRgn++)
	{
		DeleteObject(staticrgn[staticRgn]);
	}
	staticrgn.clear();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL bTest = TRUE;
BOOL CSuperStaticPushSelect::DivideHbitmap(CBitmapHandle hbit, UINT imgcount, BOOL _bXCount)
{
	SIZE bmSize;
	if(hbit.GetSize(bmSize))
	{
		float divideWidth;
		float divideHeigth;
		if(_bXCount)
		{
			width=bmSize.cx/(float)imgcount;
			Height=(float)bmSize.cy;
			divideWidth = width/MAXAniTime;
			divideHeigth=Height;
		}
		else
		{
			width=(float)bmSize.cx;
			Height=bmSize.cy/(float)imgcount;
			divideWidth = width;
			divideHeigth=Height/MAXAniTime;
		}
		BITMAPINFOHEADER Header32Bit;
		::memset(&Header32Bit, 0, sizeof(Header32Bit));
		Header32Bit.biSize   = sizeof(BITMAPINFOHEADER);
		Header32Bit.biWidth   =(int) width;
		Header32Bit.biHeight  =(int) Height;
		Header32Bit.biPlanes  = 1;
		Header32Bit.biBitCount  = 32;
		Header32Bit.biCompression = BI_RGB;

		HDC hdc = GetDC();
		HDC hMemDC = ::CreateCompatibleDC(hdc);
		HDC hBmpDC = ::CreateCompatibleDC(hMemDC);
		CBitmapHandle hOldBmp2 = (HBITMAP)::SelectObject(hBmpDC, hbit);

		if(tagSelect.IsEmpty()!=TRUE)
		{
			tagSelect.DrawTagSelectItem(hBmpDC);
		}
		
		for(int _imgcount = 0; _imgcount< (int)imgcount; _imgcount++)
		{
			for(int divide = 0; divide<(int)MAXAniTime; divide++)
			{
				void *pBmpBits = NULL;
				CBitmapHandle h32BitBmp;
				if(h32BitBmp.CreateDIBSection(hMemDC,(BITMAPINFO*)&Header32Bit,DIB_RGB_COLORS,&pBmpBits,NULL,0))
				{
					BITMAP bmpInfo32;
					::GetObject(h32BitBmp, sizeof(bmpInfo32), &bmpInfo32);
					if(bmpInfo32.bmWidthBytes % 4 > 0)
						bmpInfo32.bmWidthBytes += (4 - (bmpInfo32.bmWidthBytes % 4));
					CBitmapHandle hOldBmp = (HBITMAP)::SelectObject(hMemDC, h32BitBmp);
					//최종 이미지
					if(_bXCount)
					{
						//이미지 크기가 변환되는 값
						float staWidth = width-(divideWidth*divide);
						//앞 이미지 복사 위치
						float fstaimagepos = (_imgcount*width)+(width-staWidth);
						//뒤 이미지 복사 위치
						float rstaimagepos = (((_imgcount+1)%imgcount)*Height);
						::StretchBlt(hMemDC, 0, 0, (int) staWidth,(int)  Height,hBmpDC, (int) fstaimagepos, 0, (int) staWidth, (int) Height, SRCCOPY);
						::StretchBlt(hMemDC, (int) staWidth, 0, (int) (width-staWidth),(int) Height,hBmpDC, (int) rstaimagepos, 0, (int)(width-staWidth),(int)Height, SRCCOPY);		
					}
					else
					{
						//이미지 크기 - STATICANIMATION_MAXNUM로 나눈 이미지 크기 * divide
						float staHeight = Height-(divideHeigth*divide);
						//앞 이미지 복사 위치
						float fstaimagepos = (_imgcount*Height)+(Height-staHeight);
						//뒤 이미지 복사 위치
						float rstaimagepos = (((_imgcount+1)%imgcount)*Height);
						::StretchBlt(hMemDC, 0, 0, (int) width,(int)  staHeight,hBmpDC, 0, (int) fstaimagepos, (int) width, (int) staHeight, SRCCOPY);
						::StretchBlt(hMemDC, 0, (int) staHeight, (int) width,(int) (Height-staHeight),hBmpDC, 0, (int) rstaimagepos, (int) width,(int)(Height-staHeight), SRCCOPY);					
					}	
					::SelectObject(hMemDC, hOldBmp);
					staticimage.push_back(h32BitBmp);
				}
			}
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
// BOOL CSuperStaticPushSelect::DivideHbitmap(CString strbit, UINT imgcount, BOOL _bXCount)
// {
// 	CGdiPlusBitmapResource pBitmap;
// 	pBitmap.FileLoad((strbit).GetBuffer(0));
// 	CBitmap hbit = pBitmap.GetWinBitmap();
// 	SIZE bmSize;
// 	if(hbit.GetSize(bmSize))
// 	{
// 		float divideWidth;
// 		float divideHeigth;
// 		if(_bXCount)
// 		{
// 			width=bmSize.cx/(float)imgcount;
// 			Height=(float)bmSize.cy;
// 			divideWidth = width/MAXAniTime;
// 			divideHeigth=Height;
// 		}
// 		else
// 		{
// 			width=(float)bmSize.cx;
// 			Height=bmSize.cy/(float)imgcount;
// 			divideWidth = width;
// 			divideHeigth=Height/MAXAniTime;
// 		}
// 		BITMAPINFOHEADER Header32Bit;
// 		::memset(&Header32Bit, 0, sizeof(Header32Bit));
// 		Header32Bit.biSize   = sizeof(BITMAPINFOHEADER);
// 		Header32Bit.biWidth   =(int) width;
// 		Header32Bit.biHeight  =(int) Height;
// 		Header32Bit.biPlanes  = 1;
// 		Header32Bit.biBitCount  = 32;
// 		Header32Bit.biCompression = BI_RGB;
// 
// 		HDC hdc = GetDC();
// 		HDC hMemDC = ::CreateCompatibleDC(hdc);
// 		HDC hBmpDC = ::CreateCompatibleDC(hMemDC);
// 		CBitmapHandle hOldBmp2 = (HBITMAP)::SelectObject(hBmpDC, hbit);
// 		for(int _imgcount = 0; _imgcount< (int)imgcount; _imgcount++)
// 		{
// 			for(int divide = 0; divide<(int)MAXAniTime; divide++)
// 			{
// 				void *pBmpBits = NULL;
// 				CBitmapHandle h32BitBmp;
// 				if(h32BitBmp.CreateDIBSection(hMemDC,(BITMAPINFO*)&Header32Bit,DIB_RGB_COLORS,&pBmpBits,NULL,0))
// 				{
// 					BITMAP bmpInfo32;
// 					::GetObject(h32BitBmp, sizeof(bmpInfo32), &bmpInfo32);
// 					if(bmpInfo32.bmWidthBytes % 4 > 0)
// 						bmpInfo32.bmWidthBytes += (4 - (bmpInfo32.bmWidthBytes % 4));
// 					CBitmapHandle hOldBmp = (HBITMAP)::SelectObject(hMemDC, h32BitBmp);
// 					//최종 이미지
// 					if(_bXCount)
// 					{
// 						//이미지 크기가 변환되는 값
// 						float staWidth = width-(divideWidth*divide);
// 						//앞 이미지 복사 위치
// 						float fstaimagepos = (_imgcount*width)+(width-staWidth);
// 						//뒤 이미지 복사 위치
// 						float rstaimagepos = (((_imgcount+1)%imgcount)*Height);
// 						::StretchBlt(hMemDC, 0, 0, (int) staWidth,(int)  Height,hBmpDC, (int) fstaimagepos, 0, (int) staWidth, (int) Height, SRCCOPY);
// 						::StretchBlt(hMemDC, (int) staWidth, 0, (int) (width-staWidth),(int) Height,hBmpDC, (int) rstaimagepos, 0, (int)(width-staWidth),(int)Height, SRCCOPY);		
// 					}
// 					else
// 					{
// 						//이미지 크기 - STATICANIMATION_MAXNUM로 나눈 이미지 크기 * divide
// 						float staHeight = Height-(divideHeigth*divide);
// 						//앞 이미지 복사 위치
// 						float fstaimagepos = (_imgcount*Height)+(Height-staHeight);
// 						//뒤 이미지 복사 위치
// 						float rstaimagepos = (((_imgcount+1)%imgcount)*Height);
// 						::StretchBlt(hMemDC, 0, 0, (int) width,(int)  staHeight,hBmpDC, 0, (int) fstaimagepos, (int) width, (int) staHeight, SRCCOPY);
// 						::StretchBlt(hMemDC, 0, (int) staHeight, (int) width,(int) (Height-staHeight),hBmpDC, 0, (int) rstaimagepos, (int) width,(int)(Height-staHeight), SRCCOPY);					
// 					}	
// 					::SelectObject(hMemDC, hOldBmp);
// 					staticimage.push_back(h32BitBmp);
// 				}
// 			}
// 		}
// 		::SelectObject(hBmpDC, hOldBmp2);
// 		::DeleteDC(hBmpDC);
// 		::DeleteDC(hMemDC);
// 		::DeleteDC(hdc);
// 		return TRUE;
// 	}
// 	return FALSE;
// }
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
// BOOL CSuperStaticPushSelect::DivideHRgn(CBitmapHandle hbit, UINT imgcount, BOOL _bXCount)
// {
// 	SIZE bmSize;
// 	if(hbit.GetSize(bmSize))
// 	{
// 		int IMGCount = MAXAniTime*imgcount;
// 		if(_bXCount)
// 		{
// 			width=bmSize.cx/(float)IMGCount;
// 			Height=(float)bmSize.cy;
// 		}
// 		else
// 		{
// 			width=(float)bmSize.cx;
// 			Height=bmSize.cy/(float)IMGCount;
// 		}
// 		BITMAPINFOHEADER Header32Bit;
// 		::memset(&Header32Bit, 0, sizeof(Header32Bit));
// 		Header32Bit.biSize   = sizeof(BITMAPINFOHEADER);
// 		Header32Bit.biWidth   = bmSize.cx;
// 		Header32Bit.biHeight  = bmSize.cy;
// 		Header32Bit.biPlanes  = 1;
// 		Header32Bit.biBitCount  = 32;
// 		Header32Bit.biCompression = BI_RGB;
// 
// 		HDC hdc = GetDC();
// 		HDC hMemDC = ::CreateCompatibleDC(hdc);
// 		HDC hBmpDC = ::CreateCompatibleDC(hMemDC);
// 		CBitmapHandle hOldBmp2 = (HBITMAP)::SelectObject(hBmpDC, hbit);
// 		for(int divide = 0; divide<IMGCount; divide++)
// 		{
// 			void *pBmpBits = NULL;
// 			CBitmapHandle h32BitBmp;
// 			if(h32BitBmp.CreateDIBSection(hMemDC,(BITMAPINFO*)&Header32Bit,DIB_RGB_COLORS,&pBmpBits,NULL,0))
// 			{
// 				BITMAP bmpInfo32;
// 				::GetObject(h32BitBmp, sizeof(bmpInfo32), &bmpInfo32);
// 				if(bmpInfo32.bmWidthBytes % 4 > 0)
// 					bmpInfo32.bmWidthBytes += (4 - (bmpInfo32.bmWidthBytes % 4));
// 				CBitmapHandle hOldBmp = (HBITMAP)::SelectObject(hMemDC, h32BitBmp);
// 				//최종 이미지
// 				if(_bXCount)
// 				{
// 					::StretchBlt(hMemDC, 0, 0, (int) width*divide, (int) Height,hBmpDC, (int)(bmpInfo32.bmWidth - ( width*divide)), 0, (int) width*divide,(int) Height, SRCCOPY);
// 					::StretchBlt(hMemDC, (int) width* divide, 0, (int)(bmpInfo32.bmWidth - ( width*divide)), (int) Height,hBmpDC, 0, 0, (int)(bmpInfo32.bmWidth - ( width*divide)),(int) Height, SRCCOPY);	
// 				}
// 				else
// 				{
// 					::StretchBlt(hMemDC, 0, 0,(int)  width, (int) Height*divide,hBmpDC, 0, (int)(bmpInfo32.bmHeight - ( Height*divide)), (int) width, (int) Height*divide, SRCCOPY);
// 					::StretchBlt(hMemDC, 0, (int) Height* divide, (int) width,(int)( bmpInfo32.bmHeight - ( Height*divide)),hBmpDC, 0, 0, (int) width,(int)(bmpInfo32.bmHeight - ( Height*divide)), SRCCOPY);					
// 				}	
// 				::SelectObject(hMemDC, hOldBmp);
// 				CRgnHandle hRgn = CreateRectRgn(0, 0, 0, 0);
// 				if(_GARgn::SetShapeBitmap(h32BitBmp,RGB(254,254,254),RGB(255,255,255),hRgn))
// 				{
// 					staticrgn.push_back(hRgn);
// 				}
// 				::DeleteObject(h32BitBmp);
// 			}
// 		}
// 		::SelectObject(hBmpDC, hOldBmp2);
// 		::DeleteDC(hBmpDC);
// 		::DeleteDC(hMemDC);
// 		::DeleteDC(hdc);
// 		return TRUE;
// 	}
// 	return FALSE;
// }
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CSuperStaticPushSelect::RgnDivideHbitmap(CBitmapHandle hbit, UINT imgcount, BOOL _bXCount)
{
	SIZE bmSize;
	if(hbit.GetSize(bmSize))
	{
		int IMGCount = MAXAniTime*imgcount;
		if(_bXCount)
		{
			width=bmSize.cx/(float)IMGCount;
			Height=(float)bmSize.cy;
		}
		else
		{
			width=(float)bmSize.cx;
			Height=bmSize.cy/(float)IMGCount;
		}
		BITMAPINFOHEADER Header32Bit;
		::memset(&Header32Bit, 0, sizeof(Header32Bit));
		Header32Bit.biSize   = sizeof(BITMAPINFOHEADER);
		Header32Bit.biWidth   = bmSize.cx;
		Header32Bit.biHeight  = bmSize.cy;
		Header32Bit.biPlanes  = 1;
		Header32Bit.biBitCount  = 32;
		Header32Bit.biCompression = BI_RGB;

		HDC hdc = GetDC();
		HDC hMemDC = ::CreateCompatibleDC(hdc);
		HDC hBmpDC = ::CreateCompatibleDC(hMemDC);
		CBitmapHandle hOldBmp2 = (HBITMAP)::SelectObject(hBmpDC, hbit);

		for(int divide = 0; divide<IMGCount; divide++)
		{
			void *pBmpBits = NULL;
			CBitmapHandle h32BitBmp;
			if(h32BitBmp.CreateDIBSection(hMemDC,(BITMAPINFO*)&Header32Bit,DIB_RGB_COLORS,&pBmpBits,NULL,0))
			{
				BITMAP bmpInfo32;
				::GetObject(h32BitBmp, sizeof(bmpInfo32), &bmpInfo32);
				if(bmpInfo32.bmWidthBytes % 4 > 0)
					bmpInfo32.bmWidthBytes += (4 - (bmpInfo32.bmWidthBytes % 4));
				CBitmapHandle hOldBmp = (HBITMAP)::SelectObject(hMemDC, h32BitBmp);

				//최종 버튼 이미지 만들기
				//
				if(_bXCount)
				{
					::StretchBlt(hMemDC, 0, 0,(int) width*divide,(int)  Height, hBmpDC, (int)(bmpInfo32.bmWidth - ( width*divide)), 0, (int) width*divide,(int) Height, SRCCOPY);
					::StretchBlt(hMemDC, (int) width* divide, 0,(int)( bmpInfo32.bmWidth - ( width*divide)), (int) Height,hBmpDC, 0, 0, (int)(bmpInfo32.bmWidth - ( width*divide)),(int) Height, SRCCOPY);	
				}
				else
				{
					::StretchBlt(hMemDC, 0, 0, (int) width, (int) Height*divide,hBmpDC, 0, bmpInfo32.bmHeight - ((int) Height*divide), (int) width, (int) Height*divide, SRCCOPY);
					::StretchBlt(hMemDC, 0, (int) Height* divide, (int) width, (int)(bmpInfo32.bmHeight - ( Height*divide)),hBmpDC, 0, 0, (int) width,(int)(bmpInfo32.bmHeight - ( Height*divide)), SRCCOPY);					
				}				
				::SelectObject(hMemDC, hOldBmp);
				staticimage.push_back(h32BitBmp);
			}
		}
		::SelectObject(hBmpDC, hOldBmp2);
		::DeleteDC(hBmpDC);
		::DeleteDC(hMemDC);
		::DeleteDC(hdc);
		return TRUE;
	}
	return FALSE;
}
#ifdef WINCE
//--------------------------------------------------------------
//|
//|CE 이미지 로드(리소스에서 이미지 로드, png 파일)
//|
//---------------------------------------------------------------
BOOL CSuperStaticPushSelect::MakeResource(HMODULE hMod, UINT resId, LPCWSTR type)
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

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CSuperStaticPushSelect::OnLButtonDown(UINT nFlags, CPoint point)
{
	if(baniTime==FALSE)
	{
		DownAni = point;
		bMMove=TRUE;
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CSuperStaticPushSelect::OnLButtonUp(UINT nFlags, CPoint point)
{
	if(baniTime)
	{
		//baniTime=TRUE;
	}
	else
	{
		int num = mgnum/MAXAniTime;
		UINT uid = 0;
		if(eventpos.GetId(num, CRect(point, CSize(0,0)) ,uid))
		{
			tagSelect.SetShowHide(uid);

			for (int staticImg=0; staticImg<(int)staticimage.size(); staticImg++)
			{
				DeleteObject(staticimage[staticImg]);
			}
			staticimage.clear();

			CGdiPlusBitmapResource pBitmap;
			pBitmap.FileLoad(m_strbit.GetBuffer(0));
			CBitmap hbit = pBitmap.GetWinBitmap();
			DivideHbitmap(HBITMAP(hbit), imgcount, bXCount);
			InvalidateRect(NULL);

			WPARAM wparam = MAKEWPARAM(uid,BN_CLICKED);
			GetParent().PostMessage(WM_COMMAND, wparam);
		}
	}
	if(baniTime==FALSE && bMMove==TRUE)
	{
		bMMove=FALSE;
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CSuperStaticPushSelect::OnMouseMove(UINT nFlags, CPoint point)
{
	if(tagSelect.GetShowFind(bPushCheck))
	{
		UINT  Rpush = 2;
		if(bMMove && pushpos.GetId(0, CRect(point, CSize(0,0)) ,Rpush))
		{
			if(Rpush == 0)
			{
				DWORD tick = GetTickCount();
				if(dwMmove+1000<tick)
				{
					baniTime=TRUE; dwMmove = tick;
				}
			}
		}
	}
}
//--------------------------------------------------------------
//|
//|//아이템 삭제
//|
//---------------------------------------------------------------
void CSuperStaticPushSelect::StaticDeleteItem()
{
	eventpos.DeleteDataAll();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CSuperStaticPushSelect::tagSelectClear()
{
	tagSelect.SetShowClear();

	for (int staticImg=0; staticImg<(int)staticimage.size(); staticImg++)
	{
		DeleteObject(staticimage[staticImg]);
	}
	staticimage.clear();

	CGdiPlusBitmapResource pBitmap;
	pBitmap.FileLoad(m_strbit.GetBuffer(0));
	CBitmap hbit = pBitmap.GetWinBitmap();
	DivideHbitmap(HBITMAP(hbit), imgcount, bXCount);
	InvalidateRect(NULL);
}