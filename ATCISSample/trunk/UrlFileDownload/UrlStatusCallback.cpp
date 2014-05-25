
#include "stdafx.h"
#include "UrlStatusCallback.h"
CUrlStatusCallback::CUrlStatusCallback():
callback(NULL),
mUrl(""),
dwTimeOut(INFINITE)
{
}
CUrlStatusCallback::~CUrlStatusCallback()
{
}
HRESULT CUrlStatusCallback::SetStatusCallback(IBindCallback* _callback, const CString url, DWORD timeout)
{
	callback=_callback;
	mUrl=url; dwTimeOut=timeout;
	m_cRef = 1;
	return S_OK;
}
//////////////////////////////////////////////////////////////////////////////
/// \brief 진행 상황을 알려주기 위해 인터넷 익스플로러가 호출하게 되는
/// 콜백 함수
///
/// \param ulProgress 다운로드받은 바이트 수
/// \param ulProgressMax 다운로드받아야할 전체 바이트 수
/// \param ulStatusCode 상태 코드
/// \param wszStatusText 상태 문자열
/// \return HRESULT 인터넷 익스플로러에게 알려줘야하는 결과값. 다운로드를
/// 계속해야하는 경우에는 S_OK를 반환해야하고, 중단하려면 E_ABORT를 반환해야 
/// 한다.
//////////////////////////////////////////////////////////////////////////////
HRESULT STDMETHODCALLTYPE CUrlStatusCallback::OnProgress(ULONG ulProgress, 
												ULONG ulProgressMax,
												ULONG ulStatusCode, 
												LPCWSTR wszStatusText)
{
	// 이 함수 내부에서 혹시 사용자가 중지 버튼을 눌렀다던가, 
	// 타임아웃이 되었다던가, ulStatusCode가 이상하던가 하면,
	// E_ABORT를 반환해서, 다운로드를 중단해야 한다.

	if (dwTimeOut < timeGetTime())
	{
		return E_ABORT;
	}
	// 다운로드를 중지해야하는 상황이 아니라면, 
	// ulProgress 값과, ulProgressMax 값을 이용해 
	// 프로그레스바 등을 적당히 업데이트하면 된다.
	if(callback)
	{
		if (0 != ulProgressMax)
		{
			//다운로드 중입니다
			callback->Prograsscallback(ulProgress, ulProgressMax, ulStatusCode, wszStatusText);
		}
		else
		{
			//다운로드 중입니다
		}
	}
	return S_OK;
}
HRESULT STDMETHODCALLTYPE CUrlStatusCallback::QueryInterface(
	/* [in] */ REFIID riid,
	/* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject)
{
	*ppvObject = NULL;
	if(riid==IID_IUnknown || riid == IID_IBindStatusCallback)
	{
		*ppvObject = this;
		AddRef();
		return S_OK;
	}
	return E_NOINTERFACE;
}
ULONG STDMETHODCALLTYPE CUrlStatusCallback::AddRef()
{
	return m_cRef++;
}
ULONG STDMETHODCALLTYPE CUrlStatusCallback::Release()
{
	if(--m_cRef == 0)
	{
		delete this;
		return 0;
	}
	return m_cRef;
}