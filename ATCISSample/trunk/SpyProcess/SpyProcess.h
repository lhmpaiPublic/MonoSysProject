// Serial.h

#ifndef __SPYPROCESS_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __SPYPROCESS_B7A15A9D01DC403996FC45F7F92F52D3_H__

class CSpyProcess
{
	BOOL bFirstCheck;
	HWND hWnd;
	HANDLE hProcess;
	//
	int backupProcStatus;
public:
	CSpyProcess();
	~CSpyProcess();
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void ThreadLoopFunction(CSpyProcess* MyPointer);
	//초기화
	void initSpyProcess(HWND _hWnd);
	//상태 값에 따라 윈도우 메시지 전달
	void TransferProcessStatus(int ProcStatus);
	//프로세서 감시 세팅
	BOOL SetSpyPorcess(CString strTask);
	//프로세서 감시 세팅
	BOOL SetActiveExeSpyPorcess(LPCTSTR ex);
};

#endif//__SPYPROCESS_B7A15A9D01DC403996FC45F7F92F52D3_H__
