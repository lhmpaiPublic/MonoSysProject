// MSXmlParser.h

#ifndef __MSXMLPARSER_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __MSXMLPARSER_B7A15A9D01DC403996FC45F7F92F52D3_H__

struct _XMLAttribute 
{
	CString strAttrib;
	CString strValue;
};
typedef vector<_XMLAttribute> XMLATTBUTE;
typedef vector<CString> XMLTXT;
class CMSXmlParser
{
	IXMLDOMDocument2* pDoc;
	CString RootTagName;
	BOOL bXMLLoad;
	CString encoding;

	//찾고자 하는 TagList(Root List child 포함:)
	CString FindTagName;
	IXMLDOMNodeList* pSelectNodeList;
	long SelectNodeListlen;

	long selectNodeNum;
	IXMLDOMNode* pSelectNode;
	CString selectNodeName;
	CString NodeText;
	IXMLDOMNamedNodeMap* pSelectAttMap;

	//선택 Node Child List
	IXMLDOMNodeList* pChildNodeList;
	long ChildNodeListlen;
public:
	CMSXmlParser();
	~CMSXmlParser();
	//
	void CreateDOMDocument();
	//
	void ReleaseDOMDocument();
	//웹에서 다운로드 하여 로드
	BOOL initMSXmlParser(LPCTSTR _hostmane, LPCTSTR _file, BOOL butf8convert=TRUE);
	//로컬 데이타 로드
	BOOL initLoadMSXmlParser(LPCTSTR _file);
	//xml string로 생성
	BOOL initStringMSXmlParser(CString _xmlfile);
	//xml bstr
	BOOL initBstrMSXmlParser(BSTR bstrXML);
	//xml 객체 복사
	BOOL initMSXml(CMSXmlParser& _xmlparser);
	//XML Release
	void ReleaseXmlParser();
	//Root 정보
	BOOL RootParser(LPCTSTR savename = _T(""));
	//XML string text 
	BOOL GetXMLData(CString& xmldata);
	//엘리먼트 Tag Name의 모든 값을 찾는다
	BOOL GetXMLElementTagList(CString TagName);
	//다음 노드 Name의 모든 값을 찾는다
	BOOL GetXMLSelectNodeList(CString TagName);
	//찾은 노드 리스트에서 Node를 선택한다
	BOOL SelectNode(long _NodeNum);
	//다음 노드의 아이템을 선택
	BOOL NextSelectNode();
	//선택된 노드의 Attribute를 가져 온다
	BOOL GetAttbuteItem(XMLATTBUTE& vecAttbute);
	//선택된 Node text
	BOOL GetSelectNodeText(CString& text);
	//선택된 Node text put
	BOOL SetSelectNodeText(CString text);
	//선택된 Node num
	BOOL GetSelectNodeNum(long& _num);
	//선택된 Node Name
	BOOL GetSelectNodeName(CString& _Name);
	//선택된 Node Node
	BOOL GetSelectNode(IXMLDOMNode** _pSelectNode);

	//선택한 노드의 Child List
	//Child List
	BOOL SetNodeChildeList();
	//child List len
	BOOL GetChildNodeListlen(long& listlen);
	//Child List Node
	BOOL GetChildNode(long _NodeNum, IXMLDOMNode** pNode);

	//파일 생성
	BOOL SaveFile(LPCTSTR savename);


	//선택한 Node Childe Node List
	BOOL GetNodeChildeList(IXMLDOMNodeList** pNodeChildeList, IXMLDOMNode* pNode=NULL);
	//Node List에서 Node 값을 가져온다
	static BOOL GetNode(IXMLDOMNodeList* pNodeChildeList, long _NodeName, IXMLDOMNode** pNode);
	//
	static BOOL GetNodeItem(IXMLDOMNode* pNode, CString& NodeText, CString& NodeName, XMLATTBUTE& vecAttbute);
	//Attribute를 가져 온다
	static BOOL GetAttbuteItem(IXMLDOMNode* pNode, XMLATTBUTE& vecAttbute);
	//Node text
	static BOOL GetNodeText(IXMLDOMNode* pNode, CString& text);
	//Node Name
	static BOOL GetNodeName(IXMLDOMNode* pNode, CString& _Name);
};

#endif//__MSXMLPARSER_B7A15A9D01DC403996FC45F7F92F52D3_H__
