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
	if(CDebugDlg::Obj) CDebugDlg::Obj->Write("출력 시험");

	//=============================================
	// 오브젝트 생성
	//=============================================
	CreateObject();
	//화면 전체 크기를 얻는다
	//int iX  = GetSystemMetrics(SM_CXSCREEN);
	//int iY  = GetSystemMetrics(SM_CYSCREEN);
	//SetWindowPos(NULL,0,0,iX , iY,SWP_SHOWWINDOW);
	//=============================================
	//
	//map 좌표 저장 객체 벡터 메모리할당
	maptaget_pos.reserve(2);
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
	//서버 객체 생성
	CString _Serverfile = _RootPathMap[_T("Server")];
	if(_Serverfile.Compare(_T(""))!=0){
		vecFileStreamString htmlviewInfo;
		if(GAFileStream::CreateLineReadFile(PathMain+_Serverfile, htmlviewInfo))
		{

			vector<CString> Token;
			Token.clear();
			CTypeChangHelp::Tokenize(htmlviewInfo[0].GetBuffer(0), Token);
			UINT cY;
			CTypeChangHelp::stringtoUINT(Token[1], cY);
			server.initServer(m_hWnd, cY);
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
		vecFileStreamString htmlviewInfo;
		if(GAFileStream::CreateLineReadFile(_MainPath+_T(".txt"), htmlviewInfo)){
			_MainPath+=_T("\\");
			vector<CString> Token;
			for (int i = 0; i < (int) htmlviewInfo.size(); i++)
			{
				Token.clear();
				CTypeChangHelp::Tokenize(htmlviewInfo[i].GetBuffer(0), Token);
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
						CTypeChangHelp::stringtoUINT(ControlStrToken[4], CtrlId);
						pBtn->Create(m_hWnd, CRect(xpos, ypos, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, CtrlId);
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
				case 1:
					{
						UINT xpos=0;
						UINT ypos=0;
						UINT CtrlId=0;
						CTypeChangHelp::stringtoUINT(ControlStrToken[1], xpos);
						CTypeChangHelp::stringtoUINT(ControlStrToken[2], ypos);
						CTypeChangHelp::stringtoUINT(ControlStrToken[7], CtrlId);

						CSuperStatic* pStatic=NULL;
						pStatic=new CSuperStatic();
						pStatic->Create(m_hWnd, CRect(xpos, ypos, 0, 0),ControlStrToken[5], WS_CHILD | WS_VISIBLE , 0, _U_MENUorID(CtrlId));
						pStatic->initRgnSuperStatic(_StaticPath+ControlStrToken[3], _StaticPath+ControlStrToken[4], _StaticPath+ControlStrToken[6]);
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
				CString hd1= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 4, ",");
				CString strtime=_T("");
				strtime.Format(_T("헤더:%s\r\n"), hd1.GetBuffer());
				GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);
				dpoint+=4;
			}
			else if(len==32)
			{
				CString hd1= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 32, ",");
				CString strtime=_T("");
				strtime.Format(_T("헤더:%s\r\n"), hd1.GetBuffer());
				GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);
				dpoint+=32;
			}
			else if(len==100){
				CString hd= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 100, ",");
				GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)hd.GetBuffer(0), hd.GetLength(), FILE_END);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(hd);
				DlpDataParser(0, &vc_b[0]);
			}
			else if(len==119){
				CString body= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 119, ",");
				GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)body.GetBuffer(0), body.GetLength(), FILE_END);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(body);
				DlpDataParser(1, &vc_b[0]);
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
			else if(vc_b[0]=='C'&&vc_b[1]=='D'&&vc_b[2]=='F'){
				CString hd= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 100, ",");
				GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)hd.GetBuffer(0), hd.GetLength(), FILE_END);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(hd);
				DlpDataParser(0, &vc_b[0]);
				dpoint+=100;
				//좌표값
				vector<CString> _pos;
				_pos.clear();
				vector<CString> var;
				var.clear();
				int number = 1;
				CString body= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 119, ",");
				GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)body.GetBuffer(0), body.GetLength(), FILE_END);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(body);
				DlpDataParser(1, &vc_b[dpoint], &_pos, &var);
				HtmlDlg[_T("htmlPage")]->CallJSripte(_T("initmap"), var);
				HtmlDlg[_T("htmlPage")]->CallJSripte(_T("settaget"), _pos);
				dpoint+=119;
				Inputedit[2001]->SetWindowText(var[0]);
				Inputedit[2002]->SetWindowText(var[1]);
				while (vc_b[dpoint]=='T' && len>=(UINT)dpoint+119)
				{
					CString body= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 119, ",");
					GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)body.GetBuffer(0), body.GetLength(), FILE_END);
					if(CDebugDlg::Obj) CDebugDlg::Obj->Write(body);
					_pos.clear();
					DlpDataParser(1, &vc_b[dpoint], &_pos);
					HtmlDlg[_T("htmlPage")]->CallJSripte(_T("settaget"), _pos);
					dpoint+=119;
					number++;
				}
				char buffer[MAX_PATH];
				_itoa_s(number, buffer,MAX_PATH, 10);
				Inputedit[2003]->SetWindowText(buffer);
			}
			else if(len>=219){
				CString hd= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 100, ",");
				GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)hd.GetBuffer(0), hd.GetLength(), FILE_END);
				if(CDebugDlg::Obj) CDebugDlg::Obj->Write(hd);
				DlpDataParser(0, &vc_b[0]);
				dpoint+=100;
				if(vc_b[dpoint]=='T' ){
					//좌표값
					vector<CString> _pos;
					_pos.clear();
					vector<CString> var;
					var.clear();
					int number = 1;
					CString body= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 119, ",");
					GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)body.GetBuffer(0), body.GetLength(), FILE_END);
					if(CDebugDlg::Obj) CDebugDlg::Obj->Write(body);
					DlpDataParser(1, &vc_b[dpoint], &_pos, &var);
					if(var.size()==2){
						HtmlDlg[_T("htmlPage")]->CallJSripte(_T("initmap"), var);
						Inputedit[2001]->SetWindowText(var[0]);
						Inputedit[2002]->SetWindowText(var[1]);
					}
					if(_pos.size()==2)
						HtmlDlg[_T("htmlPage")]->CallJSripte(_T("settaget"), _pos);
					dpoint+=119;
					
					while (vc_b[dpoint]=='T' && len>=(UINT)dpoint+119)
					{
						CString body= CTypeChangHelp::byteToHexbyteValue((byte*)&vc_b[dpoint], 119, ",");
						GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)body.GetBuffer(0), body.GetLength(), FILE_END);
						if(CDebugDlg::Obj) CDebugDlg::Obj->Write(body);
						_pos.clear();
						DlpDataParser(1, &vc_b[dpoint], &_pos);
						if(_pos.size()==2)
							HtmlDlg[_T("htmlPage")]->CallJSripte(_T("settaget"), _pos);
						dpoint+=119;
						number++;
					}
					char buffer[MAX_PATH];
					_itoa_s(number, buffer,MAX_PATH, 10);
					Inputedit[2003]->SetWindowText(buffer);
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
					if(vc_b[dpoint]!='T')
						break;
				}
			}

			//CString hd1= CTypeChangHelp::byteToHexbyteValue((byte*)vc_b, 4, ",");
			//CString hexData = CTypeChangHelp::byteToHexbyteValue((byte*)vc_b, len, ",");
			//GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			//if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);
			//SetTimer(0, 2000, NULL);
		}break;
	case WM_SERVER_SOCKETERRORMSG:
		{
			//소켓 ID
			SOCKET socket = (SOCKET)wParam;
			//에러타입
			int retval = (int)lParam;
			if(retval == 0)
			{
				KillTimer(0);
			}else if(retval==SOCKET_ERROR)
			{
				KillTimer(0);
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
				vector<CString> var;
				var.push_back(_T("36.624034"));
				var.push_back(_T("127.384032"));
				HtmlDlg[_T("htmlPage")]->CallJSripte(_T("initmap"), var);
		    }break;
		case 1002:
			{
				vector<CString> var;
				var.push_back(_T("0.024034"));
				var.push_back(_T("0.014032"));
				HtmlDlg[_T("htmlPage")]->CallJSripte(_T("settaget"), var);
			}break;
		case 1003:
			{
				
			}break;
		case 1004:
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

int CMainDlg::DlpClientProcess(int kind, void* data)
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
			header.headerparser.receivetime.parsertime.Y=14;
			header.headerparser.receivetime.parsertime.M=5;
			header.headerparser.receivetime.parsertime.D=10;
			header.headerparser.receivetime.parsertime.hh=10;
			header.headerparser.receivetime.parsertime.mm=10;
			header.headerparser.receivetime.parsertime.ss=10;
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
			char* _targetnum = "T0001";
			memcpy(body.bodyparser.targetnum, _targetnum, strlen(_targetnum));
			//날자 시간
			sprintf_s(body.bodyparser.year.parseryear.Y,3,"%02d",14);
			sprintf_s(body.bodyparser.year.parseryear.M,3,"%02d",5);
			sprintf_s(body.bodyparser.year.parseryear.D,3,"%02d",14);
			sprintf_s(body.bodyparser.year.parseryear.hh,3,"%02d",10);
			sprintf_s(body.bodyparser.year.parseryear.mm,3,"%02d",14);
			//표적좌표
			char* _targetcoordinate = "12.1111@32.1111";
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
			char* _observatory = "T12111T32111";
			memcpy(body.bodyparser.observatory, _observatory, strlen(_observatory));
			//비고
			char* _note = "일이삼사오육칠팔구십일이삼사오육칠팔구십";
			memcpy(body.bodyparser.note, _note, strlen(_note));

			translen = sizeof(DlpBodyData);
			memcpy(data, body.body, translen);
		}break;
	}
	return translen;
}

