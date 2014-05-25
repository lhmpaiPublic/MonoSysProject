
#include "stdAfx.h"
#include <tlhelp32.h>
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CProcApiHelp::CProcApiHelp(void)
{

}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CProcApiHelp::~CProcApiHelp(void)
{
}
//--------------------------------------------------------------
//|
//|프로세서를 죽인다
//|
//---------------------------------------------------------------
BOOL CProcApiHelp::ProcessKill(CString strProcessName)
{
	HANDLE         hProcessSnap = NULL; 
	BOOL           bRet      = FALSE; 
	PROCESSENTRY32 pe32      = {0}; 
	hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); 

	if (hProcessSnap == (HANDLE)-1) 
		return false;

	pe32.dwSize = sizeof(PROCESSENTRY32); 
	//프로세스가 메모리상에 있으면 첫번째 프로세스를 얻는다
	if (Process32First(hProcessSnap, &pe32)) 
	{ 
		BOOL          bCurrent = FALSE; 
		MODULEENTRY32 me32       = {0}; 

		do 
		{ 
			bCurrent = KillProcessModule(pe32.th32ProcessID,strProcessName);
			if(bCurrent) 
			{ 
				if(bCurrent==2)
				{
					Sleep(1000); KillProcessModule(pe32.th32ProcessID,strProcessName);
				}
				CloseHandle (hProcessSnap); 
				return TRUE;
			} 
		} 
		while (Process32Next(hProcessSnap, &pe32)); //다음 프로세스의 정보를 구하여 있으면 루프를 돈다.
	} 
	CloseHandle (hProcessSnap); 
	return FALSE;
}
//--------------------------------------------------------------
//|
//|프로세스를 죽이는 TerminateProcess
//|
//---------------------------------------------------------------
BOOL CProcApiHelp::KillProcessModule(DWORD dwPID, CString sProcessName)
{
	HANDLE        hModuleSnap = NULL; 
	MODULEENTRY32 me32        = {0}; 
	hModuleSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, dwPID); 

	if (hModuleSnap == (HANDLE)-1) 
		return (FALSE); 

	me32.dwSize = sizeof(MODULEENTRY32); 
	//해당 프로세스의 모듈리스트를 루프로 돌려서 프로세스이름과 동일하면 
	//true를 리턴한다.
	if(Module32First(hModuleSnap, &me32)) 
	{ 
		do 
		{ 
			if(me32.szModule == sProcessName)
			{
				HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, dwPID); 
				if(hProcess)
				{
					if(TerminateProcess(hProcess, 0))
					{
						ExitExe(hProcess);
						CloseHandle (hModuleSnap); 			return TRUE;
					}					
				}
				CloseHandle (hModuleSnap); 		return 2;
			} 
		} 
		while(Module32Next(hModuleSnap, &me32)); 
	} 
	CloseHandle (hModuleSnap); 
	return FALSE;
}
//--------------------------------------------------------------
//|
//|ShellExecuteEx함수로 프로그램 실행 시킨다
//|
//---------------------------------------------------------------
struct ExitParam{HANDLE hProcess; HANDLE hEvent;};
BOOL CProcApiHelp::ExitExe(HANDLE& hprocess)
{
	ExitParam pm;
	pm.hProcess=hprocess;
	pm.hEvent= CreateEvent(NULL, FALSE, FALSE, NULL);
	DWORD ThreadId=NULL;HANDLE  hThread=NULL;
	hThread = CreateThread(NULL, 0,ThreadProc, (PVOID)&pm, 0, &ThreadId);
	WaitForSingleObject(pm.hEvent,INFINITE);
	CloseHandle(hprocess); hprocess=NULL;
	return TRUE;
}
DWORD WINAPI CProcApiHelp::ThreadProc(LPVOID param)
{
	ExitParam* pm=(ExitParam*)param;
	DWORD ec=0;
	HANDLE hEvent= CreateEvent(NULL, FALSE, FALSE, NULL);
	do
	{
		WaitForSingleObject(hEvent,100);
		GetExitCodeProcess(pm->hProcess, &ec);
	}
	while ( ec == STILL_ACTIVE );
	CloseHandle(hEvent);
	SetEvent(pm->hEvent);
	return 0;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
BOOL CProcApiHelp::ExitExeProcess(CString strTask)
{
	BOOL b = FALSE;
	BOOL bContinue = TRUE;
	int nProecExe = 0;
	DWORD dwPriorityClass;
	HANDLE hProcess=NULL; 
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
				hProcess = NULL;
				hProcess = OpenProcess (PROCESS_ALL_ACCESS, FALSE, pe32.th32ProcessID); 
				dwPriorityClass = GetPriorityClass (hProcess); 

				CString Temp = pe32.szExeFile; 
				Temp.MakeUpper(); 
				strTask.MakeUpper();
				if (hProcess && Temp == strTask) 
				{ 
					b = TRUE;
					CloseHandle(hProcess);
					break; 
				} 
				CloseHandle (hProcess); 
				hProcess=NULL;
				// pe32.szExeFile에 프로세스 이름이 들어있습니다.
			} while ( Process32Next( hSnapshot, &pe32));
		}
		if(hSnapshot)
			CloseHandle(hSnapshot);
	}
	return b;
}