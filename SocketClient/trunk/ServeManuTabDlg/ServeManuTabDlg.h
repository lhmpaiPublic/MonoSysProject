// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CServeManuTabDlg : public CDialogImpl<CServeManuTabDlg>, public CMessageFilter, public IDlgInterface
{
	//Rgn
	CRgnHandle m_hRgn;
	//Show 상태 체크
	int ShowWin;
	//창이 활성화 타임
	DWORD dwDlgActiveTime;
	//
	DWORD dwHidTime;

	CString imageloadinfo;
	CString imageload;
	BOOL aniFlag;
	DWORD aniTime;
	HWND hWnd;
	BOOL bDestoryFlag;
	UINT uCreateInfo;

	//Backgrand image
	vector<CString> strBackgrand;
	//선택 이미지
	int selectBackgrand;

	// CAtlMap static 애니메이션 목록
	typedef CAtlMap<int,CSuperStaticAnimation*> StaAniList;
	typedef CAtlMap<int,CSuperStaticAnimation*>::CPair* StaAniListPair;
	StaAniList staanilist;

	// CAtlMap static
	typedef CAtlMap<int,CSuperStatic*> StaList;
	typedef CAtlMap<int,CSuperStatic*>::CPair* StaListPair;
	StaList stalist;

	// CAtlMap static
	typedef CAtlMap<int,CSuperStaticGif*> StaGifList;
	typedef CAtlMap<int,CSuperStaticGif*>::CPair* StaGifListPair;
	StaGifList stagiflist;

public:
	enum { IDD = IDD_SERVEMENUTAGDLG };

	BEGIN_MSG_MAP(CServeManuTabDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()

	//======================================================//
	//			
	//======================================================//
// Handler prototypes (uncomment arguments if needed):
//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)
	//생성자
	CServeManuTabDlg();
	~CServeManuTabDlg();
	//초기값 설정함수
	//Dlg 종료 함수
	BOOL DlgClose();
	//Dlg 초기화 
	//======================================================//
	//			초기화
	//======================================================//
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
	BOOL OnEraseBkgnd(CDCHandle dc);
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
	//윈도우 SW_SHOW 인가
	virtual BOOL IsWindowShow();
	//파괴
	virtual void DestoryDlg();
	//모달 close
	virtual void ModalClose();
	//활성화 상태
	virtual BOOL isActive();
	//dlg 메시지
	virtual BOOL Msg(UINT uMsg, WPARAM wParam=0, LPARAM lParam=0);
};
