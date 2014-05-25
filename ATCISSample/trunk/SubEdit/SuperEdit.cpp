
#include "stdAfx.h"


//생성자
CSuperEdit::CSuperEdit(void)
{
}
//소멸자
CSuperEdit::~CSuperEdit(void)
{
}
void CSuperEdit::initEdit(HWND hWnd, CString _info, CSize* size)
{
	phWnd = hWnd;

	PathMain = _info; PathMain+=_T("\\");
	imageloadinfo=_info;imageloadinfo+=_T(".txt");

	vecFileStreamString editInfo;
	if(GAFileStream::CreateLineReadFile(imageloadinfo, editInfo))
	{
		vector<CString> Token;
		for (int i = 0; i < (int) editInfo.size(); i++)
		{
			Token.clear();
			CTypeChangHelp::Tokenize(editInfo[i].GetBuffer(0), Token);
			if(Token[0].Compare(_T("fontsize"))==0)
			{
				UINT fontsize=0;
				CTypeChangHelp::stringtoUINT(Token[1], fontsize);
				LOGFONT lf;
				memset(&lf, 0, sizeof(LOGFONT));
				lf.lfCharSet = 0x81;			// 한글 Character Set
				lf.lfHeight = fontsize;			// 20 point 크기
				strcpy_s(lf.lfFaceName, 32, _T("궁서체")); 	// 궁서체로 font setting
				m_font.CreateFontIndirect(&lf);
				SetFont(m_font, TRUE);
			}
			else if(Token[0].Compare(_T("addstyle"))==0)
			{
				UINT style=0;
				for (int i = 1; i < (int)Token.size(); i++)
				{
					if(Token[i].Compare(_T("WS_BORDER"))==0)
					{
						style|=WS_BORDER;
					}
					else if(Token[i].Compare(_T("ES_CENTER"))==0)
					{
						style|=ES_CENTER;
					}
				}
				ModifyStyle(0,style);
			}
		}
	}
	else
	{
		GetParent().PostMessage(WM_COMMAND, MAKEWPARAM(IDOK, IDOK));
	}
	if(size !=NULL)
	{
		SetWindowPos(NULL, 0,0, size->cx,size->cy,SWP_NOMOVE);
	}
}
BOOL CSuperEdit::PreTranslateMessage(MSG* pMsg)
{
	return FALSE;
}

int CSuperEdit::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	LRESULT lRet = DefWindowProc();

// 	CMessageLoop* pLoop = _Module.GetMessageLoop();
// 	ATLASSERT(pLoop != NULL);
// 	pLoop->AddMessageFilter(this);
	return lRet;
}
LRESULT CSuperEdit::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
// 	CMessageLoop* pLoop = _Module.GetMessageLoop();
// 	ATLASSERT(pLoop != NULL);
// 	pLoop->RemoveMessageFilter(this);
	return 0;
}