
#include "stdafx.h"
#include <GdiPlus.h>
#include "config.h"
#include "bitstream.h"
#include "rscode.h"
#include "qrinput.h"
#include "qrencoder.h"
#include "qrspec.h"
#include "QRCode.h"
#include <atlstr.h>

// QR code 관련
static int casesensitive = 1;
static int eightbit = 0;
static int version = 0;
static int size = 10;
static int margin = 4;
static int structured = 0;
static QRecLevel level = QR_ECLEVEL_L;
static QRencodeMode hint = QR_MODE_8;

#define SIMPLE_BMP _T("image/bmp")
#define SIMPLE_JPG _T("image/jpeg")
#define SIMPLE_PNG _T("image/png")
#define SIMPLE_TIF _T("image/tiff")

CQRCode::CQRCode():
QRSizeSet(10)
{
}
CQRCode::~CQRCode()
{
}
void CQRCode::init()
{
}
void CQRCode::encode(const char *intext, CBitmapHandle& bit)
{
	int intextlen = strlen(intext);
	if(intextlen > 60)
		QRSizeSet = 8;
	else if(intextlen > 30)
		QRSizeSet = 10;
	else
		QRSizeSet = 12;
	QRcode *code = NULL;
	if(eightbit) {
		code = QRcode_encodeString8bit(intext, version, level);
	} else {
		code = QRcode_encodeString(intext, version, level, hint, casesensitive);
	}
	//writeImage(code, _T("bbbb.png"));
	GetBitmapImage(code, bit);
	QRcode_free(code);
}
int CQRCode::writeImage(QRcode *qrcode, const char *outfile)
{
	int nStride = ((((qrcode->width*size * 24) + 31) & ~31) >> 3);

	BITMAPINFO Bi; 
	memset(&Bi.bmiHeader, 0, sizeof(BITMAPINFOHEADER)); 
	Bi.bmiHeader.biSize                 = sizeof(BITMAPINFOHEADER);
	Bi.bmiHeader.biWidth                = qrcode->width * size;
	Bi.bmiHeader.biHeight               = qrcode->width * size; 
	Bi.bmiHeader.biPlanes               = 1;
	Bi.bmiHeader.biBitCount             = 24;
	Bi.bmiHeader.biCompression		    = BI_RGB;
	Bi.bmiHeader.biSizeImage            = nStride * Bi.bmiHeader.biHeight;

	BITMAPFILEHEADER Bfh;
	memset(&Bfh, 0, sizeof(BITMAPFILEHEADER));
	Bfh.bfType = 0x4d42;//bitmap 정의값. 항상 이 값이어야 한다
	Bfh.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
	Bfh.bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + Bi.bmiHeader.biSizeImage;

	BYTE *pBuf = new BYTE[Bfh.bfSize];
	if(!pBuf)
		return 1;
	/////////////////////////////////////////////////////////////////////////////////////////////////////
	//헤더를 채운다
	memcpy(pBuf, &Bfh, sizeof(BITMAPFILEHEADER));
	memcpy(pBuf + sizeof(BITMAPFILEHEADER), &Bi, sizeof(BITMAPINFOHEADER));
	/////////////////////////////////////////////////////////////////////////////////////////////////////
	//이미지 데이터(raster)를 채운다
	BYTE *lpData = &pBuf[Bfh.bfSize];

	unsigned char *p = qrcode->data;
	for (int y = 0; y < qrcode->width; y++) 
	{ 
		lpData -= nStride; 
		for (int x = 0; x < qrcode->width; x++) 
		{ 
			BYTE clr; 
			if ((BYTE)0x01 & (*p)) 
				clr = (BYTE)0x00;
			else 
				clr = (BYTE)0xff; 

			for (int i = 0; i < 3 * size; i++) 
			{ 
				*(lpData + i + x * size * 3) = clr; 
			} 
			p++; 
		} 
		for (int yy = 0; yy < size-1; yy++) 
		{ 
			memcpy(lpData-nStride, lpData, nStride); 
			lpData -= nStride; 
		} 
	} 
	SaveImageData(pBuf, Bfh.bfSize, CA2T(outfile));
	/////////////////////////////////////////////////////////////////////////////////////////////////////
	delete[] pBuf;
	pBuf = NULL;

	return 0;
}
int CQRCode::GetBitmapImage(QRcode *qrcode, CBitmapHandle& bit)
{
	int nStride = ((((qrcode->width*QRSizeSet * 24) + 31) & ~31) >> 3);

	BITMAPINFO Bi; 
	memset(&Bi.bmiHeader, 0, sizeof(BITMAPINFOHEADER)); 
	Bi.bmiHeader.biSize                 = sizeof(BITMAPINFOHEADER);
	Bi.bmiHeader.biWidth                = qrcode->width * QRSizeSet;
	Bi.bmiHeader.biHeight               = qrcode->width * QRSizeSet; 
	Bi.bmiHeader.biPlanes               = 1;
	Bi.bmiHeader.biBitCount             = 24;
	Bi.bmiHeader.biCompression		    = BI_RGB;
	Bi.bmiHeader.biSizeImage            = nStride * Bi.bmiHeader.biHeight;

	BITMAPFILEHEADER Bfh;
	memset(&Bfh, 0, sizeof(BITMAPFILEHEADER));
	Bfh.bfType = 0x4d42;//bitmap 정의값. 항상 이 값이어야 한다
	Bfh.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
	Bfh.bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + Bi.bmiHeader.biSizeImage;

	BYTE *pBuf = new BYTE[Bfh.bfSize];
	if(!pBuf)
		return 1;
	/////////////////////////////////////////////////////////////////////////////////////////////////////
	//헤더를 채운다
	memcpy(pBuf, &Bfh, sizeof(BITMAPFILEHEADER));
	memcpy(pBuf + sizeof(BITMAPFILEHEADER), &Bi, sizeof(BITMAPINFOHEADER));
	/////////////////////////////////////////////////////////////////////////////////////////////////////
	//이미지 데이터(raster)를 채운다
	BYTE *lpData = &pBuf[Bfh.bfSize];

	unsigned char *p = qrcode->data;
	for (int y = 0; y < qrcode->width; y++) 
	{ 
		lpData -= nStride; 
		for (int x = 0; x < qrcode->width; x++) 
		{ 
			BYTE clr; 
			if ((BYTE)0x01 & (*p)) 
				clr = (BYTE)0x00;
			else 
				clr = (BYTE)0xff; 

			for (int i = 0; i < 3 * QRSizeSet; i++) 
			{ 
				*(lpData + i + x * QRSizeSet * 3) = clr; 
			} 
			p++; 
		} 
		for (int yy = 0; yy < QRSizeSet-1; yy++) 
		{ 
			memcpy(lpData-nStride, lpData, nStride); 
			lpData -= nStride; 
		} 
	} 
	GetBitmapHandle(pBuf, Bfh.bfSize, bit);
	/////////////////////////////////////////////////////////////////////////////////////////////////////
	delete[] pBuf;
	pBuf = NULL;

	return 0;
}
//확장자에 따른 이미지 형태를 구한다
CString CQRCode::GetImageType(CString strImageName)
{
	strImageName.MakeReverse();
	int nPos = strImageName.Find(_T("."));
	if(nPos < 0)
		return SIMPLE_BMP;

	CString strExtension = strImageName.Left(nPos).MakeReverse().MakeLower();

	if(strExtension == _T("bmp"))
		return SIMPLE_BMP;
	else if(strExtension == _T("jpg"))
		return SIMPLE_JPG;
	else if(strExtension == _T("png"))
		return SIMPLE_PNG;
	else if(strExtension == _T("tif"))
		return SIMPLE_TIF;
	else
		return SIMPLE_BMP;
}
//format은 "image/jpeg", "image/bmp", "image/gif", "image/tiff", "image/png" 중 1나
int CQRCode::GetEncoderClsid(CString format/*IN*/, CLSID* pClsid/*OUT*/)
{
	UINT  num = 0;          // 이미지 인코더의 개수
	UINT  size = 0;         // 이미지 인코더 배열의 바이트 크기 

	ImageCodecInfo* pImageCodecInfo = NULL;
	GetImageEncodersSize(&num, &size);

	if(size == 0)
		return -1;  //실패

	pImageCodecInfo = (ImageCodecInfo*)(malloc(size));

	if(pImageCodecInfo == NULL)
		return -1;  //실패

	GetImageEncoders(num, size, pImageCodecInfo);//이미지 인코더 정보를 구함

	LPWSTR szUniStr;
	// 유니코드로 변환 전 return 되는 길이얻기
	int nLen = MultiByteToWideChar(CP_ACP, 0, format.GetBuffer(0), -1, NULL, NULL);
	nLen = nLen * sizeof(WCHAR);
	szUniStr = (LPWSTR)malloc(nLen+2);// 메모리를 할당한다.
	memset(szUniStr,0,nLen+2);
	// 이제 변환을 수행한다.
	MultiByteToWideChar(CP_ACP, 0, format.GetBuffer(0), -1, szUniStr, nLen);
	for(UINT j = 0; j < num; ++j)
	{
		if (wcscmp(pImageCodecInfo[j].MimeType, szUniStr) == 0)//사용자가 요구한 그래픽 형태와 일치하면
		{
			*pClsid = pImageCodecInfo[j].Clsid;//코덱아이디값 설정
			free(pImageCodecInfo);
			return j;  //성공
		}    
	}
	delete szUniStr;
	free(pImageCodecInfo);//해제
	return -1;  //실패
}
//헤더포함한 이미지 데이터 포맷을 변경하여 파일로 저장
BOOL CQRCode::SaveImageData(const BYTE* pImageData, const int nDataLen, LPCTSTR pszOutputFileName)
{
	CComPtr<IStream> pStream = NULL;
	CComPtr<IStorage> pIStorage = NULL;
	ULONG uWrite = 0;
	HRESULT hr;
	Status stat = Ok;
	///////////////////////////////////////////////////////////////////////
	//1. 데이터를 저장하기 위한 stream 파일 생성
	//저장공간 생성
	hr = StgCreateDocfile(
		NULL,
		STGM_READWRITE|STGM_CREATE|STGM_SHARE_EXCLUSIVE,
		0,
		&pIStorage);

	if(FAILED(hr))
		return NULL;

	//stream 생성
	hr = pIStorage->CreateStream(
		(OLECHAR*)_T("ImageData"), //stream 이름(필수인자)
		STGM_READWRITE|STGM_SHARE_EXCLUSIVE,
		0,
		0,
		&pStream);

	if(FAILED(hr))
		return NULL;
	///////////////////////////////////////////////////////////////////////
	//2.
	hr = pStream->Write(pImageData, nDataLen, &uWrite);//Byte형 비트맵 데이터를 stream에 저장
	if(FAILED(hr))
		return FALSE;
	///////////////////////////////////////////////////////////////////////
	//3.
	Gdiplus::Image gImage(pStream);

	CString strFormat = GetImageType(pszOutputFileName);

	CLSID ClsId;
	GetEncoderClsid(strFormat, &ClsId);

	LPWSTR szUniStr;
	// 유니코드로 변환 전 return 되는 길이얻기
	int nLen = MultiByteToWideChar(CP_ACP, 0, pszOutputFileName, -1, NULL, NULL);
	nLen = nLen * sizeof(WCHAR);
	szUniStr = (LPWSTR)malloc(nLen+2);// 메모리를 할당한다.
	memset(szUniStr,0,nLen+2);
	// 이제 변환을 수행한다.
	MultiByteToWideChar(CP_ACP, 0, pszOutputFileName, -1, szUniStr, nLen);
	if(strFormat == SIMPLE_JPG)
	{
		//jpg인 경우 압축이 적용된다
		EncoderParameters encoderParameters;
		ULONG             quality = 100;//0 ~ 100 사이 값, 여기서는 Default값 75를 준다

		encoderParameters.Count = 1;
		encoderParameters.Parameter[0].Guid = EncoderQuality;
		encoderParameters.Parameter[0].Type = EncoderParameterValueTypeLong;
		encoderParameters.Parameter[0].NumberOfValues = 1;
		encoderParameters.Parameter[0].Value = &quality;

		stat = gImage.Save(szUniStr, &ClsId, &encoderParameters);
	}
	else
		stat = gImage.Save(szUniStr, &ClsId);//파일로 저장
	delete szUniStr;
	///////////////////////////////////////////////////////////////////////
	if(stat == Ok)
		return TRUE;
	else
		return FALSE;
}
//헤더포함한 이미지 데이터 포맷을 변경하여 파일로 저장
BOOL CQRCode::GetBitmapHandle(const BYTE* pImageData, const int nDataLen, CBitmapHandle& bit)
{
	CComPtr<IStream> pStream = NULL;
	CComPtr<IStorage> pIStorage = NULL;
	ULONG uWrite = 0;
	HRESULT hr;
	Status stat = Ok;
	///////////////////////////////////////////////////////////////////////
	//1. 데이터를 저장하기 위한 stream 파일 생성
	//저장공간 생성
	hr = StgCreateDocfile(
		NULL,
		STGM_READWRITE|STGM_CREATE|STGM_SHARE_EXCLUSIVE,
		0,
		&pIStorage);

	if(FAILED(hr))
		return NULL;

	//stream 생성
	hr = pIStorage->CreateStream(
		(OLECHAR*)_T("ImageData"), //stream 이름(필수인자)
		STGM_READWRITE|STGM_SHARE_EXCLUSIVE,
		0,
		0,
		&pStream);

	if(FAILED(hr))
		return NULL;
	///////////////////////////////////////////////////////////////////////
	//2.
	hr = pStream->Write(pImageData, nDataLen, &uWrite);//Byte형 비트맵 데이터를 stream에 저장
	if(FAILED(hr))
		return FALSE;
	///////////////////////////////////////////////////////////////////////
	Gdiplus::Bitmap* m_pBitmap;
	m_pBitmap = Gdiplus::Bitmap::FromStream(pStream);
	if (m_pBitmap)
	{ 
		if (m_pBitmap->GetLastStatus() == Ok)
		{
			bit=NULL;
			m_pBitmap->GetHBITMAP(RGB(0,0,0),(HBITMAP*)&bit);
			return TRUE;
		}
		delete m_pBitmap;
		m_pBitmap = NULL;
	}
	return FALSE;
}