int CMainDlg::DlpDataParser(int kind, void* data,vector<CString>* _pos,  vector<CString>* _basepos)
{
	int translen=0;
	switch (kind)
	{
	case 0:
		{
			//header 파싱
			DlpHeaderData header;
			memset(&header, 0, sizeof(DlpHeaderData));
			translen = sizeof(DlpHeaderData);
			memcpy(header.header, data, translen);

			//cdf id
			CString strtime=_T("");
			char buf[MAX_PATH];
			memset(buf, 0, MAX_PATH);
			memcpy(buf, header.headerparser.cdfid, sizeof(header.headerparser.cdfid));
			strtime.Format(_T("cdf id:>>%s\r\n"),buf);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			//날자 시간
			u_short year = htons(header.headerparser.receivetime.parsertime.Y);
			u_short Month = htons(header.headerparser.receivetime.parsertime.M);
			u_short Day = htons(header.headerparser.receivetime.parsertime.D);
			u_short hour = htons(header.headerparser.receivetime.parsertime.hh);
			u_short minute = htons(header.headerparser.receivetime.parsertime.mm);
			u_short second = htons(header.headerparser.receivetime.parsertime.ss);
			u_long msecond = htonl(header.headerparser.receivetime.parsertime.ms);
			strtime=_T("");
			strtime.Format(_T("%d년%d월%d일%d시%d분%d초%d밀리초\r\n"),year, Month, Day, hour, minute, second, msecond);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);


			//identity
			strtime=_T("");
			memset(buf, 0, MAX_PATH);
			memcpy(buf, header.headerparser.identity, sizeof(header.headerparser.identity));
			strtime.Format(_T("identity:>>%s\r\n"),buf);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			//송신부대
			strtime=_T("");
			memset(buf, 0, MAX_PATH);
			memcpy(buf, header.headerparser.transmitunit, sizeof(header.headerparser.transmitunit));
			strtime.Format(_T("송신부대:>>%s\r\n"),buf);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			//수신부대
			strtime=_T("");
			memset(buf, 0, MAX_PATH);
			memcpy(buf, header.headerparser.receiveunit, sizeof(header.headerparser.receiveunit));
			strtime.Format(_T("수신부대:>>%s\r\n"),buf);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			strtime=_T("");
			strtime.Format(_T("송신모드:%c, 데이터형식:%c, 피아식별:%c, 피아유무:%s, 경보유무:%s, 데이터처리유무:%d\r\n"),
				header.headerparser.transmitmode,
				header.headerparser.datatype, 
				header.headerparser.iff, 
				header.headerparser.iffbool?"true":"false", 
				header.headerparser.warning?"true":"false", 
				header.headerparser.dataproc
				);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			//MGRS좌표
			strtime=_T("");
			memset(buf, 0, MAX_PATH);
			memcpy(buf, header.headerparser.mgrscoordinate, sizeof(header.headerparser.mgrscoordinate));
			strtime.Format(_T("MGRS좌표:>>%s\r\n"),buf);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			//Uint Scale
			header.headerparser.unitscale='L';
			strtime=_T("");
			strtime.Format(_T("Uint Scale:%c\r\n"),	header.headerparser.unitscale);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

		}break;
	case 1:
		{
			//본문 파싱
			char buf[MAX_PATH];
			DlpBodyData body;
			memset(&body, 0, sizeof(DlpBodyData));
			translen = sizeof(DlpBodyData);
			memcpy(body.body, data, translen);

			//표적번호
			CString strtime=_T("");
			strtime.Format(_T("표적번호:>>%s\r\n"),body.bodyparser.targetnum);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			//날자 시간
			char timebuf[3];
			memset(timebuf, 0, sizeof(timebuf));
			memcpy(timebuf, body.bodyparser.year.parseryear.Y, sizeof(body.bodyparser.year.parseryear.Y));
			CString year = timebuf;
			memset(timebuf, 0, sizeof(timebuf));
			memcpy(timebuf, body.bodyparser.year.parseryear.M, sizeof(body.bodyparser.year.parseryear.M));
			CString Month = timebuf;
			memset(timebuf, 0, sizeof(timebuf));
			memcpy(timebuf, body.bodyparser.year.parseryear.D, sizeof(body.bodyparser.year.parseryear.D));
			CString Day = timebuf;
			memset(timebuf, 0, sizeof(timebuf));
			memcpy(timebuf, body.bodyparser.year.parseryear.hh, sizeof(body.bodyparser.year.parseryear.hh));
			CString hour = timebuf;
			memset(timebuf, 0, sizeof(timebuf));
			memcpy(timebuf, body.bodyparser.year.parseryear.mm, sizeof(body.bodyparser.year.parseryear.mm));
			CString minute = timebuf;
			strtime=_T("");
			strtime.Format(_T("%s년%s월%s일%s시%s분\r\n"),year, Month, Day, hour, minute);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			//표적좌표
			strtime=_T("");
			strtime.Format(_T("표적좌표:>>%s\r\n"),body.bodyparser.targetcoordinate);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);
			if(_pos){
				vector<CString> temp;
				memset(buf, 0, MAX_PATH);
				memcpy(buf, body.bodyparser.targetcoordinate, sizeof(body.bodyparser.targetcoordinate));
				CTypeChangHelp::Tokenize(buf, temp, _T("@"));
				(*_pos).push_back(temp[0]);
				(*_pos).push_back(temp[1]);
			}

			//거리
			strtime=_T("");
			strtime.Format(_T("거리:>>%s\r\n"),body.bodyparser.range);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			//방향
			strtime=_T("");
			strtime.Format(_T("방향:>>%s\r\n"),body.bodyparser.direction);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			//표적성질
			strtime=_T("");
			strtime.Format(_T("표적성질:>>%s\r\n"),body.bodyparser.targetproperty);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			//표적규모
			strtime=_T("");
			strtime.Format(_T("표적규모:>>%s\r\n"),body.bodyparser.targetscale);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			//관측소
			strtime=_T("");
			strtime.Format(_T("관측소:>>%s\r\n"),body.bodyparser.observatory);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);
			if(_basepos){
				vector<CString> temp;
				memset(buf, 0, MAX_PATH);
				memcpy(buf, &body.bodyparser.observatory[2], sizeof(body.bodyparser.observatory));
				CTypeChangHelp::Tokenize(buf, temp, _T("@"));
				(*_basepos).push_back(temp[0]);
				(*_basepos).push_back(temp[1]);
			}

			//비고
			strtime=_T("");
			strtime.Format(_T("비고:>>%s\r\n"),body.bodyparser.note);
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);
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

