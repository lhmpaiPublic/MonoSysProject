
#ifndef __DLGINTERFACEIMPL_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __DLGINTERFACEIMPL_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
template<class T>
class ATL_NO_VTABLE DlgInterfaceImplT
{
public:
	//Dlg 소멸자
	virtual ~DlgInterfaceImplT()
	{};
	//Dlg 생성초기화 함수 uid는 string dlg 생성정보
	void initDlg(UINT infouid, HWND _hWnd=NULL)
	{
		T *pT = static_cast<T *>(this);	// downcasting
		pT;
		ATLASSERT(pT);
		pT->initDlg(infouid, _hWnd);
	}
	//Dlg 생성 초기화(이미지파일 직접로딩)
	void initDlg(LPCTSTR infoui, HWND _hWnd=NULL)
	{
		T *pT = static_cast<T *>(this);	// downcasting
		pT;
		ATLASSERT(pT);
		pT->initDlg(infoui, _hWnd);
	}
	//Dlg Show
	void DlgShow(int nCmdShow, int _startImage=0)
	{
		T *pT = static_cast<T *>(this);	// downcasting
		pT;
		ATLASSERT(pT);
		pT->DlgShow(nCmdShow, _startImage);
	}
	//이미지 선택
	void ImageChange(int _ImageNum)
	{
		T *pT = static_cast<T *>(this);	// downcasting
		pT;
		ATLASSERT(pT);
		return pT->ImageChange(_ImageNum);
	}
	//배경 애니메이션
	void DrawAnimation()
	{
		T *pT = static_cast<T *>(this);	// downcasting
		pT;
		ATLASSERT(pT);
		pT->DrawAnimation();
	}
	//생성 타임 가져오기
	DWORD GetShowTime()
	{
		T *pT = static_cast<T *>(this);	// downcasting
		pT;
		ATLASSERT(pT);
		return pT->GetShowTime();
	}
	//파괴
	void DestoryDlg()
	{
		T *pT = static_cast<T *>(this);	// downcasting
		pT;
		ATLASSERT(pT);
		pT->DestoryDlg();
	}
	//모달 close
	void ModalClose()
	{
		T *pT = static_cast<T *>(this);	// downcasting
		pT;
		ATLASSERT(pT);
		pT->ModalClose();
	}
	//활성화 상태
	BOOL isActive()
	{
		T *pT = static_cast<T *>(this);	// downcasting
		pT;
		ATLASSERT(pT);
		return pT->isActive();
	}
	//dlg 메시지
	BOOL Msg(UINT uMsg, WPARAM wParam=0, LPARAM lParam=0)
	{
		T *pT = static_cast<T *>(this);	// downcasting
		pT;
		ATLASSERT(pT);
		return pT->Msg(uMsg, wParam=0, lParam);
	}
};

#endif //__DLGINTERFACEIMPL_74F736E25AB94b5dA789E4730F58F2A1_H__