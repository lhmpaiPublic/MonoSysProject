// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once


class CServePopDlg : public CDialogImpl<CServePopDlg>, public CMessageFilter, public IDlgInterface
{
	CString popimage;
	HWND hWnd;
	BOOL bDestoryFlag;
	UINT uCreateInfo;

	//Backgrand image
	UINT backgrandimage;
	//======================================================//
	//			
	//======================================================//
	CMultiMediaTimer<CServePopDlg> m_Timer;
	UINT dwTimeOutContent;

	CSuperStatic pPopItem;
	CSuperStatic QRCode;
	CSuperStaticGif pGifSub;
	CSuperButton PopClose;
public:
	enum { IDD = IDD_MODALPOPDLG };

	BEGIN_MSG_MAP(CServePopDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_ID_HANDLER(IDOK, OnCloseCmd)
		COMMAND_ID_HANDLER(IDCANCEL, OnCloseCmd)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		MSG_WM_LBUTTONDBLCLK(OnLButtonDblClk)
		MSG_WM_LBUTTONDOWN(OnLButtonDown)
		COMMAND_CODE_HANDLER_EX(BN_CLICKED, OnButtonClickedEvent)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()

	CServePopDlg();
// Handler prototypes (uncomment arguments if needed):
//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)
	//Dlg 초기화 
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//======================================================//
	//			윈도우 파괴함수
	//======================================================//
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnMMTimer(UINT uID);
	//종료함수
	LRESULT OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	BOOL PreTranslateMessage(MSG* pMsg);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnMouseMove(UINT nFlags, CPoint point);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	 void OnLButtonDblClk(UINT nFlags, CPoint point);
	 //--------------------------------------------------------------
	 //|
	 //|
	 //|
	 //---------------------------------------------------------------
	 void OnLButtonDown(UINT nFlags, CPoint point);
	 //======================================================//
	 //			버튼의 클릭 메시지 받는다
	 //======================================================//
	 void OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl);

	 ////////////////////////////interface 재정의///////////////////////////////
	 //Dlg 생성초기화 함수 uid는 string dlg 생성정보
	 virtual void initDlg(UINT infouid, HWND _hWnd=NULL);
	 //Dlg 생성 초기화(이미지파일 직접로딩)
	 virtual void initDlg(LPCTSTR infoui, HWND _hWnd=NULL);
	 //Dlg Show
	 virtual void DlgShow(int nCmdShow, int _startImage=0);
	 //이미지 선택
	 virtual void ImageChange(int _ImageNum);
	 //배경 애니메이션
	 virtual void DrawAnimation();
	 //생성 타임 가져오기
	 virtual DWORD GetShowTime();
	 //파괴
	 virtual void DestoryDlg();
	 //모달 close
	 virtual void ModalClose();
	 //활성화 상태
	 virtual BOOL isActive();
	 //dlg 메시지
	 virtual BOOL Msg(UINT uMsg, WPARAM wParam=0, LPARAM lParam=0);
};