int CMainDlg::MFEClientProcess(int kind, void* data)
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
			char* _identity = "99999999";
			memcpy(header.headerparser.identity, _identity, strlen(_identity));
			//수신부대
			char* _receiveunit = "RECV_UNIT1";
			memcpy(header.headerparser.receiveunit, _receiveunit, strlen(_receiveunit));
			//송신부대
			char* _transmitunit = "SEND_UNIT1";
			memcpy(header.headerparser.transmitunit, _transmitunit, strlen(_transmitunit));
			//메시지형태
			header.headerparser.datakind = '4';
			//체널
			header.headerparser.channel = 'A';
			//메시지길이
			u_short convlen= 1+(107*7);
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
			char* _targetnum = "T0001";
			memcpy(body.bodyparser.targetnum, _targetnum, strlen(_targetnum));
			//날자 시간
			sprintf_s(body.bodyparser.year.parseryear.Y,3,"%02d",14);
			sprintf_s(body.bodyparser.year.parseryear.M,3,"%02d",5);
			sprintf_s(body.bodyparser.year.parseryear.D,3,"%02d",14);
			sprintf_s(body.bodyparser.year.parseryear.hh,3,"%02d",10);
			sprintf_s(body.bodyparser.year.parseryear.mm,3,"%02d",14);
			//표적좌표
			char* _targetcoordinate = "12.1111@32.1111";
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
			char* _observatory = "T12111T32111";
			memcpy(body.bodyparser.observatory, _observatory, strlen(_observatory));
			//비고
			char* _note = "일이삼사오육칠팔구십일이삼사오육칠팔구십";
			memcpy(body.bodyparser.note, _note, strlen(_note));

			translen = sizeof(MfeBodyData);
			memcpy(data, body.body, translen);
		}break;
	}
	return translen;
}