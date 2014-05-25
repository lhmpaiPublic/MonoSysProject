// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MainDlg.h"
CString MyName;
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainDlg::CMainDlg():
UIBackgrand(_T(""))
,PathMain(_T(""))
{}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message==WM_KEYDOWN)
	{
		switch(pMsg->wParam)
		{
		case VK_ESCAPE:
			{
		   		PostMessage(WM_COMMAND, MAKEWPARAM(IDOK, IDOK));
			}break;
		}
		return FALSE;
	}

	if(pMsg->message==WM_GESTURE)
	{
		//MessageBox(_T("gesture++++++++++++Main"));
	}
	return CWindow::IsDialogMessage(pMsg);

}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::OnIdle()
{
	return FALSE;
}
//--------------------------------------------------------------
//|
//|초기화 함수
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	//커서 숨기기
	//ShowCursor(FALSE);
	// center the dialog on the screen
	CenterWindow();
	SetWindowText(MyName);
	// set icons
	HICON hIcon = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON));
	SetIcon(hIcon, TRUE);
	HICON hIconSmall = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
	SetIcon(hIconSmall, FALSE);

	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	pLoop->AddIdleHandler(this);

	UIAddChildWindowContainer(m_hWnd);
	//=============================================
	//  Gdiplus 사용 시작
	//=============================================
	CGdiPlusBitmap::GdiStart();

	TCHAR ModuleName[MAX_PATH];
	vecFileStreamString didbase;
	memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
	GetModuleFileName(NULL, &ModuleName[0], MAX_PATH);

	TCHAR* point = _tcsrchr(&ModuleName[0], '.');
	TCHAR * txt = _T(".txt");
	_tcscpy_s(point, _tcslen(txt)+1, txt);
	if(GAFileStream::CreateLineReadFile(ModuleName, didbase)==FALSE){
		PostMessage(WM_COMMAND, MAKEWPARAM(IDOK, IDOK));
		return FALSE;
	}
	for (int p=0; p<(int)didbase.size(); p++)
	{
		vector<CString> ControlStrToken;
		CTypeChangHelp::Tokenize(didbase[p].GetBuffer(0), ControlStrToken);
		_RootPathMap[ControlStrToken[0]]=ControlStrToken[1];
	}

	point = _tcsrchr(&ModuleName[0], '\\');
	*(point+1) = '\0';
	PathMain = ModuleName;

	CDebugDlg::CreateObj(m_hWnd);
	if(CDebugDlg::Obj) CDebugDlg::Obj->Write("시뮬레이션 : RASIT 생성\r\n");

	//=============================================
	// 오브젝트 생성
	//=============================================
	CreateObject();
	//화면 전체 크기를 얻는다
	//int iX  = GetSystemMetrics(SM_CXSCREEN);
	//int iY  = GetSystemMetrics(SM_CYSCREEN);
	//SetWindowPos(NULL,0,0,iX , iY,SWP_SHOWWINDOW);
	//=============================================

	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 생성 함수
