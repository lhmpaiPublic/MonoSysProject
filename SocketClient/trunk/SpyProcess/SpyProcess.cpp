
#include "stdafx.h"
#include "SpyProcess.h"
#include <tlhelp32.h>
#define SPYTHREAD_LOOPTIME 1000
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
CSpyProcess::CSpyProcess():
hWnd(NULL)
,hProcess(NULL)
,bFirstCheck(TRUE)
,backupProcStatus(-1)
{
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
CSpyProcess::~CSpyProcess()
{
	//프로세서  핸들 메모리 해제
	if(hProcess)
	{
		CloseHandle(hProcess ); hProcess = NULL;
	}
}
//--------------------------------------------------------------
//|
//| 초기화
//|
//---------------------------------------------------------------
void CSpyProcess::initSpyProcess(HWND _hWnd)
{
	//상태를 전송받을 윈도우 핸들 저장
	hWnd = _hWnd;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CSpyProcess::ThreadLoopFunction(CSpyProcess* MyPointer)
{
	if(MyPointer->hProcess!=NULL)
	{
		DWORD ec=0;
		int _ProcStatus=-1;
		GetExitCodeProcess(MyPointer->hProcess, &ec);
		if( ec == STILL_ACTIVE )
		{
			_ProcStatus=0;
		}
		else
		{
			_ProcStatus=1;
			MyPointer->hProcess=NULL;
		}
		if(backupProcStatus!=_ProcStatus)
		{
			MyPointer->TransferProcessStatus(_ProcStatus);
		}
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CSpyProcess::TransferProcessStatus(int ProcStatus)
{
	backupProcStatus=ProcStatus;
	switch (ProcStatus)
	{
	case 0:
	case 1:
		{
			PostMessage(hWnd, WM_ACTIVEEXEMSG, ProcStatus, 0);
		}break;
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CSpyProcess::SetSpyPorcess(CString strTask)
{
	//프로세서  핸들 메모리 해제
	if(hProcess)
	{
		CloseHandle(hProcess ); hProcess = NULL;
	}
	BOOL b = FALSE;
	BOOL bContinue = TRUE;
	int nProecExe = 0;
	HANDLE _hProcess=NULL; 
	PROCESSENTRY32 pe32;
	while (bContinue)
	{
		HANDLE hSnapshot = CreateToolhelp32Snapshot( TH32CS_SNAPPROCESS, 0);
		if (hSnapshot == INVALID_HANDLE_VALUE) 
		{
			Sleep(1000);	continue; 
		}
		pe32.dwSize = sizeof( pe32 );
		if( Process32First( hSnapshot, &pe32))
		{
			bContinue=FALSE;
			do
			{
				_hProcess = NULL;
				_hProcess = OpenProcess (PROCESS_ALL_ACCESS, FALSE, pe32.th32ProcessID); 

				CString Temp = pe32.szExeFile; 
				Temp.MakeUpper(); 
				strTask.MakeUpper();
				if (_hProcess && Temp == strTask) 
				{ 
					b = TRUE;
					hProcess = _hProcess;
					b = TRUE;
					break; 
				} 
				CloseHandle (_hProcess); 
				_hProcess=NULL;
				// pe32.szExeFile에 프로세스 이름이 들어있습니다.
			} while ( Process32Next( hSnapshot, &pe32));
		}
		if(hSnapshot)
			CloseHandle(hSnapshot);
	}
	return b;
}
BOOL CSpyProcess::SetActiveExeSpyPorcess(LPCTSTR ex)
{
	//프로세서  핸들 메모리 해제
	if(hProcess)
	{
		CloseHandle(hProcess ); hProcess = NULL;
	}

	CString strexe = ex;
	int index = strexe.ReverseFind('\\');
	CString exeName = strexe.Mid(index+1);
	BOOL b=FALSE;
	if(SetSpyPorcess(exeName))
	{
		b=TRUE;
	}
	else
	{
		//새로운 프로세서 감시
		PROCESS_INFORMATION pi;
		STARTUPINFO siStartupInfo; 
		memset(&siStartupInfo, 0, sizeof(STARTUPINFO));
		memset(&pi, 0, sizeof(PROCESS_INFORMATION));
		siStartupInfo.cb = sizeof(siStartupInfo);
		DWORD dwCreationFlags = 0;
		BOOL b=CreateProcess(ex, _T(""), NULL, NULL, FALSE, dwCreationFlags, NULL,NULL, &siStartupInfo, &pi);
		if(b) 
		{
			if(pi.hProcess)
			{
				hProcess =  pi.hProcess;
			}
			if(pi.hThread)
				CloseHandle( pi.hThread );
		}
	}
	return b;
}