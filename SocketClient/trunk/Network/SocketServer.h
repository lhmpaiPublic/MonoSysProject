
#ifndef __SOCKETESERVER_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __SOCKETESERVER_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CSocketServer
{
	HWND hWndp;
	//
	CThread SocketServerThread;
	//
	CString ServerIp;
	//
	BOOL bActive;
	//
	UINT ServerPort;
public:
	//생성자
	CSocketServer();
	//소멸자
	~CSocketServer();
//======================================================//
//			서버 소켓 쓰래드
//======================================================//
	void ServerMain(CSocketServer *_socketserver);
	//thread 함수
	static DWORD WINAPI ServerThreadProcess(LPVOID lpArg);
//=======================================================//
//======================================================//
//			클라이언트 소켓 쓰래드
//======================================================//
	typedef struct _ClientSocketInfo{
		CSocketServer* Object;
		SOCKET socket;
		CThread SocketClientThread;      
		CString ServerIp;    
		UINT ServerPort;     	
	}ClientSocketInfo;
	void ClientMain(_ClientSocketInfo* _clientinfo);
	//thread 함수
	static DWORD WINAPI ClientThreadProcess(LPVOID lpArg);
	// CAtlMap 버튼 목록
	typedef CAtlMap<SOCKET,ClientSocketInfo*> ClientSocket;
	typedef CAtlMap<SOCKET,ClientSocketInfo*>::CPair* ClientSocketPair;
	ClientSocket clientsocketlist;
	ClientSocketInfo* AddClientData(SOCKET _socket, CSocketServer* _Object, CString _ip, UINT _port);
	BOOL DeleteClientData(SOCKET _socket);
	BOOL DeleteClientDataAll();
//=======================================================//
//			객체 포인터 변수
//======================================================//

//=======================================================//
//			멤버변수 선언
//======================================================//
	SOCKET sock;
	//포트
	u_short port;
	//사용내역 조회 구조체
//======================================================//
//			
//======================================================//
	void ReleaseServer();
	BOOL initServer(HWND _hwnd, UINT port);
	BOOL CreateServer();
	BOOL SendData(SOCKET _clientsock, char* data, UINT datalen);
//=======================================================//

	SOCKET GetServerSocket();
	void SetClientSocket(SOCKET _clientsock);
	//
	void TransferClientMessage(SOCKET _clientsocket, byte* str, int len);
	//
	void SocketErrorMessage(SOCKET _clientsocket, UINT type);
	//
	CString GetLocalIp();
};
#endif// __SOCKETESERVER_74F736E25AB94b5dA789E4730F58F2A1_H__
