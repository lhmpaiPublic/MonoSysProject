
#ifndef __SUPEREDIT_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __SUPEREDIT_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CSuperEdit : public CWindowImpl<CSuperEdit, CEdit>
	,public CEditCommands<CSuperEdit>
{

	HWND phWnd;
	CFont m_font;
	CString text;
	//Edit info file
	CString PathMain;
	CString imageloadinfo;
public:
	DECLARE_WND_SUPERCLASS(_T("SuperEdit"), CEdit::GetWndClassName())
	BEGIN_MSG_MAP_EX(CSuperEdit)
		MSG_WM_CREATE(OnCreate)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		CHAIN_MSG_MAP_ALT(CEditCommands<CSuperEdit>, 1)
		//DEFAULT_REFLECTION_HANDLER()
		END_MSG_MAP()
	//생성자
	CSuperEdit(void);
	//소멸자
	~CSuperEdit(void);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//에이트 설정 초기화 함수
	void initEdit(HWND hWnd, CString _info, CSize* size=NULL);
	int OnCreate(LPCREATESTRUCT lpCreateStruct);
};
#endif// __SUPEREDIT_B7A15A9D01DC403996FC45F7F92F52D3_H__
