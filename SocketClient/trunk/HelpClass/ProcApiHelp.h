
#ifndef __PROCAPIHELP_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __PROCAPIHELP_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CProcApiHelp
{
public:
	//생성자
	CProcApiHelp(void);
	//소멸자
	~CProcApiHelp(void);
	//프로세서를 죽인다
	static BOOL ProcessKill(CString strProcessName);
	//프로세스를 실질적으로 죽이는 함수
	static BOOL KillProcessModule(DWORD dwPID, CString sProcessName);

	//실행중인 프로세서 핸들로 지금 실행상태인지 죽은 상태인지를 검사해 프로세서가 죽었으면 빠져나온다 CloseHandle를 호출하지 않아도 된다
	static BOOL ExitExe(HANDLE& hprocess);
	static DWORD WINAPI ThreadProc(LPVOID param);

	static BOOL ExitExeProcess(CString strTask);
};
#endif// __PROCAPIHELP_B7A15A9D01DC403996FC45F7F92F52D3_H__
