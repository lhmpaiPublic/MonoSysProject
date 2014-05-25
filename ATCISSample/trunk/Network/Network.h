
#ifndef __NETWORK_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __NETWORK_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include <winsock2.h>
#include <ws2bth.h>
#include <process.h>
#include <Wlanapi.h>

//======================================================//
//			전역 객체 선언
//======================================================//
//client 스래드 루프 타임
#define SOCKETCLIENTTHREAD_LOOPTIME 200
//Serve 스래드 루프 타임
#define SOCKETSERVERTHREAD_LOOPTIME 200
//=======================================================//

#define WM_SERVER_RECEIVEMSG WM_USER+5
#define WM_SERVER_SOCKETERRORMSG WM_USER+6

#define WM_CLIENT_RECEIVEMSG WM_USER+7
#define WM_CLIENT_SOCKETERRORMSG WM_USER+8
//--------------------------------------------------------------
//|
//| 프로토콜 데이터 구조체
//|
//---------------------------------------------------------------
#pragma pack(push,1)
struct baseDATA
{
	byte dwCode;
	byte typelen;
	byte dwdatalen[2];
	byte data[1];
};
#pragma pack(pop)

#include "SocketClient.h"
#include "SocketServer.h"

#endif //__NETWORK_74F736E25AB94b5dA789E4730F58F2A1_H__