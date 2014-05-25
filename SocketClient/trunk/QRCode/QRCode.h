// Serial.h

#ifndef __QRCode_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __QRCode_B7A15A9D01DC403996FC45F7F92F52D3_H__
class CQRCode
{
	int QRSizeSet;
public:
	CQRCode();
	~CQRCode();
	void init();
	void encode(const char *intext, CBitmapHandle& bit);
	int writeImage(QRcode *qrcode, const char *outfile);
	int GetBitmapImage(QRcode *qrcode, CBitmapHandle& bit);
	BOOL SaveImageData(const BYTE* pImageData, const int nDataLen, LPCTSTR pszOutputFileName);
	CString GetImageType(CString strImageName);
	int GetEncoderClsid(CString format/*IN*/, CLSID* pClsid/*OUT*/);
	BOOL GetBitmapHandle(const BYTE* pImageData, const int nDataLen, CBitmapHandle& bit);
};

#endif//__QRCode_B7A15A9D01DC403996FC45F7F92F52D3_H__
