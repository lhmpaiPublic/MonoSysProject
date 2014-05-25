
#ifndef __DLGINTERFACE_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __DLGINTERFACE_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

interface IDlgInterface
{
	//Dlg 소멸자
	virtual ~IDlgInterface(){};
	//Dlg 생성초기화 함수 uid는 string dlg 생성정보
	virtual void initDlg(UINT infouid, HWND _hWnd=NULL)=0;
	//Dlg 생성 초기화(이미지파일 직접로딩)
	virtual void initDlg(LPCTSTR infoui, HWND _hWnd=NULL)=0;
	//Dlg Show
	virtual void DlgShow(int nCmdShow, int _startImage=0)=0;
	//이미지 선택
	virtual void ImageChange(int _ImageNum)=0;
	//배경 애니메이션
	virtual void DrawAnimation()=0;
	//생성 타임 가져오기
	virtual DWORD GetShowTime()=0;
	//파괴
	virtual void DestoryDlg()=0;
	//모달 close
	virtual void ModalClose()=0;
	//활성화 상태
	virtual BOOL isActive()=0;
	//dlg 메시지
	virtual BOOL Msg(UINT uMsg, WPARAM wParam=0, LPARAM lParam=0)=0;
};

#endif //__DLGINTERFACE_74F736E25AB94b5dA789E4730F58F2A1_H__