// MSXmlParser.cpp

#include "stdafx.h"
#include "MSXmlParser.h"

#pragma comment(lib, "msxml2.lib")

//--------------------------------------------------------------
//|
//|enum
//|
//---------------------------------------------------------------

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
CMSXmlParser::CMSXmlParser():
pDoc(NULL)
,bXMLLoad(FALSE)
,RootTagName(_T(""))
,encoding(_T(""))
//선택 Tag List
,FindTagName(_T(""))
,pSelectNodeList(NULL)
,SelectNodeListlen(0)
//선택 Node
,pSelectNode(NULL)
,pSelectAttMap(NULL)
,selectNodeNum(-1)
,selectNodeName(_T(""))
,NodeText(_T(""))
,pChildNodeList(NULL)
,ChildNodeListlen(0)
{
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
CMSXmlParser::~CMSXmlParser()
{
	ReleaseXmlParser();
	ReleaseDOMDocument();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMSXmlParser::CreateDOMDocument()
{
	//XML COM 인터페이스 
	CoCreateInstance(CLSID_DOMDocument, NULL, CLSCTX_INPROC_SERVER, IID_IXMLDOMDocument2, (void**)&pDoc);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMSXmlParser::ReleaseDOMDocument()
{
	//pDoc 로드 리스트 삭제
	if(pDoc)
	{
		pDoc->Release(); pDoc = NULL; RootTagName=_T(""); encoding=_T("");
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::initMSXmlParser(LPCTSTR _hostmane, LPCTSTR _file, BOOL butf8convert)
{
	//xml 데이타가 Load 되어 있다
	if(bXMLLoad) return bXMLLoad;
	HRESULT hr;
	VARIANT_BOOL bLoad;

	CString updatestr;
	CHttpApi xmldatastring;
	xmldatastring.initinternet(_hostmane);
	xmldatastring.HttpDownloadString(_file, updatestr, butf8convert);
	DWORD uplen = updatestr.GetLength();
	BSTR bstrXML = updatestr.AllocSysString();

	hr = pDoc->loadXML(bstrXML, &bLoad);
	SysFreeString(bstrXML);

	if(hr == S_OK)
	{
		RootTagName=_T("");
		IXMLDOMElement* DOMElement;
		hr = pDoc->get_documentElement(&DOMElement);
		if(hr == S_OK && DOMElement)
		{
			BSTR tagName;
			DOMElement->get_tagName(&tagName);
			DOMElement->Release();
			RootTagName = (LPCTSTR)_bstr_t(tagName);
			SysFreeString(tagName);
			if(RootTagName.Compare(_T(""))!=0)
			{
				bXMLLoad =  TRUE;
			}
		}
	}
	return bXMLLoad;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::initStringMSXmlParser(CString _xmlfile)
{
	//xml 데이타가 Load 되어 있다
	if(bXMLLoad) return bXMLLoad;
	HRESULT hr;
	VARIANT_BOOL bLoad;

	DWORD uplen = _xmlfile.GetLength();
	BSTR bstrXML = _xmlfile.AllocSysString();

	hr = pDoc->loadXML(bstrXML, &bLoad);
	SysFreeString(bstrXML);

	if(hr == S_OK)
	{
		RootTagName=_T("");
		IXMLDOMElement* DOMElement;
		hr = pDoc->get_documentElement(&DOMElement);
		if(hr == S_OK && DOMElement)
		{
			BSTR tagName;
			DOMElement->get_tagName(&tagName);
			DOMElement->Release();
			RootTagName = (LPCTSTR)_bstr_t(tagName);
			SysFreeString(tagName);
			if(RootTagName.Compare(_T(""))!=0)
			{
				bXMLLoad =  TRUE;
			}
		}
	}
	return bXMLLoad;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::initBstrMSXmlParser(BSTR bstrXML)
{
	//xml 데이타가 Load 되어 있다
	if(bXMLLoad) return bXMLLoad;
	HRESULT hr;
	VARIANT_BOOL bLoad;
	hr = pDoc->loadXML(bstrXML, &bLoad);
	if(hr == S_OK)
	{
		RootTagName=_T("");
		IXMLDOMElement* DOMElement;
		hr = pDoc->get_documentElement(&DOMElement);
		if(hr == S_OK && DOMElement)
		{
			BSTR tagName;
			DOMElement->get_tagName(&tagName);
			DOMElement->Release();
			RootTagName = (LPCTSTR)_bstr_t(tagName);
			SysFreeString(tagName);
			if(RootTagName.Compare(_T(""))!=0)
			{
				bXMLLoad =  TRUE;
			}
		}
	}
	return bXMLLoad;
}
//--------------------------------------------------------------
//|
//|xml 객체 복사
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::initMSXml(CMSXmlParser& _xmlparser)
{
	BOOL b=FALSE;
	if(bXMLLoad)
	{
		HRESULT hr;
		BSTR bstrXML;
		hr = pDoc->get_xml(&bstrXML);
		if(hr == S_OK)
		{
			b = _xmlparser.initBstrMSXmlParser(bstrXML);
			SysFreeString(bstrXML);
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::initLoadMSXmlParser(LPCTSTR _file)
{
	//xml 데이타가 Load 되어 있다
	if(bXMLLoad) return bXMLLoad;
	HRESULT hr;
	VARIANT_BOOL bLoad;

	variant_t file(_file);
	hr = pDoc->load(file, &bLoad);
	if(hr == S_OK)
	{
		RootTagName=_T("");
		IXMLDOMElement* DOMElement;
		hr = pDoc->get_documentElement(&DOMElement);
		if(hr == S_OK && DOMElement)
		{
			BSTR tagName;
			DOMElement->get_tagName(&tagName);
			DOMElement->Release();
			RootTagName = (LPCTSTR)_bstr_t(tagName);
			SysFreeString(tagName);
			if(RootTagName.Compare(_T(""))!=0)
			{
				bXMLLoad =  TRUE;
			}
		}
	}
	return bXMLLoad;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
void CMSXmlParser::ReleaseXmlParser()
{
	//Select Node
	if(pSelectNode)
	{
		pSelectNode->Release(); pSelectNode = NULL;
		selectNodeName=_T("");NodeText=_T("");
		if(pSelectAttMap)
		{
			pSelectAttMap->Release(); pSelectAttMap = NULL;
		}
	}
	
	bXMLLoad=FALSE;
	//Select 로드 리스트 삭제
	if(pSelectNodeList)
	{
		pSelectNodeList->Release(); pSelectNodeList = NULL; SelectNodeListlen = 0;
		selectNodeNum=-1;
	}
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::GetXMLData(CString& xmldata) 
{
	BOOL b = FALSE;
	if(bXMLLoad)
	{
		HRESULT hr;
		BSTR bstr;
		hr = pDoc->get_xml(&bstr);
		xmldata = (LPCTSTR)_bstr_t(bstr);
		SysFreeString(bstr);
		if(xmldata.GetLength()>0)
		{
			b=TRUE;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::SelectNode(long _NodeNum) 
{
	if(selectNodeNum == _NodeNum)
		return TRUE;
	BOOL b = FALSE;
	//Select Node 삭제
	if(pSelectNode)
	{
		pSelectNode->Release(); pSelectNode = NULL;
		selectNodeName=_T("");NodeText=_T("");
		if(pSelectAttMap)
		{
			pSelectAttMap->Release(); pSelectAttMap = NULL;
		}
	}
	if(_NodeNum>=0 && _NodeNum<SelectNodeListlen)
	{
		HRESULT hr;
		if(bXMLLoad)
		{
			BSTR bstr;
			hr = pSelectNodeList->get_item(_NodeNum, &pSelectNode);
			if(hr == S_OK)
			{
				selectNodeNum = _NodeNum;
				pSelectNode->get_nodeName(&bstr);
				selectNodeName = (LPCTSTR)_bstr_t(bstr);
				SysFreeString(bstr);
				BSTR bstrtext;
				pSelectNode->get_text(&bstrtext);
				pSelectNode->get_attributes(&pSelectAttMap);
				NodeText = (LPCTSTR)_bstr_t(bstrtext);
				SysFreeString(bstrtext);
				b=TRUE;
			}
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::NextSelectNode() 
{
	BOOL b = FALSE;
	if(pSelectNode)
	{
		pSelectNode->Release(); pSelectNode = NULL;
		selectNodeName=_T("");NodeText=_T("");
		if(pSelectAttMap)
		{
			pSelectAttMap->Release(); pSelectAttMap = NULL;
		}
	}
	//Select Node
	long _NodeNum=selectNodeNum+1;
	b = SelectNode(_NodeNum);
	if(b==FALSE)
		SelectNode(0);
	return b;
}
//--------------------------------------------------------------
//|
//| 선택된 Node text
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::GetSelectNodeText(CString& text) 
{
	BOOL b = FALSE;
	if(NodeText.GetLength())
	{
		text = NodeText;
		b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 선택된 Node text put
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::SetSelectNodeText(CString text) 
{
	BOOL b = FALSE;
	if(pSelectNode)
	{
		BSTR bstr = text.AllocSysString();
		NodeText=text;
		pSelectNode->put_text(bstr);
		SysFreeString(bstr);
		b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 선택된 Node num
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::GetSelectNodeNum(long& _num)
{
	BOOL b = FALSE;
	if(pSelectNode)
	{
		_num = selectNodeNum;
		b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 선택된 Node
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::GetSelectNode(IXMLDOMNode** _pSelectNode)
{
	BOOL b = FALSE;
	if(pSelectNode)
	{
		*_pSelectNode = pSelectNode;
		b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 선택된 Node Name
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::GetSelectNodeName(CString& _Name)
{
	BOOL b = FALSE;
	if(selectNodeName.GetLength())
	{
		_Name = selectNodeName;
		b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::GetAttbuteItem(XMLATTBUTE& vecAttbute) 
{
	BOOL b = FALSE;
	if(pSelectAttMap)
	{
		long countatt = 0;
		long totalatt = 0;
		pSelectAttMap->get_length(&totalatt);
		if(totalatt)
		{
			IXMLDOMNode* pNodetemp=NULL;
			while (countatt < totalatt)
			{
				BSTR bstr;
				VARIANT vardoc;
				_XMLAttribute xmlatt;
				pSelectAttMap->get_item(countatt, &pNodetemp);
				pNodetemp->get_nodeName(&bstr);
				pNodetemp->get_nodeValue(&vardoc);
				xmlatt.strAttrib = (LPCTSTR)_bstr_t(bstr);
				xmlatt.strValue = (LPCTSTR)_bstr_t(vardoc);
				pNodetemp->Release(); pNodetemp=NULL;
				SysFreeString(bstr);
				vecAttbute.push_back(xmlatt);
				countatt++;
			}
			b=TRUE;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::GetXMLElementTagList(CString TagName) 
{
	if(pSelectNodeList)
	{
		FindTagName=_T("");
		pSelectNodeList->Release(); pSelectNodeList=NULL;
		SelectNodeListlen=0; selectNodeNum=-1;
	}
	BOOL b = FALSE;
	if(bXMLLoad)
	{
		HRESULT hr;
		//BSTR bstr = TagName.AllocSysString();
		FindTagName = TagName;
		hr = pDoc->getElementsByTagName(TagName.AllocSysString(), &pSelectNodeList);
		if(hr == S_OK)
		{
			pSelectNodeList->get_length(&SelectNodeListlen);
			b=SelectNode(0);
		}
		//SysFreeString(bstr);
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::GetXMLSelectNodeList(CString TagName) 
{
	if(pSelectNodeList)
	{
		FindTagName=_T("");
		pSelectNodeList->Release(); pSelectNodeList=NULL;
		SelectNodeListlen=0;selectNodeNum=-1;
	}
	BOOL b = FALSE;
	if(bXMLLoad)
	{
		HRESULT hr;
		CStringW strNode = L"//";
		//BSTR bstr = TagName.AllocSysString();
		strNode+=TagName;
		FindTagName = TagName;
		BSTR listName = strNode.AllocSysString();
		hr = pDoc->selectNodes(listName, &pSelectNodeList);
		SysFreeString(listName);
		if(hr == S_OK)
		{
			pSelectNodeList->get_length(&SelectNodeListlen);
			b=SelectNode(0);
		}
		//SysFreeString(bstr);
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::RootParser(LPCTSTR savename) 
{
	HRESULT hr;
	BOOL b=FALSE;
	SelectNodeListlen=0;
	if(pDoc)
	{
		IXMLDOMNodeList* pDocNodeList;
		long DocNodelen;
		IXMLDOMNode* pNodeDocChile;
		pDoc->get_childNodes(&pDocNodeList);
		long docnodecount = 0;
		BSTR docbstr;
		pDocNodeList->get_length(&DocNodelen);
		while(docnodecount < DocNodelen)
		{
			hr = pDocNodeList->get_item(docnodecount, &pNodeDocChile);
			pNodeDocChile->get_nodeName(&docbstr);
			if(wmemcmp(docbstr, L"xml", wcslen(docbstr))==0)
			{
				IXMLDOMNamedNodeMap* docMap;
				pNodeDocChile->get_attributes(&docMap);
				long docMaplen;
				long Mapcount = 0;
				docMap->get_length(&docMaplen);

				VARIANT docValue;
				IXMLDOMNode* pNode;
				while (Mapcount < docMaplen)
				{
					BSTR bstr;
					docMap->get_item(Mapcount, &pNode);
					pNode->get_nodeName(&bstr);
					pNode->get_nodeValue(&docValue);
					if(wmemcmp(bstr, L"encoding", wcslen(bstr))==0)
					{
						encoding =  (LPCTSTR)_bstr_t(docValue);
					}
					Mapcount++;
					SysFreeString(bstr);
				}
				pNode->Release();
				docMap->Release();
			}
			else
			{
				hr = pNodeDocChile->get_childNodes(&pSelectNodeList);
				FindTagName = (LPCTSTR)_bstr_t(docbstr);
				if(hr == S_OK)
				{
					pSelectNodeList->get_length(&SelectNodeListlen);
					b = SelectNode(0);
				}
			}
			SysFreeString(docbstr);
			docnodecount++;
		}
		//XML 데이타 저장
		if(_tcslen(savename)!=0)
		{
			variant_t filename(savename);
			pDoc->save(filename);
		}
		pDocNodeList->Release();
		pNodeDocChile->Release();
	}
	return b;
}
//--------------------------------------------------------------
//|
//|  선택한 Node Childe Node List
//|
//---------------------------------------------------------------
//
BOOL CMSXmlParser::SetNodeChildeList()
{
	BOOL b = FALSE;
	HRESULT hr;
	if(pChildNodeList)
	{
		pChildNodeList->Release(); pChildNodeList = NULL;
	}
	if(pSelectNode)
	{
		ChildNodeListlen=0;
		hr = pSelectNode->get_childNodes(&pChildNodeList);
		BSTR bstr;
		pSelectNode->get_nodeName(&bstr);
		if(hr == S_OK)
		{
			pChildNodeList->get_length(&ChildNodeListlen);
			b=TRUE;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|  child Litst len
//|
//---------------------------------------------------------------
//
BOOL CMSXmlParser::GetChildNodeListlen(long& listlen)
{
	BOOL b = FALSE;
	if(ChildNodeListlen)
	{
		listlen = ChildNodeListlen;
		b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::GetChildNode(long _NodeNum, IXMLDOMNode** pNode) 
{
	BOOL b=FALSE;
	if(_NodeNum>=0 && _NodeNum<ChildNodeListlen)
	{
		HRESULT hr;
		hr = pChildNodeList->get_item(_NodeNum, pNode);
		if(hr == S_OK)
		{
			b=TRUE;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|  선택한 Node Childe Node List
//|
//---------------------------------------------------------------
//
BOOL CMSXmlParser::GetNodeChildeList(IXMLDOMNodeList** pNodeChildeList, IXMLDOMNode* pNode)
{
	BOOL b = FALSE;
	HRESULT hr;
	if(pNode)
	{
		hr = pNode->get_childNodes(pNodeChildeList);
		if(hr == S_OK)
		{
			b=TRUE;
		}
	}
	else
	{
		if(pSelectNode)
		{
			hr = pSelectNode->get_childNodes(pNodeChildeList);
			if(hr == S_OK)
			{
				b=TRUE;
			}
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|  파일 생성
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::SaveFile(LPCTSTR savename)
{
	//XML 데이타 저장
	BOOL b=FALSE;
	HRESULT hr;
	if(pDoc && _tcslen(savename)!=0)
	{
		variant_t filename(savename);
		hr = pDoc->save(filename);
		if(hr == S_OK)
		{
			b=TRUE;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|/Node List에서 Node 값을 가져온다
//|
//---------------------------------------------------------------

BOOL CMSXmlParser::GetNode(IXMLDOMNodeList* pNodeChildeList, long _NodeName, IXMLDOMNode** pNode)
{
	BOOL b = FALSE;
	long ChildeListLen = 0;
	pNodeChildeList->get_length(&ChildeListLen);
	if(_NodeName>=0 && _NodeName<ChildeListLen)
	{
		HRESULT hr;
		hr = pNodeChildeList->get_item(_NodeName, pNode);
		if(hr == S_OK)
		{
			b=TRUE;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
//
BOOL CMSXmlParser::GetNodeItem(IXMLDOMNode* pNode, CString& NodeText, CString& NodeName, XMLATTBUTE& vecAttbute)
{
	BOOL b = FALSE;
	if(pNode)
	{
		BSTR bstr;
		IXMLDOMNamedNodeMap* pAttMap;
		pNode->get_nodeName(&bstr);
		NodeName = (LPCTSTR)_bstr_t(bstr);
		SysFreeString(bstr);
		BSTR bstrtext;
		pNode->get_text(&bstrtext);
		NodeText = (LPCTSTR)_bstr_t(bstrtext);
		SysFreeString(bstrtext);
		pNode->get_attributes(&pAttMap);
		if(pAttMap)
		{
			long countatt = 0;
			long totalatt = 0;
			pAttMap->get_length(&totalatt);
			if(totalatt)
			{
				IXMLDOMNode* pNodetemp=NULL;
				while (countatt < totalatt)
				{
					BSTR bstr;
					VARIANT vardoc;
					_XMLAttribute xmlatt;
					pAttMap->get_item(countatt, &pNodetemp);
					pNodetemp->get_nodeName(&bstr);
					pNodetemp->get_nodeValue(&vardoc);
					xmlatt.strAttrib = (LPCTSTR)_bstr_t(bstr);
					xmlatt.strValue = (LPCTSTR)_bstr_t(vardoc);
					pNodetemp->Release(); pNodetemp=NULL;
					SysFreeString(bstr);
					vecAttbute.push_back(xmlatt);
					countatt++;
				}
			}
		}
		b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::GetAttbuteItem(IXMLDOMNode* pNode, XMLATTBUTE& vecAttbute) 
{
	BOOL b = FALSE;
	HRESULT hr;
	IXMLDOMNamedNodeMap* pAttMap=NULL;
	if(pNode)
	{
		hr = pNode->get_attributes(&pAttMap);
		if(hr == S_OK && pAttMap)
		{
			long countatt = 0;
			long totalatt = 0;
			pAttMap->get_length(&totalatt);
			if(totalatt)
			{
				IXMLDOMNode* pNodetemp=NULL;
				while (countatt < totalatt)
				{
					BSTR bstr;
					VARIANT vardoc;
					_XMLAttribute xmlatt;
					pAttMap->get_item(countatt, &pNodetemp);
					if(hr == S_OK && pNodetemp)
					{
						pNodetemp->get_nodeName(&bstr);
						pNodetemp->get_nodeValue(&vardoc);
						xmlatt.strAttrib = (LPCTSTR)_bstr_t(bstr);
						xmlatt.strValue = (LPCTSTR)_bstr_t(vardoc);
						SysFreeString(bstr);
						vecAttbute.push_back(xmlatt);
						countatt++;
						pNodetemp->Release(); pNodetemp=NULL;
					}
					b=TRUE;
				}
				pAttMap->Release(); pAttMap=NULL;
			}
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//| Node text
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::GetNodeText(IXMLDOMNode* pNode, CString& text)
{
	BOOL b=FALSE;
	if(pNode)
	{
		BSTR bstrtext;
		pNode->get_text(&bstrtext);
		text = (LPCWSTR)_bstr_t(bstrtext);
		SysFreeString(bstrtext);
		b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| Node Name
//|
//---------------------------------------------------------------
BOOL CMSXmlParser::GetNodeName(IXMLDOMNode* pNode, CString& _Name)
{
	BOOL b=FALSE;
	if(pNode)
	{
		BSTR bstr;
		pNode->get_nodeName(&bstr);
		_Name = (LPCWSTR)_bstr_t(bstr);
		SysFreeString(bstr);
		b=TRUE;
	}
	return b;
}