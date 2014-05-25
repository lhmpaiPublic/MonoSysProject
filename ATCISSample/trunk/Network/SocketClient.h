
#ifndef __SOCKETECLIENT_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __SOCKETECLIENT_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CSocketClient
{
	HWND hWndp;
	//
	CThread SocketClientThread;
	//접속 IP
	CString ConnectIP;
	//접속 Port
	u_short ConnectPort;
	SOCKET sock;
public:
	//생성자
	CSocketClient();
	//소멸자
	~CSocketClient();
//======================================================//
//			일반함수 선언
//======================================================//
	int recvn(SOCKET s, char *buf, int len, int flags, BOOL bfull=FALSE);
	void ClientMain(CSocketClient *_socketclient);
	//thread 함수
	static DWORD WINAPI ThreadProcess(LPVOID lpArg);
//=======================================================//
//			객체 포인터 변수
//======================================================//

//=======================================================//
//			멤버변수 선언
//======================================================//
//======================================================//
//			
//======================================================//
	void ReleaseClient();
	BOOL initClient(HWND _hwnd, CString _ip, UINT _port);
	BOOL ServerConnect(u_short _port, CString _ip);
	BOOL SendData(char* data, UINT datalen);

	//수신메시지 처리 호출
	void TransferClientMessage(SOCKET _clientsocket, byte* str, int len);
	//수신 에러메시지 처리 호출
	void SocketErrorMessage(SOCKET _clientsocket, UINT type);
//=======================================================//
};
#endif// __SOCKETECLIENT_74F736E25AB94b5dA789E4730F58F2A1_H__
