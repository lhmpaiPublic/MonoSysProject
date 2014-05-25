
#include "stdafx.h"
#define DEFAULTPORT 9000
#define DEFAULTIP _T("127.0.0.1")
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CSocketClient::CSocketClient():
sock(INVALID_SOCKET),
ConnectPort(DEFAULTPORT),
ConnectIP(DEFAULTIP)
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CSocketClient::~CSocketClient()
{
	ReleaseClient();
}
//--------------------------------------------------------------
//|
//|객체 초기화 함수
//|
//---------------------------------------------------------------
// #include <BluetoothAPIs.h>
// BOOL __stdcall callback(ULONG uAttribId, LPBYTE pValueStream, ULONG cbStreamSize, LPVOID pvParam)
// {
// 	SDP_ELEMENT_DATA element;
// 	if(ERROR_SUCCESS != BluetoothSdpGetElementData(pValueStream, cbStreamSize, & element))
// 	{
// 		return false;
// 	}
// 	return true;
// }
BOOL CSocketClient::initClient(HWND _hwnd, CString _ip, UINT _port)
{
	BOOL b=FALSE;

	//========================================
	// 디버그 출력 클래스
	//========================================
	hWndp = _hwnd;
	//클라이언트 접속 IP
	ConnectIP = _ip;
	//클라이언트 접속 Port
	ConnectPort = _port;
	//서버 접속
	ServerConnect(_port, _ip);
	//스래드 생성
	SocketClientThread.Create(ThreadProcess, (LPVOID)this);
	return b;
}
//--------------------------------------------------------------
//|
//|사용중인 객체를 메모리에서 제거한다
//|
//---------------------------------------------------------------
void CSocketClient::ReleaseClient()
{
	if(sock!= INVALID_SOCKET)
	{
		closesocket(sock); sock=INVALID_SOCKET;
	}
	WSACleanup();
	SocketClientThread.Release();
}
int CSocketClient::recvn(SOCKET s, char *buf, int len, int flags, BOOL bfull)
{
	int received;
	char *ptr = &buf[0];
	int left = len;
	while(left>0)
	{
		received = recv(s, ptr, left, flags);
		if(received==SOCKET_ERROR)
			return SOCKET_ERROR;
		else if(received ==0)
		{
			if(!bfull)
				break;
		}
		left-=received;
		ptr+= received;
	}
	return (len-left);
}

void CSocketClient::ClientMain(CSocketClient *_socketclient)
{
	int retval;
	//송수신 임시버퍼
	byte tempbuf[BUFFSIZE_4096];
	UINT tempbuflen=BUFFSIZE_4096;
	while(_socketclient->SocketClientThread.IsRunning(SOCKETCLIENTTHREAD_LOOPTIME))
	{
		retval = recv(sock, (char*)tempbuf, tempbuflen, 0);
		if(retval == SOCKET_ERROR)
		{
			_socketclient->SocketErrorMessage(_socketclient->sock, retval);
			break;
		}
		else if(retval == 0)
		{
			_socketclient->SocketErrorMessage(_socketclient->sock, retval);
			break;
		}
		else{
			_socketclient->TransferClientMessage(_socketclient->sock, tempbuf, retval);
		}
	}
	_socketclient->SocketClientThread.ThreadCloseEvent();
}
BOOL CSocketClient::SendData(char* data, UINT datalen)
{
	int retval;
	retval = send(sock, data, datalen,0);
	return retval==datalen;
}
BOOL CSocketClient::ServerConnect(u_short _port, CString _ip)
{
	int retval;
	//윈속 초기화
	WSADATA wsa;
	if(WSAStartup(MAKEWORD(2,2),&wsa) !=0)
		return FALSE;
	//socket()
	sock = socket(AF_INET, SOCK_STREAM,0);
	if(sock == INVALID_SOCKET)
	{
		return FALSE;
	}
	//connect()
	SOCKADDR_IN serveraddr;
	serveraddr.sin_family = AF_INET;
	serveraddr.sin_port = htons(ConnectPort);
	serveraddr.sin_addr.s_addr = inet_addr(ConnectIP);
	retval = connect(sock, (SOCKADDR*)&serveraddr, sizeof(serveraddr));
	if(retval==SOCKET_ERROR)
	{
		int error = WSAGetLastError();
		closesocket(sock); sock=INVALID_SOCKET;
		WSACleanup();
		MessageBox(NULL, "서버접속에 실패했습니다", "확인", MB_OK);
		return FALSE;
	}
	else
	{
		//if(CDebugDlg::Obj) CDebugDlg::Obj->Write("Send 준비상태");
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CSocketClient::ThreadProcess(LPVOID lpArg)
{
	CSocketClient *socketclient = (CSocketClient *)lpArg;
	socketclient->ClientMain(socketclient);
	return 0;
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CSocketClient::TransferClientMessage(SOCKET _clientsocket, byte* str, int len)
{

	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], str, len);
	PostMessage(hWndp, WM_CLIENT_RECEIVEMSG,_clientsocket,(LPARAM)data);
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CSocketClient::SocketErrorMessage(SOCKET _clientsocket, UINT type)
{
	PostMessage(hWndp, WM_CLIENT_SOCKETERRORMSG,_clientsocket,(LPARAM)type);
}