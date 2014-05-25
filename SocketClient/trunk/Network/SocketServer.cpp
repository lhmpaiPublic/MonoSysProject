
#include "stdafx.h"
#define DEFAULTPORT 9000
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CSocketServer::CSocketServer():
sock(INVALID_SOCKET)
,ServerIp(_T(""))
,ServerPort(DEFAULTPORT)
,bActive(FALSE)
,SocketServerThread(NULL)
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CSocketServer::~CSocketServer()
{
	ReleaseServer();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CSocketServer::initServer(HWND _hwnd, UINT port)
{
	BOOL b=FALSE;
	//========================================
	// 부모 클래스
	//========================================
	hWndp = _hwnd;
	//
	ServerPort = port;
	//스래드 생성
	SocketServerThread.Create(ServerThreadProcess, (LPVOID)this);
	//

	return b;
}
//--------------------------------------------------------------
//|
//|Local ip
//|
//---------------------------------------------------------------
//
CString CSocketServer::GetLocalIp()
{
	return ServerIp;
}
//--------------------------------------------------------------
//|
//|사용중인 객체를 메모리에서 제거한다
//|
//---------------------------------------------------------------
void CSocketServer::ReleaseServer()
{
	if(sock!= INVALID_SOCKET)
	{
		closesocket(sock); sock=INVALID_SOCKET;
	}
	WSACleanup();
	//클라이언트 접속정보 삭제
	DeleteClientDataAll();
	//서버 스래드 종료
	SocketServerThread.Release();
}

void CSocketServer::ServerMain(CSocketServer *_socketserver)
{
	while(_socketserver->SocketServerThread.IsRunning(SOCKETSERVERTHREAD_LOOPTIME))
	{
		SOCKADDR_IN serveraddr;
		int addrlen = sizeof(serveraddr);
		SOCKET _clientsocket = 0;
		_clientsocket = accept(_socketserver->GetServerSocket(), (SOCKADDR*)&serveraddr, &addrlen);
		if(_clientsocket != INVALID_SOCKET)
		{
			COleDateTime dateTime;
			dateTime = COleDateTime::GetCurrentTime();
			CString strtime=_T("");
			strtime.Format(_T("ACCEPT:%s,%d>> 날짜 : %d-%02d-%02d, 시간 : %02d시 %02d분\r\n"),inet_ntoa(serveraddr.sin_addr), serveraddr.sin_port, dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute());
			GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
			if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

			//접속 클라이언트
			CSocketServer::ClientSocketInfo* clientinfo = _socketserver->AddClientData(_clientsocket, _socketserver, inet_ntoa(serveraddr.sin_addr), serveraddr.sin_port);
		}
		else
		{
			_socketserver->SocketServerThread.ExitThreadLooop();
			break;
		}
	}
	_socketserver->SocketServerThread.ThreadCloseEvent();

}
BOOL CSocketServer::SendData(SOCKET _clientsock, char* data, UINT datalen)
{
	int retval;
	retval = send(_clientsock, data, datalen,0);
	if(retval != SOCKET_ERROR)
	{
	}
	return retval==datalen;
}
BOOL CSocketServer::CreateServer()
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
	//bind()
	SOCKADDR_IN serveraddr;
	serveraddr.sin_family = AF_INET;
	serveraddr.sin_addr.s_addr = htons(INADDR_ANY);
	serveraddr.sin_port = htons(ServerPort);

	HOSTENT *phostnet;
	char myaddr[MAX_PATH];
	memset(myaddr, 0, MAX_PATH);
	gethostname(myaddr, sizeof(myaddr));
	phostnet = gethostbyname(myaddr);
	ServerIp = inet_ntoa(*(in_addr*)*phostnet->h_addr_list);

	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	CString strtime=_T("");
	strtime.Format(_T("IP:%s,PORT:%d>> 날짜 : %d-%02d-%02d, 시간 : %02d시 %02d분\r\n"),ServerIp, ServerPort, dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute());
	GAFileStream::CreateWriteFile(_T("NetworkString.txt"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);

	if(CDebugDlg::Obj) CDebugDlg::Obj->Write(strtime);

	retval = bind(sock, (SOCKADDR*)&serveraddr, sizeof(serveraddr));
	if(retval==SOCKET_ERROR)
	{
		closesocket(sock); sock=INVALID_SOCKET;
		WSACleanup();
		MessageBox(NULL, "서버 bind 실패", "확인", MB_OK);
		return FALSE;
	}
	retval = listen(sock, 1);
	if(retval==SOCKET_ERROR)
	{
		closesocket(sock); sock=INVALID_SOCKET;
		WSACleanup();
		MessageBox(NULL, "서버 listen 실패", "확인", MB_OK);
		return FALSE;
	}
	else
	{
		if(CDebugDlg::Obj) CDebugDlg::Obj->Write("서버 준비상태");
	}
	return TRUE;

}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
SOCKET CSocketServer::GetServerSocket()
{
	return sock;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CSocketServer::ServerThreadProcess(LPVOID lpArg)
{
	CSocketServer *socketserver = (CSocketServer *)lpArg;
	//서버 생성
	if(socketserver->CreateServer())
	{
		//서버 통신
		socketserver->ServerMain(socketserver);
	}
	socketserver->SocketServerThread.ThreadCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CSocketServer::ClientThreadProcess(LPVOID lpArg)
{
	//ClientSocketInfo
	ClientSocketInfo* clientinfo = (ClientSocketInfo*)lpArg;
	clientinfo->Object->ClientMain(clientinfo);
	return 0;
}
void CSocketServer::ClientMain(ClientSocketInfo* _clientinfo)
{
	//송수신 임시버퍼
	byte tempbuf[BUFFSIZE_4096];
	UINT tempbuflen=BUFFSIZE_4096;
	int retval;
	while(_clientinfo->SocketClientThread.IsRunning(SOCKETSERVERTHREAD_LOOPTIME))
	{
		retval=0;
		memset(tempbuf, 0x00, BUFFSIZE_4096);
		retval = recv(_clientinfo->socket,(char*)tempbuf, tempbuflen, 0);
		if(retval == SOCKET_ERROR)
		{
			_clientinfo->Object->SocketErrorMessage(_clientinfo->socket, retval);
			break;
		}
		else if(retval == 0)
		{
			_clientinfo->Object->SocketErrorMessage(_clientinfo->socket, retval);
			break;
		}
		else
		{
			_clientinfo->Object->TransferClientMessage(_clientinfo->socket, tempbuf, retval);
		}
	}
	_clientinfo->SocketClientThread.ThreadCloseEvent();
	//접속 클라이언트 삭제
	if(_clientinfo->socket)
	{
		_clientinfo->Object->DeleteClientData(_clientinfo->socket);
	}
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CSocketServer::TransferClientMessage(SOCKET _clientsocket, byte* str, int len)
{
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], str, len);
	PostMessage(hWndp, WM_SERVER_RECEIVEMSG,_clientsocket,(LPARAM)data);
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CSocketServer::SocketErrorMessage(SOCKET _clientsocket, UINT type)
{
	PostMessage(hWndp, WM_SERVER_SOCKETERRORMSG,_clientsocket,(LPARAM)type);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
CSocketServer::ClientSocketInfo* CSocketServer::AddClientData(SOCKET _socket, CSocketServer* _Object, CString _ip, UINT _port)
{
	if(clientsocketlist.Lookup(_socket)==NULL)
	{
		ClientSocketInfo* dt=NULL;
		dt=new ClientSocketInfo();
		clientsocketlist[_socket]=dt;
		dt->Object=_Object;
		dt->socket=_socket;
		dt->ServerIp=_ip;
		dt->ServerPort=_port;
		//스래드 생성
		dt->SocketClientThread.Create(ClientThreadProcess, (LPVOID)dt);
		return dt;
	}

	return NULL;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CSocketServer::DeleteClientData(SOCKET _socket)
{
	if(clientsocketlist.IsEmpty()) return FALSE;
	BOOL b=FALSE;
	ClientSocketPair socketpair = NULL;
	if(socketpair = clientsocketlist.Lookup(_socket))
	{
		closesocket(socketpair->m_value->socket); socketpair->m_value->socket=0;
		delete socketpair->m_value; socketpair->m_value=NULL;
		socketpair->m_value=NULL;
		//메모리 해제
		clientsocketlist.RemoveKey(_socket);

			b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CSocketServer::DeleteClientDataAll()
{
	if(clientsocketlist.IsEmpty()) return FALSE;
	POSITION pos = clientsocketlist.GetStartPosition();
	while (pos)
	{
		ClientSocketPair socketpair = NULL;
		socketpair = clientsocketlist.GetNext(pos);
		closesocket(socketpair->m_value->socket);socketpair->m_value->socket=0;
		delete socketpair->m_value;
		socketpair->m_value=NULL;
	}
	//리스트에서 모두 삭제
	clientsocketlist.RemoveAll();
	return TRUE;
}