//|
//---------------------------------------------------------------
BOOL CMainDlg::CreateObject() 
{
	//html page 윈도우 객체 생성
	CString _htmlfile = _RootPathMap[_T("htmlPage")];
	if(_htmlfile.Compare(_T(""))!=0){
		CHtmlViewDlg* htmldlg=NULL;
		htmldlg = new CHtmlViewDlg();
		htmldlg->initDlg(PathMain+_htmlfile);
		htmldlg->Create(m_hWnd);
		htmldlg->ShowWindow(SW_SHOW);
		HtmlDlg[_T("htmlPage")]=htmldlg;
	}

	UINT fontsize=10;
	//CTypeChangHelp::stringtoUINT(Token[6], fontsize);
	LOGFONT lf;
	static CFont m_font;
	memset(&lf, 0, sizeof(LOGFONT));
	lf.lfCharSet = 0x81;			// 한글 Character Set
	lf.lfHeight = 30;			// 20 point 크기
	strcpy_s(lf.lfFaceName, 32, _T("궁서체")); 	// 궁서체로 font setting
	m_font.CreateFontIndirect(&lf);	
	

	//서버 객체 생성
	CString _Serverfile = _RootPathMap[_T("Client")];
	if(_Serverfile.Compare(_T(""))!=0){
		vecFileStreamString htmlviewInfo;
		if(GAFileStream::CreateLineReadFile(PathMain+_Serverfile, htmlviewInfo))
		{

			vector<CString> Token;
			Token.clear();
			CTypeChangHelp::Tokenize(htmlviewInfo[0].GetBuffer(0), Token);
			UINT _port;
			CTypeChangHelp::stringtoUINT(Token[1], _port);
			client.initClient(m_hWnd, Token[2], _port);
		}
	}
	//버튼생성 함수
	CreateButtonObject();

	//에디트 생성 함수
	CreateEditObject();

	//static text
	CreateStaticTextObject();

	//메인윈도우 정보 구성
	CString _Mainfile = _RootPathMap[_T("MainPage")];
	if(_Mainfile.Compare(_T(""))!=0){
		CString _MainPath = PathMain+_Mainfile;
		vecFileStreamString mainInfo;
		if(GAFileStream::CreateLineReadFile(_MainPath+_T(".txt"), mainInfo)){
			_MainPath+=_T("\\");
			vector<CString> Token;
			for (int i = 0; i < (int) mainInfo.size(); i++)
			{
				Token.clear();
				CTypeChangHelp::Tokenize(mainInfo[i].GetBuffer(0), Token);
				if(Token[0].Compare(_T("width"))==0)
				{
					UINT locationX;
					UINT locationY;
					UINT cX;
					UINT cY;
					CTypeChangHelp::stringtoUINT(Token[1], locationX);
					CTypeChangHelp::stringtoUINT(Token[2], locationY);
					CTypeChangHelp::stringtoUINT(Token[3], cX);
					CTypeChangHelp::stringtoUINT(Token[4], cY);
					SetWindowPos(NULL,locationX,locationY,cX, cY,SWP_SHOWWINDOW);
				}
				else if(Token[0].Compare(_T("backgrand"))==0)
				{
					UINT locationX;
					UINT locationY;
					CTypeChangHelp::stringtoUINT(Token[1], locationX);
					CTypeChangHelp::stringtoUINT(Token[2], locationY);

					UIBackgrand=_MainPath+Token[3];
					CGdiPlusBitmapResource pBitmap;
					pBitmap.FileLoad((UIBackgrand).GetBuffer(0));
					CBitmap backimage = pBitmap.GetWinBitmap();
					SIZE bmSize;
					backimage.GetSize(bmSize);
					SetWindowPos(NULL,locationX,locationY,bmSize.cx, bmSize.cy,SWP_SHOWWINDOW);
				}
			}
		}
		else
		{
			SetWindowPos(NULL,10,10,800, 800,SWP_SHOWWINDOW);
		}
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|버튼객체 생성함수
//|
//---------------------------------------------------------------
BOOL CMainDlg::CreateButtonObject() 
{
	CString _Butfile = _RootPathMap[_T("MainButton")];
	if(_Butfile.Compare(_T(""))!=0){
		CString _ButPath = PathMain+_Butfile;
		vecFileStreamString ButtonInfo;
		if(GAFileStream::CreateLineReadFile(_ButPath+_T(".txt"), ButtonInfo)){
			_ButPath+=_T("\\");
			vector<CString> ControlStrToken;
			UINT funckind;
			UINT xpos;
			UINT ypos;
			for (int i = 0; i < (int)ButtonInfo.size(); i++)
			{
				ControlStrToken.clear();
				funckind=0;
				xpos=0;
				ypos=0;
				CTypeChangHelp::Tokenize(ButtonInfo[i].GetBuffer(0), ControlStrToken);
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
						CTypeChangHelp::stringtoUINT(ControlStrToken[5], CtrlId);
						pBtn->Create(m_hWnd, CRect(xpos, ypos, 0, 0),ControlStrToken[4], WS_CHILD | WS_VISIBLE , 0, CtrlId);
						pBtn->initSuperButton(_ButPath+ControlStrToken[3]);
						btnlist[CtrlId]=pBtn;
					}break;
				case 1:
					{
						CSuperButton* pBtn=NULL;
						pBtn=new CSuperButton();
						UINT CtrlId=0;
						CTypeChangHelp::stringtoUINT(ControlStrToken[5], CtrlId);
						pBtn->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
						pBtn->initRgnSuperButton(_ButPath+ControlStrToken[3], _ButPath+ControlStrToken[4]);
						btnlist[CtrlId]=pBtn;
					}break;
				case 2:
					{
						CSuperButton* pBtn=NULL;
						pBtn=new CSuperButton();
						UINT CtrlId=0;
						CTypeChangHelp::stringtoUINT(ControlStrToken[6], CtrlId);
						pBtn->Create(m_hWnd, CRect(xpos, ypos, 0, 0),ControlStrToken[5], WS_CHILD | WS_VISIBLE , 0, CtrlId);
						pBtn->initRgnSuperButton(_ButPath+ControlStrToken[3], _ButPath+ControlStrToken[4]);
						btnlist[CtrlId]=pBtn;
					}break;

				}
			}
		}
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|Edit객체 생성함수
//|
//---------------------------------------------------------------
BOOL CMainDlg::CreateEditObject() 
{
	CString _Editfile = _RootPathMap[_T("InputEdit")];
	if(_Editfile.Compare(_T(""))!=0){
		CString _EditPath = PathMain+_Editfile;

		vecFileStreamString EditInfo;
		if(GAFileStream::CreateLineReadFile(_EditPath+_T(".txt"), EditInfo)){
			_EditPath+=_T("\\");
			vector<CString> ControlStrToken;
			UINT funckind;
			for (int i = 0; i < (int)EditInfo.size(); i++)
			{
				ControlStrToken.clear();
				CTypeChangHelp::Tokenize(EditInfo[i].GetBuffer(0), ControlStrToken);
				CTypeChangHelp::stringtoUINT(ControlStrToken[0], funckind);

				switch (funckind)
				{
				case 0:
					{
						UINT xpos=0;
						UINT ypos=0;
						UINT cx=0;
						UINT cy=0;
						UINT CtrlId=0;
						CTypeChangHelp::stringtoUINT(ControlStrToken[1], xpos);
						CTypeChangHelp::stringtoUINT(ControlStrToken[2], ypos);
						CTypeChangHelp::stringtoUINT(ControlStrToken[3], cx);
						CTypeChangHelp::stringtoUINT(ControlStrToken[4], cy);
						CTypeChangHelp::stringtoUINT(ControlStrToken[7], CtrlId);
						CSize _size(cx,cy);
						CSuperEdit* pEdit=NULL;
						pEdit=new CSuperEdit();
						pEdit->Create(m_hWnd, CRect(xpos, ypos, 0, 0), ControlStrToken[6], WS_CHILD | WS_VISIBLE | WS_TABSTOP,
							0, _U_MENUorID(CtrlId));
						pEdit->initEdit(m_hWnd, _EditPath + ControlStrToken[5], &_size);
						Inputedit[CtrlId]=pEdit;
					}break;
				}
			}
		}
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|Edit객체 생성함수
//|
//---------------------------------------------------------------
BOOL CMainDlg::CreateStaticTextObject() 
{
	CString _staticfile = _RootPathMap[_T("StaticText")];
	if(_staticfile.Compare(_T(""))!=0){
		CString _StaticPath = PathMain+_staticfile;

		vecFileStreamString staticInfo;
		if(GAFileStream::CreateLineReadFile(_StaticPath+_T(".txt"), staticInfo)){
			_StaticPath+=_T("\\");
			vector<CString> ControlStrToken;
			UINT funckind;
			for (int i = 0; i < (int)staticInfo.size(); i++)
			{
				ControlStrToken.clear();
				CTypeChangHelp::Tokenize(staticInfo[i].GetBuffer(0), ControlStrToken);
				CTypeChangHelp::stringtoUINT(ControlStrToken[0], funckind);

				switch (funckind)
				{
				case 0:
					{
						UINT xpos=0;
						UINT ypos=0;
						UINT CtrlId=0;
						CTypeChangHelp::stringtoUINT(ControlStrToken[1], xpos);
						CTypeChangHelp::stringtoUINT(ControlStrToken[2], ypos);
						CTypeChangHelp::stringtoUINT(ControlStrToken[6], CtrlId);

						CSuperStatic* pStatic=NULL;
						pStatic=new CSuperStatic();
						pStatic->Create(m_hWnd, CRect(xpos, ypos, 0, 0),ControlStrToken[5], WS_CHILD | WS_VISIBLE , 0, _U_MENUorID(CtrlId));
						pStatic->initRgnSuperStatic(_StaticPath+ControlStrToken[3], _StaticPath+ControlStrToken[4]);
						statictext[CtrlId]=pStatic;
					}break;
				}
			}
		}
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|오브젝트 객체 소멸 함수
//|
//---------------------------------------------------------------
void CMainDlg::Release()
{
	KillTimer(0);
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	pLoop->RemoveIdleHandler(this);

	//커서 숨기기 해제
	ShowCursor(TRUE);

	CDebugDlg::DestroyObj();

	if(HtmlDlg.IsEmpty()==FALSE)
	{
		POSITION pos = HtmlDlg.GetStartPosition();
		while (pos)
		{
			HtmlDlgMapPair htmlptr = NULL;
			htmlptr = HtmlDlg.GetNext(pos);
			htmlptr->m_value->DestroyWindow();
			delete htmlptr->m_value;
		}
		//리스트에서 모두 삭제
		HtmlDlg.RemoveAll();
	}
	//input edit 파괴
	if(Inputedit.IsEmpty()==FALSE)
	{
		POSITION pos = Inputedit.GetStartPosition();
		while (pos)
		{
			InputEditMapMapPair inputptr = NULL;
			inputptr = Inputedit.GetNext(pos);
			inputptr->m_value->DestroyWindow();
			delete inputptr->m_value;
		}
		//리스트에서 모두 삭제
		Inputedit.RemoveAll();
	}
	//static text 파괴
	if(statictext.IsEmpty()==FALSE)
	{
		POSITION pos = statictext.GetStartPosition();
		while (pos)
		{
			StaticTextMapPair staticptr = NULL;
			staticptr = statictext.GetNext(pos);
			staticptr->m_value->DestroyWindow();
			delete staticptr->m_value;
		}
		//리스트에서 모두 삭제
		statictext.RemoveAll();
	}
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
	//=============================================
	//  Gdiplus 사용 종료
	//=============================================
	CGdiPlusBitmap::GdiShut();
	//
	return 0;
}
//--------------------------------------------------------------
//|
//|종료 버튼
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add validation code 
	//오브젝트 클래스 멤버 메모리 해제
	Release();
	//Dlg 종료 함수
	CloseDialog(wID);
	return 0;
}
//--------------------------------------------------------------
//|
//|DLG 종료 함수
//|
//---------------------------------------------------------------
void CMainDlg::CloseDialog(int nVal)
{
	DestroyWindow();
	::PostQuitMessage(nVal);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//char* tempdata = "@@@@------@@@@201003 1280021268.000000 22231 { !26 201003 !36 0 !38 1 ^770 4 platID1 DDG991 4 1 }";
//char* tempdata = "@@@@300001@@@@------ 1280145607.541971 31398 { !26 110000 !2210 테스트_제목 !2211 탐지장비를_ON_하시오 }";
//char* tempdata = "@@@@100000@@@@------ 1280145607.541971 12403 { !2 8 !5 1 !15 TEST }";
//char* tempdata = "@@@@100000@@@@------ 1280145607.541971 12110 { !1 4 !4 1230 !5 %d !106 110 !2 1 !3 12 !7 1333 !15 AGS-01 !14 125.63194 !74 37.667779 !11 0.00000 !9 0.00000 !73 444 !67 555 !8 1.00 !30 1000 }";
char* tempdata = "@@@@100000@@@@------ 1280145607.541971 12100 { !1 4 !4 1230 !5 %d !106 110 !2 1 !3 12 !7 1333 !15 AGS-01 !14 125.63194 !74 37.667779 !11 0.00000 !9 0.00000 !73 444 !67 555 !8 1.00 !30 1000 }";
char* tempdata1 = "@@@@100000@@@@------ 1280145607.541971 12110 { !1 4 !4 1230 !5 %d !106 110 !2 1 !3 12 !7 1333 !15 AGS-01 !14 125.63194 !74 37.667779 !11 0.00000 !9 0.00000 !73 444 !67 555 !8 1.00 !30 1000 }";
// dataString = "@@@@------@@@@201003 1280021268.000000 22231 " +
// "{!26 201003 !36 0 !38 1 " +
// "^770 " +
// "4 platID1 DDG991 4 1 " +
// "4 platID2 LINX1 4 1 " +
// "4 platID3 DDH975 4 1 " +
// "4 platID4 DDH976 4 1 " +
// "4 platID4 SS133 4 1 " +
// "4 platID5 PB001 4 1 " +
// "}";
int idloop = 100;
int loop = 0;
void CMainDlg::OnTimer(UINT_PTR nIDEvent)
{
	char buf[BUFFSIZE_4096];
	memset(buf, 0, BUFFSIZE_4096);
	buf[0]='-';
// 	short len = strlen(tempdata);
// 	memcpy(&buf[1], &len, 2);
// 	sprintf_s(&buf[3], BUFFSIZE_4096-3, tempdata, idloop++);

	short len=0;
	if(loop==0)
	{
		 len = strlen(tempdata);
		memcpy(&buf[1], &len, 2);
		sprintf_s(&buf[3], BUFFSIZE_4096, tempdata, idloop);
		loop=1;
	}
	else
	{
		len = strlen(tempdata1);
		memcpy(&buf[1], &len, 2);
		sprintf_s(&buf[3], BUFFSIZE_4096, tempdata, idloop++);
		loop=0;
	}

// 	short len=0;
// 	if(loop==0)
// 	{
// 		len = strlen(tempdata);
// 		memcpy(&buf[1], &len, 2);
// 		memcpy(&buf[3], tempdata, len);
// 		loop=1;
// 	}
// 	else
// 	{
// 		len = strlen(tempdata1);
// 		memcpy(&buf[1], &len, 2);
// 		memcpy(&buf[3], tempdata1, len);
// 		loop=0;
// 	}
}
 
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnDeviceCmdCallMessage(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	return S_OK;
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnIpcAtomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	TCHAR buf[BUFFSIZE_1024];
	memset(buf, 0, BUFFSIZE_1024);
	UINT u = GlobalGetAtomName((ATOM)LOWORD(wParam), buf, BUFFSIZE_1024);
	switch (HIWORD(wParam))
	{
	case 0:
		{
		}break;
	case 1:
		{

		}break;
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnDebugMessageCall(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	switch(uMsg)
	{
	case WM_COMMANDDEBUGSTRING:
		{
			char vc_b[BUFFSIZE_2048]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;

		}break;
	default:
		{
		}break;
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnServerReceiveMsg(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	switch(uMsg)
	{
	case WM_SERVER_RECEIVEMSG:
		{
			//수신 데이터 추출
			char vc_b[BUFFSIZE_4096]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;
			//소켓
			SOCKET socket = (SOCKET)wParam;
			//수신 시간
			COleDateTime dateTime;
			dateTime = COleDateTime::GetCurrentTime();
			CString strtime=_T("");
			strtime.Format(_T("Socket:%d>> 날짜 : %d-%02d-%02d, 시간 : %02d시 %02d분\r\n"), socket, dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute());
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			int dpoint = 0;
			if(len==4)
			{
				CString hd1= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 3, ",");
				GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)hd1.GetBuffer(0), hd1.GetLength(), FILE_END);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(hd1);
				dpoint+=3;
			}
			else if(len==32)
			{
				CString hd1= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 29, ",");
				GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)hd1.GetBuffer(0), hd1.GetLength(), FILE_END);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(hd1);
				dpoint+=29;
			}
			else if(vc_b[0]=='X')
			{
				dpoint+=1;
				if(vc_b[dpoint]!=0xFE){
					while (vc_b[dpoint]!=0xFE)
					{
						CString body= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 107, ",");
						GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)body.GetBuffer(0), body.GetLength(), FILE_END);
						if(CDebugDlg::Obj) CDebugDlg::Obj->Write(body);
						dpoint+=107;
						if(len<(UINT)dpoint+107)
							break;
					}
				}
			}
			else{
				CString hd= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 100, ",");
				GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)hd.GetBuffer(0), hd.GetLength(), FILE_END);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(hd);
				dpoint+=100;

				while (len!=dpoint)
				{
					CString body= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 119, ",");
					GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)body.GetBuffer(0), body.GetLength(), FILE_END);
					if(CDebugDlg::Obj) CDebugDlg::Obj->Write(body);
					dpoint+=119;
					if(len<(UINT)dpoint+119)
						break;
				}
			}
		}break;
	case WM_SERVER_SOCKETERRORMSG:
		{
			//소켓 ID
			SOCKET socket = (SOCKET)wParam;
			//에러타입
			int retval = (int)lParam;
			if(retval == 0)
			{
				//KillTimer(0);
			}else if(retval==SOCKET_ERROR)
			{
				//KillTimer(0);
			}
			COleDateTime dateTime;
			dateTime = COleDateTime::GetCurrentTime();
			CString strtime=_T("");
			strtime.Format(_T("해제::Socket:%d, type:%d>> 날짜 : %d-%02d-%02d, 시간 : %02d시 %02d분\r\n"),socket, retval, dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute());
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

		}break;
	case WM_CLIENT_RECEIVEMSG:
		{
			//수신 데이터 추출
			char vc_b[BUFFSIZE_4096]={0,}; 
			byte* data = (byte*)lParam;
			UINT len;
			memcpy(&len, &data[0], 4);
			memcpy(&vc_b[0], &data[4], len);
			delete data;
			//소켓
			SOCKET socket = (SOCKET)wParam;
			//수신 시간
			COleDateTime dateTime;
			dateTime = COleDateTime::GetCurrentTime();
			CString strtime=_T("");
			strtime.Format(_T("Socket:%d>> 날짜 : %d-%02d-%02d, 시간 : %02d시 %02d분\r\n"), socket, dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute());
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			CString dt= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[0], len, ",");
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)dt.GetBuffer(0), dt.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(dt);
		}break;
	case WM_CLIENT_SOCKETERRORMSG:
		{
			//소켓 ID
			SOCKET socket = (SOCKET)wParam;
			//에러타입
			int retval = (int)lParam;
			if(retval == 0)
			{
			}else if(retval==SOCKET_ERROR)
			{
			}
			COleDateTime dateTime;
			dateTime = COleDateTime::GetCurrentTime();
			CString strtime=_T("");
			strtime.Format(_T("해제::Socket:%d, type:%d>> 날짜 : %d-%02d-%02d, 시간 : %02d시 %02d분\r\n"),socket, retval, dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute());
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

		}break;
	default:
		{
		}break;
	}
	return S_OK;
}
void CMainDlg::OnGetMinMaxInfo(LPMINMAXINFO lpMMI)
{
	CRect rc; 
	GetWindowRect( rc ); 

	lpMMI->ptMaxSize.x = rc.right - rc.left; 
	lpMMI->ptMaxSize.y = rc.bottom - rc.top; 
	lpMMI->ptMaxTrackSize.x = rc.right - rc.left; 
	lpMMI->ptMaxTrackSize.y = rc.bottom - rc.top; 
	lpMMI->ptMinTrackSize.x = rc.right - rc.left; 
	lpMMI->ptMinTrackSize.y = rc.bottom - rc.top; 
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::OnCommand(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	static float posin=0.0f;
	if(uNotifyCode==BN_CLICKED)
	{
		switch (nID)
		{
		case 1001:
			{
				char transkind[BUFFSIZE_4096];
				int len = 0;

				memset(transkind, 0, BUFFSIZE_4096);
				len = MFEClientProcess(0, 0, transkind);
				client.SendData(transkind, len);
				Sleep(100);
				len = 0;
				memset(transkind, 0, BUFFSIZE_4096);
				len = MFEClientProcess(1, 0, transkind);
				client.SendData(transkind, len);
				len = 0;
				memset(transkind, 0, BUFFSIZE_4096);
				transkind[0]='X';
				len=1;
				CString strnum;
				Inputedit[2003]->GetWindowText(strnum);
				int num=atoi(strnum);
				for (int i=0; i < num; i++)
				{
					len += MFEClientProcess(2, i+1, &transkind[len]);
				}
				transkind[len]=(byte)0xFE;
				len+=1;
				client.SendData(transkind, len);
		    }break;
		case 1002:
			{
				srand(timeGetTime());

				char transkind[BUFFSIZE_4096];
				int len = 0;

				memset(transkind, 0, BUFFSIZE_4096);
				len += DlpClientProcess(0, 0, &transkind[len]);
				CString strnum;
				Inputedit[2003]->GetWindowText(strnum);
				int num=atoi(strnum);
				for (int i=0; i < num; i++)
				{
					len += DlpClientProcess(1, i+1, &transkind[len]);
				}
				client.SendData(transkind, len);

			}break;
		case 1015:
			{
				srand(timeGetTime());

				char transkind[BUFFSIZE_4096];
				int len = 0;

				memset(transkind, 0, BUFFSIZE_4096);
				len = MFEClientProcess(0, 0, transkind);
				client.SendData(transkind, len);
				Sleep(10);
				CString strtime=_T("");
				strtime.Format(_T("rasit header1 : 전송길이:%d\r\n"),len);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);
				len = 0;
				memset(transkind, 0, BUFFSIZE_4096);
				len = MFEClientProcess(1, 0, transkind);
				client.SendData(transkind, len);
				strtime=_T("");
				strtime.Format(_T("rasit header2 : 전송길이:%d\r\n"),len);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);
				len = 0;
				memset(transkind, 0, BUFFSIZE_4096);
				transkind[0]='X';
				len=1;
				CString strnum;
				Inputedit[2003]->GetWindowText(strnum);
				int num=atoi(strnum);
				for (int i=0; i < num; i++)
				{
					len += MFEClientProcess(2, i+1, &transkind[len]);
				}
				transkind[len]=(byte)0xFE;
				len+=1;
				client.SendData(transkind, len);
				strtime=_T("");
				strtime.Format(_T("rasit body : 전송길이:%d\r\n"),len);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);
			}break;
		case 1011:
			{	
				CString xPos;
				CString yPos;
				Inputedit[2001]->GetWindowText(xPos);
				Inputedit[2002]->GetWindowText(yPos);
				//char* _observatory = "T12111T32111";
				float fxPos = (float) atof(xPos) - 0.02f;
				float fyPos = (float) atof(yPos) + 0.02f;
				char _xPos[MAX_PATH];
				memset(_xPos, 0, MAX_PATH);
				sprintf_s(&_xPos[0], MAX_PATH, _T("%.2f"),fxPos);
				Inputedit[2001]->SetWindowText(_xPos);
				char _yPos[MAX_PATH];
				memset(_yPos, 0, MAX_PATH);
				sprintf_s(&_yPos[0], MAX_PATH, _T("%.2f"),fyPos);
				Inputedit[2002]->SetWindowText(_yPos);
			}break;
		case 1012:
			{	
				CString xPos;
				CString yPos;
				Inputedit[2001]->GetWindowText(xPos);
				Inputedit[2002]->GetWindowText(yPos);
				//char* _observatory = "T12111T32111";
				float fxPos = (float) atof(xPos) + 0.02f;
				float fyPos = (float) atof(yPos) + 0.02f;
				char _xPos[MAX_PATH];
				memset(_xPos, 0, MAX_PATH);
				sprintf_s(&_xPos[0], MAX_PATH, _T("%.2f"),fxPos);
				Inputedit[2001]->SetWindowText(_xPos);
				char _yPos[MAX_PATH];
				memset(_yPos, 0, MAX_PATH);
				sprintf_s(&_yPos[0], MAX_PATH, _T("%.2f"),fyPos);
				Inputedit[2002]->SetWindowText(_yPos);
			}break;
		case 1013:
			{	
				CString xPos;
				CString yPos;
				Inputedit[2001]->GetWindowText(xPos);
				Inputedit[2002]->GetWindowText(yPos);
				//char* _observatory = "T12111T32111";
				float fxPos = (float) atof(xPos) - 0.02f;
				float fyPos = (float) atof(yPos) - 0.02f;
				char _xPos[MAX_PATH];
				memset(_xPos, 0, MAX_PATH);
				sprintf_s(&_xPos[0], MAX_PATH, _T("%.2f"),fxPos);
				Inputedit[2001]->SetWindowText(_xPos);
				char _yPos[MAX_PATH];
				memset(_yPos, 0, MAX_PATH);
				sprintf_s(&_yPos[0], MAX_PATH, _T("%.2f"),fyPos);
				Inputedit[2002]->SetWindowText(_yPos);
			}break;
		case 1014:
			{	
				CString xPos;
				CString yPos;
				Inputedit[2001]->GetWindowText(xPos);
				Inputedit[2002]->GetWindowText(yPos);
				//char* _observatory = "T12111T32111";
				float fxPos = (float) atof(xPos) + 0.02f;
				float fyPos = (float) atof(yPos) - 0.02f;
				char _xPos[MAX_PATH];
				memset(_xPos, 0, MAX_PATH);
				sprintf_s(&_xPos[0], MAX_PATH, _T("%.2f"),fxPos);
				Inputedit[2001]->SetWindowText(_xPos);
				char _yPos[MAX_PATH];
				memset(_yPos, 0, MAX_PATH);
				sprintf_s(&_yPos[0], MAX_PATH, _T("%.2f"),fyPos);
				Inputedit[2002]->SetWindowText(_yPos);
			}break;
		case 1003:
			{
				PostMessage(WM_COMMAND, MAKEWPARAM(IDOK, IDOK));
			}break;
		}
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::OnEraseBkgnd(CDCHandle dc)
{
	if(UIBackgrand.Compare("")!=0)
	{
		CGdiPlusBitmapResource pBitmap;
		pBitmap.FileLoad(UIBackgrand.GetBuffer(0));
		CBitmap backimage = pBitmap.GetWinBitmap();

		// create memory DC
		dc.SetBkColor(RGB(255,0,0));
		CDC * pMemDC = new CDC;
		pMemDC -> CreateCompatibleDC(dc.m_hDC);
		CBitmap pOldBitmap;

		SIZE bmSize;
		backimage.GetSize(bmSize);
		pOldBitmap = pMemDC -> SelectBitmap(backimage);
		dc.BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
		pMemDC -> SelectBitmap(pOldBitmap);
		delete pMemDC;
	}
	else
	{
		COLORREF color = GetSysColor(COLOR_DESKTOP); 
		RECT rc;
		GetClientRect(&rc);
		dc.FillRect(&rc, color);

	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

#pragma pack(push, 1)   

union DlpBodyData{
	byte body[119];
	struct _bodyparser 
	{
		char targetnum[6];
		union _year{
			char year[11];
			struct _parseryear
			{
				char Y[2];
				char M[2];
				char D[2];
				char hh[2];
				char mm[2];
				char nul;
			}parseryear;
		}year;
		char targetcoordinate[16];
		char range[5];
		char direction[9];
		char targetproperty[9];
		char targetscale[6];
		char observatory[16];
		char note[41];
	}bodyparser;
};
union DlpHeaderData{
	byte header[100];
	struct _headerparser 
	{
		char cdfid[25];
		byte filler1;
		union _receivetime{
			char receivetime[18];
			struct _parsertime 
			{
				u_short Y;
				u_short M;
				u_short D;
				u_short hh;
				u_short mm;
				u_short ss;
				u_short filler;
				u_long ms;
			}parsertime;
		}receivetime;
		char identity[8];
		char transmitunit[11];
		char receiveunit[11];
		char transmitmode;
		char datatype;
		char iff;
		char iffbool;
		char warning;
		byte filler2;
		u_short dataproc;
		char mgrscoordinate[16];
		char unitscale;
		byte filler3;
	}headerparser;
};
#pragma pack(pop)  

int CMainDlg::DlpClientProcess(int kind, int num, void* data)
{
	int translen=0;
	switch (kind)
	{
	case 0:
		{
			//header 파싱
			DlpHeaderData header;
			memset(&header, 0, sizeof(DlpHeaderData));
			int sizeh = sizeof(DlpHeaderData);
			//cdf id
			char* _cdfid = "CDFID12345678901234567890";
			memcpy(header.headerparser.cdfid, _cdfid, strlen(_cdfid));
			//날자 시간
			COleDateTime dateTime;
			dateTime = COleDateTime::GetCurrentTime();
			header.headerparser.receivetime.parsertime.Y=dateTime.GetYear();
			header.headerparser.receivetime.parsertime.M=dateTime.GetMonth();
			header.headerparser.receivetime.parsertime.D=dateTime.GetDay();
			header.headerparser.receivetime.parsertime.hh=dateTime.GetHour();
			header.headerparser.receivetime.parsertime.mm=dateTime.GetMinute();
			header.headerparser.receivetime.parsertime.ss=dateTime.GetSecond();
			header.headerparser.receivetime.parsertime.ms=1000;
			//identity
			char* _identity = "99999999";
			memcpy(header.headerparser.identity, _identity, strlen(_identity));
			//송신부대
			char* _transmitunit = "SEND_UNIT1";
			memcpy(header.headerparser.transmitunit, _transmitunit, strlen(_transmitunit));
			//수신부대
			char* _receiveunit = "RECV_UNIT1";
			memcpy(header.headerparser.receiveunit, _receiveunit, strlen(_receiveunit));
			//송신모드
			header.headerparser.transmitmode = 'm';
			//데이터형식
			header.headerparser.datatype = 'c';
			//피아식별
			header.headerparser.iff='f';
			//피아식별유무
			header.headerparser.iffbool=true;
			//경보유무
			header.headerparser.warning=true;
			//데이터처리유무
			header.headerparser.dataproc=200;
			//MGRS좌표
			char* _mgrscoordinate = "S52S511234567890";
			memcpy(header.headerparser.mgrscoordinate, _mgrscoordinate, strlen(_mgrscoordinate));
			//Uint Scale
			header.headerparser.unitscale='L';

			translen = sizeof(DlpHeaderData);
			memcpy(data, header.header, translen);
		}break;
	case 1:
		{
			//본문 파싱
			DlpBodyData body;
			memset(&body, 0, sizeof(DlpBodyData));
			//표적번호
			//char* _targetnum = "T0001";
			char _targetnum[MAX_PATH];
			memset(_targetnum, 0, MAX_PATH);
			sprintf_s(&_targetnum[0], MAX_PATH, _T("T%04d"),num);
			memcpy(body.bodyparser.targetnum, _targetnum, strlen(_targetnum));
			//날자 시간
			//수신 시간
			COleDateTime dateTime;
			dateTime = COleDateTime::GetCurrentTime();
			sprintf_s(body.bodyparser.year.parseryear.Y,3,"%02d",14);
			sprintf_s(body.bodyparser.year.parseryear.M,3,"%02d",dateTime.GetMonth());
			sprintf_s(body.bodyparser.year.parseryear.D,3,"%02d",dateTime.GetDay());
			sprintf_s(body.bodyparser.year.parseryear.hh,3,"%02d",dateTime.GetHour());
			sprintf_s(body.bodyparser.year.parseryear.mm,3,"%02d",dateTime.GetMinute());
			//표적좌표
			//char* _targetcoordinate = "12.1111@32.1111";
			char _targetcoordinate[MAX_PATH];
			memset(_targetcoordinate, 0, MAX_PATH);
			sprintf_s(&_targetcoordinate[0], MAX_PATH, _T("%.5f@%.5f@"),(rand()%129)/10000.f,(rand()%129)/10000.f);
			memcpy(body.bodyparser.targetcoordinate, _targetcoordinate, strlen(_targetcoordinate));
			//거리
			char* _range = "10000";
			memcpy(body.bodyparser.range, _range, strlen(_range));
			//방향
			char* _direction = "N231E232";
			memcpy(body.bodyparser.direction, _direction, strlen(_direction));
			//표적성질
			char* _targetproperty = "WWWWWWWW";
			memcpy(body.bodyparser.targetproperty, _targetproperty, strlen(_targetproperty));
			//표적규모
			char* _targetscale = "10000";
			memcpy(body.bodyparser.targetscale, _targetscale, strlen(_targetscale));
			//관측소
			CString xPos;
			CString yPos;
			Inputedit[2001]->GetWindowText(xPos);
			Inputedit[2002]->GetWindowText(yPos);
			//char* _observatory = "T12111T32111";
			char _observatory[MAX_PATH];
			memset(_observatory, 0, MAX_PATH);
			char* xPoschar = xPos.GetBuffer();
			_observatory[0]=xPoschar[0];
			_observatory[1]=xPoschar[1];
			sprintf_s(&_observatory[2], MAX_PATH-2, _T("%.2f@%.2f@"),atof(xPos),atof(yPos));
			memcpy(body.bodyparser.observatory, _observatory, strlen(_observatory));
			//비고
			char* _note = "todaytodaytodaytodaytodaytoday";
			memcpy(body.bodyparser.note,_note, strlen(_note));

			translen = sizeof(DlpBodyData);
			memcpy(data, body.body, translen);
		}break;
	}
	return translen;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

#pragma pack(push, 1)   

union MfeBodyData{
	byte body[107];
	struct _bodyparser 
	{
		char targetnum[5];
		union _year{
			char year[10];
			struct _parseryear
			{
				char Y[2];
				char M[2];
				char D[2];
				char hh[2];
				char mm[2];
			}parseryear;
		}year;
		char targetcoordinate[15];
		char range[4];
		char direction[8];
		char targetproperty[8];
		char targetscale[5];
		char observatory[12];
		char note[40];
	}bodyparser;
};
union MfeHeader{
	byte header[4];
	struct _headerparser 
	{
		char transmitid[3];
		byte transmitkind;
	}headerparser;
};
union MfeHeaderData{
	byte header[32];
	struct _headerparser 
	{
		char identity[8];
		char receiveunit[10];
		char transmitunit[10];
		char datakind;
		char channel;
		union _msglen{
			u_short msglen;
			byte msglenbin[2];
		}msglen;
	}headerparser;
};
#pragma pack(pop)  

int CMainDlg::MFEClientProcess(int kind, int num, void* data)
{
	int translen=0;
	switch (kind)
	{
	case 0:
		{
			//header 파싱
			MfeHeader head;
			memset(&head, 0, sizeof(MfeHeader));
			//전문ID
			char* _transmitid = "DLP";
			memcpy(head.headerparser.transmitid, _transmitid, strlen(_transmitid));
			//전문종류 0x01 = MFE 일반메시지
			head.headerparser.transmitkind = 0x01;

			translen = sizeof(MfeHeader);
			memcpy(data, head.header, translen);
		}break;
	case 1:
		{
			//header 파싱
			MfeHeaderData header;
			memset(&header, 0, sizeof(MfeHeaderData));
			int sizeh = sizeof(MfeHeaderData);
			//identity
			char* _identity = "12345678";
			memcpy(header.headerparser.identity, _identity, strlen(_identity));
			//수신부대
			char* _receiveunit = "RECV_UNIT1";
			memcpy(header.headerparser.receiveunit, _receiveunit, strlen(_receiveunit));
			//송신부대
			char* _transmitunit = "SEND_UNIT1";
			memcpy(header.headerparser.transmitunit, _transmitunit, strlen(_transmitunit));
			//메시지형태
			header.headerparser.datakind = 4;
			//체널
			header.headerparser.channel = 'A';
			//메시지길이
			CString strnum;
			Inputedit[2003]->GetWindowText(strnum);
			int num=atoi(strnum);
			u_short convlen= 1+(107*num);
			header.headerparser.msglen.msglenbin[1]=*(byte*)&convlen;
			header.headerparser.msglen.msglenbin[0]=*((byte*)&convlen+1);

			translen = sizeof(MfeHeaderData);
			memcpy(data, header.header, translen);
		}break;
	case 2:
		{
			//본문 파싱
			MfeBodyData body;
			memset(&body, 0, sizeof(MfeBodyData));
			//표적번호
			//char* _targetnum = "T0001";
			char _targetnum[MAX_PATH];
			memset(_targetnum, 0, MAX_PATH);
			sprintf_s(&_targetnum[0], MAX_PATH, _T("T%04d"),num);
			memcpy(body.bodyparser.targetnum, _targetnum, strlen(_targetnum));
			//날자 시간
			//수신 시간
			COleDateTime dateTime;
			dateTime = COleDateTime::GetCurrentTime();
			sprintf_s(body.bodyparser.year.parseryear.Y,3,"%02d",14);
			sprintf_s(body.bodyparser.year.parseryear.M,3,"%02d",dateTime.GetMonth());
			sprintf_s(body.bodyparser.year.parseryear.D,3,"%02d",dateTime.GetDay());
			sprintf_s(body.bodyparser.year.parseryear.hh,3,"%02d",dateTime.GetHour());
			sprintf_s(body.bodyparser.year.parseryear.mm,3,"%02d",dateTime.GetMinute());
			//표적좌표
			//char* _targetcoordinate = "12.1111@32.1111";
			char _targetcoordinate[MAX_PATH];
			memset(_targetcoordinate, 0, MAX_PATH);
			sprintf_s(&_targetcoordinate[0], MAX_PATH, _T("%.5f@%.5f@"),(rand()%129)/10000.f,(rand()%129)/10000.f);
			memcpy(body.bodyparser.targetcoordinate, _targetcoordinate, strlen(_targetcoordinate));
			//거리
			char* _range = "10000";
			memcpy(body.bodyparser.range, _range, strlen(_range));
			//방향
			char* _direction = "N231E232";
			memcpy(body.bodyparser.direction, _direction, strlen(_direction));
			//표적성질
			char* _targetproperty = "WWWWWWWW";
			memcpy(body.bodyparser.targetproperty, _targetproperty, strlen(_targetproperty));
			//표적규모
			char* _targetscale = "10000";
			memcpy(body.bodyparser.targetscale, _targetscale, strlen(_targetscale));
			//관측소
			//char* _observatory = "T12111T32111";
			CString xPos;
			CString yPos;
			Inputedit[2001]->GetWindowText(xPos);
			Inputedit[2002]->GetWindowText(yPos);
			//char* _observatory = "T12111T32111";
			char _observatory[MAX_PATH];
			memset(_observatory, 0, MAX_PATH);
			sprintf_s(&_observatory[0], MAX_PATH, _T("%.2f@%.2f@"),atof(xPos),atof(yPos));
			memcpy(body.bodyparser.observatory, _observatory, strlen(_observatory));
			//비고
			char* _note = "todaytodaytodaytodaytodaytoday";
			memcpy(body.bodyparser.note,(char*)_note, strlen(_note));

			translen = sizeof(MfeBodyData);
			memcpy(data, body.body, translen);
		}break;
	}
	return translen;
}