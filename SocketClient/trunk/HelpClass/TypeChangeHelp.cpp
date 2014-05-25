
#include "stdAfx.h"
#include <sstream>
#include <math.h>
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CTypeChangHelp::CTypeChangHelp(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CTypeChangHelp::~CTypeChangHelp(void)
{
}
//--------------------------------------------------------------
//|
//|숫자를 문자로
//|
//---------------------------------------------------------------
inline void CTypeChangHelp::NtoA(int &n) 
{ 
	n |= 0x30; 
} 

//--------------------------------------------------------------
//|
//|대문자 소문자로
//|
//---------------------------------------------------------------
inline void CTypeChangHelp::UtoL(char &c) 
{ 
	c |= 0x20; 
} 
//--------------------------------------------------------------
//|
//|소문자 대문자로
//|
//---------------------------------------------------------------
inline void CTypeChangHelp::LtoU(char &c) 
{ 
	c &= 0xDF; // ~(0x20) 
} 
//--------------------------------------------------------------
//|
//|string Unicode로 변환
//|
//---------------------------------------------------------------
std::wstring CTypeChangHelp::AnsiToUnicode(const std::string& s)
{
	std::wstring ret(s.length(),' ');
	std::copy(s.begin(), s.end(), ret.begin());
	return ret;
}
//--------------------------------------------------------------
//|
//|wstring strng로 변환
//|
//---------------------------------------------------------------
std::string CTypeChangHelp::wstringTostring(const std::wstring& strSrc)
{
	char* szRet = NULL;
	int len = ::WideCharToMultiByte(CP_ACP, 0, strSrc.c_str(), -1, szRet, 0, NULL, NULL);
	if(0 < len)
	{
		szRet = new char[len];
		::ZeroMemory(szRet, len);
		::WideCharToMultiByte(CP_ACP, 0, strSrc.c_str(), -1, szRet, len, NULL, NULL);
		std::string strRet(szRet);
		delete [] szRet;
		return strRet;
	}
	return std::string(""); 
}
/////////////////////////////////////////////////////////////////////
//  char -> wchar
CString CTypeChangHelp::CharToWChar(const char* pstrSrc)
{
	ATLASSERT(pstrSrc);
	LPWSTR szUniStr;
	// 유니코드로 변환 전 return 되는 길이얻기
	int nLen = MultiByteToWideChar(CP_ACP, 0, pstrSrc, -1, NULL, NULL);
	nLen = nLen * sizeof(WCHAR);
	szUniStr = (LPWSTR)malloc(nLen+2);// 메모리를 할당한다.
	memset(szUniStr,0,nLen+2);
	// 이제 변환을 수행한다.
	MultiByteToWideChar(CP_ACP, 0, pstrSrc, -1, szUniStr, nLen);
	CString str(szUniStr);
	delete [] szUniStr;

	return str;
}
/////////////////////////////////////////////////////////////////////
//UTF-8 -> Ansi
CString CTypeChangHelp::decode_utf8(LPCSTR utf8str)
{
	int size = MultiByteToWideChar(CP_UTF8, 0, utf8str, -1, NULL, 0);
	LPWSTR wStr = new WCHAR[size];
	MultiByteToWideChar(CP_UTF8, 0, utf8str, -1, wStr, size);
	USES_CONVERSION;
	CString str = W2CT(wStr);
	delete[] wStr;
	return str;
}
/////////////////////////////////////////////////////////////////////
// wchar -> char
char* CTypeChangHelp::WCharToChar(const wchar_t* pwstrSrc)
{
	ATLASSERT(pwstrSrc);

#if !defined _DEBUG
	int len = 0;
	len = (wcslen(pwstrSrc) + 1)*2;
	char* pstr      = (char*) malloc ( sizeof( char) * len);

	WideCharToMultiByte( 949, 0, pwstrSrc, -1, pstr, len, NULL, NULL);
#else

	int nLen = wcslen(pwstrSrc);
	size_t returnLen = 0;
	char* pstr      = (char*) malloc ( sizeof( char) * nLen + 1);
	wcstombs_s(&returnLen, pstr, nLen+1, pwstrSrc, nLen);
#endif

	return pstr;
}

//--------------------------------------------------------------
//|
//|BSTR => CString 로 변환
//|
//---------------------------------------------------------------
CString CTypeChangHelp::bstrToCString(BSTR bstr)   
{   
	char* pbstr;   
	USES_CONVERSION; //convert를 위한 매크로   
	pbstr=OLE2A(bstr); //bstr을 char로 convert   
	return CString(pbstr);   
}
//--------------------------------------------------------------
//|
//|char를 hex로 변환
//|
//---------------------------------------------------------------
CString CTypeChangHelp::Changcharbyhex(CString pass)
{
	CString retvalue="";
	CString temp;
	char *a = pass.GetBuffer(0);
	for( int i = 0; i < pass.GetLength(); i++ )
	{
		temp.Format("%02X", a[i]);
		retvalue += temp;
	}
	return retvalue;
}
//--------------------------------------------------------------
//|
//|BYTE를 hex로 변환
//|
//---------------------------------------------------------------
CString CTypeChangHelp::Changbytetohex(BYTE* byt, int len)
{
	CString temp;
	CString rest="";
	for( int i = 0; i < (int)len; i++ )
	{
		temp.Format("%02X", byt[i]);
		rest += temp;
	}
	if(len==(rest.GetLength()/2))
		return rest;
	return "";
}

//--------------------------------------------------------------
//|
//|Hex스트링을값을 문자스트링값으로 변환한다(예 "303041413961"=>"00AA9a"
//|
//---------------------------------------------------------------
CString CTypeChangHelp::HexStringToCharString(CString st)
{
	CString revel="";
	for(int i=0; i < st.GetLength() ; i += 2)
	{
		CString str = "0x";
		char* stop;
		char cha[2];
		str += st.Mid(i,2);
		BYTE ch = (unsigned char)strtol(str, &stop, 16);
		sprintf_s(cha, sizeof(cha), "%c", ch);
		revel += cha;
	}
	return revel;
}
//--------------------------------------------------------------
//|
//|Hex스트링을값을 문자스트링값으로 변환한다(예 "303041413961"=>"00AA9a") bk가 설정한 문자까지 읽는다
//|
//---------------------------------------------------------------
int CTypeChangHelp::HexStringToCharString(CString st,CString& revel,CString bk)
{
	revel="";
	int i;
	for(i=0; i < st.GetLength() ; i += 2)
	{
		CString str = "0x";
		char* stop;
		char cha[2];
		str += st.Mid(i,2);
		if(str==bk)
			break;
		BYTE ch = (unsigned char)strtol(str, &stop, 16);
		sprintf_s(cha, sizeof(cha), "%c", ch);
		revel += cha;
	}
	return i;
}
//--------------------------------------------------------------
//|
//|스크링을 1바이트 문자를 2바이트 HEX로 변환한다
//|
//---------------------------------------------------------------
CString CTypeChangHelp::Chang1Byteby2Hex(CString pass)
{
	CString retvalue="";
	CString temp;
	BYTE *a = (BYTE*)pass.GetBuffer(0);
	for( int i = 0; i < pass.GetLength(); i++ )
	{
		temp.Format("%02X", a[i]);
		retvalue += temp;
	}
	return retvalue;
}
//--------------------------------------------------------------
//|
//|스트링 구분자로 스트링을 분류하여 int로 넘긴다 vector
//|
//---------------------------------------------------------------
void CTypeChangHelp::Tokenize(const tstring& str, vector<int>& tokens, const tstring& delimiters)
{
	//맨 첫 글자가 구분자인 경우 무시
	tstring::size_type lastPos = str.find_first_not_of(delimiters,0);
	tstring::size_type pos = str.find_first_of(delimiters, lastPos);
	while(tstring::npos!=pos||tstring::npos!=lastPos)
	{
		tokens.push_back(atoi((str.substr(lastPos, pos-lastPos)).c_str()));
		lastPos = str.find_first_not_of(delimiters, pos);
		pos=str.find_first_of(delimiters, lastPos);
	}
}
//--------------------------------------------------------------
//|
//|스트링 구분자로 스트링을 분류하여 int로 넘긴다 vector
//|
//---------------------------------------------------------------
void CTypeChangHelp::Tokenize(const tstring& str, vector<UINT>& tokens, const tstring& delimiters)
{
	//맨 첫 글자가 구분자인 경우 무시
	tstring::size_type lastPos = str.find_first_not_of(delimiters,0);
	tstring::size_type pos = str.find_first_of(delimiters, lastPos);
	while(tstring::npos!=pos||tstring::npos!=lastPos)
	{
		tokens.push_back((UINT)atoi((str.substr(lastPos, pos-lastPos)).c_str()));
		lastPos = str.find_first_not_of(delimiters, pos);
		pos=str.find_first_of(delimiters, lastPos);
	}
}
void CTypeChangHelp::Tokenize(const tstring& str, vector<short>& tokens, const tstring& delimiters)
{
	//맨 첫 글자가 구분자인 경우 무시
	tstring::size_type lastPos = str.find_first_not_of(delimiters,0);
	tstring::size_type pos = str.find_first_of(delimiters, lastPos);
	while(tstring::npos!=pos||tstring::npos!=lastPos)
	{
		tokens.push_back(atoi((str.substr(lastPos, pos-lastPos)).c_str()));
		lastPos = str.find_first_not_of(delimiters, pos);
		pos=str.find_first_of(delimiters, lastPos);
	}
}
//--------------------------------------------------------------
//|
//|스트링 구분자로 스트링을 분류하여 CString로 넘긴다 vector
//|
//---------------------------------------------------------------
void CTypeChangHelp::Tokenize(const tstring& str, vector<CString>& tokens, const tstring& delimiters)
{
	//맨 첫 글자가 구분자인 경우 무시
	tstring::size_type lastPos = str.find_first_not_of(delimiters,0);
	tstring::size_type pos = str.find_first_of(delimiters, lastPos);
	while(tstring::npos!=pos||tstring::npos!=lastPos)
	{
		tokens.push_back((str.substr(lastPos, pos-lastPos)).c_str());
		lastPos = str.find_first_not_of(delimiters, pos);
		pos=str.find_first_of(delimiters, lastPos);
	}
}
//--------------------------------------------------------------
//|
//|스트링 구분자로 스트링을 분류하여 CString로 넘긴다 vector
//|
//---------------------------------------------------------------
void CTypeChangHelp::TokenizeCount(const tstring& str, vector<CString>& tokens, int _count, const tstring& delimiters)
{
	int count = 0;
	//맨 첫 글자가 구분자인 경우 무시
	tstring::size_type lastPos = str.find_first_not_of(delimiters,0);
	tstring::size_type pos = str.find_first_of(delimiters, lastPos);
	while(tstring::npos!=pos||tstring::npos!=lastPos)
	{
		tokens.push_back((str.substr(lastPos, pos-lastPos)).c_str());
		lastPos = str.find_first_not_of(delimiters, pos);
		if(++count==_count)
		{
			if(pos!=0xFFFFFFFF)
			{
				pos=0xFFFFFFFF;
				tokens.push_back((str.substr(lastPos, pos-lastPos)).c_str());
			}
			break;
		}
		pos=str.find_first_of(delimiters, lastPos);
	}
}
//--------------------------------------------------------------
//|
//|스트링 구분자로 스트링을 분류하여 CString로 넘긴다 vector
//|
//---------------------------------------------------------------
void CTypeChangHelp::FirstTokenize(const tstring& str, vector<CString>& tokens, const tstring& delimiters)
{
	//맨 첫 글자가 구분자인 경우 무시
	tstring::size_type lastPos = str.find_first_not_of(delimiters,0);
	tstring::size_type pos = str.find_first_of(delimiters, lastPos);
	if(tstring::npos!=pos||tstring::npos!=lastPos)
	{
		tokens.push_back((str.substr(lastPos, pos-lastPos)).c_str());
		if(pos!=0xFFFFFFFF)
		{
			lastPos = str.find_first_not_of(delimiters, pos);
			pos=0xFFFFFFFF;
			tokens.push_back((str.substr(lastPos, pos-lastPos)).c_str());
		}
	}
}
//--------------------------------------------------------------
//|
//|stringstream으로 토큰 구분
//|
//---------------------------------------------------------------
void CTypeChangHelp::Tokenize(const tstring& str, vector<tstring>& tokens)
{
	string buf; // 버퍼 string
	stringstream ss(str); // string을 stream에 넣는다
	while (ss >> buf)
		tokens.push_back(buf);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CTypeChangHelp::DeleteVector(vector<CString>& str ,int  index)
{
	str.erase (str.begin()+index);
	return TRUE;
}
//--------------------------------------------------------------
//|
//|문자열 중에서 특정 문자열을 찾아 본다
//|
//---------------------------------------------------------------
BOOL CTypeChangHelp::findstring(const char* str ,const char*  fstr)
{
	vector<char> _chVec(str, str + strlen(str));
	vector<char> _CchVec(fstr, fstr + strlen(fstr));

	vector<char>::iterator ppnt;
	ppnt = search(_chVec.begin(), _chVec.end(), _CchVec.begin(), _CchVec.end());						// Search Algorithm
	if ( ppnt == _chVec.end())
	{
		return FALSE;
	}
	return TRUE;
}
BOOL CTypeChangHelp::findCString(CString str ,CString  fstr)
{
	// Search Algorithm
	if (str.Find(fstr)==-1)
	{
		return FALSE;
	}
	return TRUE;
}
LPCTSTR CTypeChangHelp::FindChars(LPCTSTR p1, LPCTSTR p2)
{
	while (*p1 != NULL)
	{
		LPCTSTR p = p2;
		while (*p != NULL)
		{
			if (*p1 == *p)
				return CharNext(p1);
			p = CharNext(p);
		}
		p1++;
	}
	return NULL;
}

static char hexChar[] = {
	0x30 , 0x31 , 0x32 , 0x33 ,
	0x34 , 0x35 , 0x36 , 0x37 ,
	0x38 , 0x39 , 0x41 , 0x42 ,
	0x43 , 0x44 , 0x45 , 0x46 
};
CString CTypeChangHelp::byteToHexbyteValue(byte* data, int len) 
{
	CString hex="";
	for (int i = 0, h = 0; i < len; i++, h+=2) {
		hex += hexChar[(data[i]&0xF0)>>4];
		hex += hexChar[(data[i]&0x0F)];
	}
	return hex;
}
CString CTypeChangHelp::byteToHexbyteValue(byte* data, int len, CString op) 
{
	CString hex="";
	for (int i = 0, h = 0; i < len; i++, h+=2) {
		hex += hexChar[(data[i]&0xF0)>>4];
		hex += hexChar[(data[i]&0x0F)];
		if(op!="")
			hex+=op;
	}
	return hex;
}
//--------------------------------------------------------------
//|
//|스트링2바이트의값을 BYTE핵사 값으로 변환한다
//|
//---------------------------------------------------------------
int  CTypeChangHelp::ChangeHexCord(CString data, BYTE* hex, int maxlen)
{
	memset(hex, 0, maxlen);
	int dwtransLen=data.GetLength()/2;
	for(int i = 0 ; i < dwtransLen ; i++ )
	{
		hex[i] = (((BYTE)data.GetAt(i*2)) & 0x0F) << 4;

		if( (BYTE)data.GetAt(i*2) > 0x39 )
			hex[i] += 0x90;

		hex[i] |= ((BYTE)data.GetAt(i*2+1)) & 0x0F;

		if( (BYTE)data.GetAt(i*2+1) > 0x39 )
			hex[i] += 0x09;
	}
	return dwtransLen;
}
//--------------------------------------------------------------
//|
//|byte 배열을 int64
//|
//---------------------------------------------------------------
BOOL  CTypeChangHelp::stringtolong64(CString strdata, LONG64& long64data)
{
	int stringlen = strdata.GetLength();
	if(stringlen==0) return FALSE;
	long64data=0;
	for(int i = 0 ; i < stringlen; i++ )
	{
		long64data=long64data*10;
		long64data+=strdata.GetAt(i)-0x30;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL  CTypeChangHelp::long64tostring(LONG64 long64data, CString& strdata)
{
	if(long64data<=0) return FALSE;
	strdata.Format(_T("%d"), long64data);
	return TRUE;
}
//--------------------------------------------------------------
//|
//|byte 배열을 int64
//|
//---------------------------------------------------------------
BOOL  CTypeChangHelp::stringtoUINT(CString strdata, UINT& data)
{
	int stringlen = strdata.GetLength();
	if(stringlen==0) return FALSE;
	data=0;
	for(int i = 0 ; i < stringlen; i++ )
	{
		data=data*10;
		char number = strdata.GetAt(i);
		if ( number < '0' || number > '9' )
			return FALSE;
		data+=strdata.GetAt(i)-0x30;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL  CTypeChangHelp::UINTtostring(UINT data, CString& strdata)
{
	if(data<=0) return FALSE;
	strdata.Format(_T("%d"), data);
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CTypeChangHelp::UTF8TOWCS(TCHAR *pDest, BYTE *pByte, int nByteSize)
{
	int k = 0;
	for (int i=0; i<nByteSize; i++)
	{
		if (pByte[i] < 0x80)      
		{
			pDest[k] = pByte[i];
		}
		else if (pByte[i]  < 0xE0)
		{   
			pDest[k] = ((pByte[i] & 0x1F) << 6) | (pByte[i+1] & 0x3F);
			i = i + 1;
		}
		else 
		{
			pDest[k] = ((pByte[i] & 0x0F) << 12) | ((pByte[i+1] & 0x3F) << 6) | pByte[i+2] & 0x3F;
			i = i + 2;
		}
		k++;
	}
}
///ANSI 문자열에서 유니코드로 변환
LPWSTR  CTypeChangHelp::AnsiToUnicode(LPSTR szAnsi)
{
	LPWSTR szUniStr;
	// 유니코드로 변환 전 return 되는 길이얻기
	int nLen = MultiByteToWideChar(CP_ACP, 0, szAnsi, -1, NULL, NULL);
	nLen = nLen * sizeof(WCHAR);
	szUniStr = (LPWSTR)malloc(nLen+2);// 메모리를 할당한다.
	memset(szUniStr,0,nLen+2);
	// 이제 변환을 수행한다.
	MultiByteToWideChar(CP_ACP, 0, szAnsi, -1, szUniStr, nLen);
	return szUniStr;
}
//유니코드에서 ANSI 문자열로 변환
LPSTR CTypeChangHelp::UnicodeToAnsi(LPWSTR szUniStr)
{
	LPSTR  szAnsi;
	int nLen = WideCharToMultiByte(CP_ACP, 0, szUniStr, -1, NULL, 0, NULL, NULL);

	szAnsi = (LPSTR) malloc(nLen+1);
	memset(szAnsi,0,nLen+1);

	WideCharToMultiByte(CP_ACP, 0, szUniStr, -1, szAnsi, nLen, NULL, NULL);

	return szAnsi;
}
//유니코드에서 UTF8 문자열로 변환
LPWSTR CTypeChangHelp::UnicodeToUTF8(LPWSTR szUniStr)
{
	int idx=0;
	WCHAR uc;
	LPWSTR  szUtf8;

	int nLen = sizeof(WCHAR) * wcslen(szUniStr);

	nLen = nLen*3+sizeof(WCHAR); //최대 값
	szUtf8 = (LPWSTR) malloc(nLen);

	memset(szUtf8,0,nLen);
	LPSTR pszUTF8 = (LPSTR)szUtf8;

	for(int i=0;szUniStr[i];i++)
	{
		uc = szUniStr[i];
		if (uc <= 0x7f)
		{
			pszUTF8[idx++] = (char) uc;
		}
		else if (uc <= 0x7ff)
		{
			//pszUTF8[idx++] = (char) 0xc0 + uc / (wchar_t) pow(2.f, 6.f);
			//pszUTF8[idx++] = (char) 0x80 + uc % (wchar_t) pow(2.f, 6.f);
			pszUTF8[idx++] = (char) 0xc0 + uc / (wchar_t) (1<<6);
			pszUTF8[idx++] = (char) 0x80 + uc % (wchar_t) (1<<6);
		}
		else if (uc <= 0xffff)
		{
			//pszUTF8[idx++] = (char) 0xe0 + uc / (wchar_t) pow(2.f, 12.f);
			//pszUTF8[idx++] = (char) 0x80 + uc / (wchar_t) pow(2.f, 6.f) % (wchar_t) pow(2.f, 6.f);
			//pszUTF8[idx++] = (char) 0x80 + uc % (wchar_t) pow(2.f, 6.f);
			pszUTF8[idx++] = (char) 0xe0 + uc / (wchar_t) (1<<12);
			pszUTF8[idx++] = (char) 0x80 + uc / (wchar_t) (1<<6) % (wchar_t) (1<<6);
			pszUTF8[idx++] = (char) 0x80 + uc % (wchar_t) (1<<6);
		}

	}

	return szUtf8;

	/** //Win95에서만 안되는 코드
	//http://support.microsoft.com/default.aspx?scid=kb%3Bko%3B601368
	LPWSTR  szUtf8;
	int nLen = WideCharToMultiByte(CP_UTF8, 0, szUniStr, -1, NULL, 0, NULL, NULL);
	szUtf8 = (LPWSTR) malloc(nLen+1);
	memset(szUtf8,0,nLen+1);
	WideCharToMultiByte(CP_UTF8, 0, szUniStr, -1, (LPSTR)szUtf8, nLen, NULL, NULL);

	return szUtf8;
	**/
}
//유니코드에서 UTF8 문자열로 변환
LPWSTR CTypeChangHelp::UTF8ToUnicode(LPWSTR szUtf8)
{
	LPWSTR  szUniStr;
	int nLen = sizeof(WCHAR) * wcslen(szUtf8);

	nLen = nLen+sizeof(WCHAR);
	szUniStr = (LPWSTR) malloc(nLen);
	memset(szUniStr,0,nLen);

	LPSTR src = (LPSTR)szUtf8;

	int p = 0;
	int q = 0;
	WCHAR d;
	while( src[p] ) 
	{
		if( (src[p]&0xE0)==0xE0 )
		{
			d = ((src[p]&0x0f)<<12) | ((src[p+1]&0x3F)<<6) | (src[p+2]&0x3F);
			p+=3;
		} 
		else if( (src[p]&0xC0)==0xC0 ) 
		{
			d = ((src[p]&0x1F)<<6) | (src[p+1]&0x3F);
			p+=2;
		} 
		else
		{
			d = src[p]&0x7F;
			p++;
		}
		szUniStr[q] = d;
		q++;
	}
	szUniStr[q] = NULL;
	return szUniStr;
}
//확장자 변경
CString   CTypeChangHelp::ChangeExt(CString sPathName, CString sNewExt, char find)
{
	int            nPos;
	CString         sResult;
	nPos= sPathName.ReverseFind(find);
	if(nPos==-1)                        // .을 찾을 수 없다..
		sResult = sPathName +find+sNewExt;
	else
		sResult = sPathName.Left(nPos)+find+sNewExt;
	return sResult;
}