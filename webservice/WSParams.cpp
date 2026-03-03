#include "StdAfx.h"
#include "WSParams.h"

CWSParams::CWSParams(void)
{
	//InitParameter();
}

CWSParams::~CWSParams(void)
{
	//UnInitParameter();
}

/************************************************************************/
/*
初始化类参数
*/
/************************************************************************/
BOOL CWSParams::InitParameter()
{
	m_nWSResult = WS_ERROR_NOERROR;
	m_yhwsRespInfo.code = NULL;
	m_yhwsRespInfo.description = NULL;

	m_yhwsRespInfo.code = new int;
	m_yhwsRespInfo.description = new std::string;
	*m_yhwsRespInfo.code = 0;
	*m_yhwsRespInfo.description = "";

	m_wsServiceStatusResult.respInfo = &m_yhwsRespInfo;
	m_wsSetRecordResult.respInfo = &m_yhwsRespInfo;
	m_wsControlRecordResult.respInfo = &m_yhwsRespInfo;
	m_wsSetStreamConvertResult.respInfo = &m_yhwsRespInfo;
	m_wsControlConvertResult.respInfo = &m_yhwsRespInfo;
	m_wsImportCatalogsResult.respInfo = &m_yhwsRespInfo;
	m_wsSearchDeviceResult.respInfo = &m_yhwsRespInfo;

	m_wsImportCatalogsResult.groupTotalCnt   = new int;
	m_wsImportCatalogsResult.groupSuccessCnt = new int;
	m_wsImportCatalogsResult.posTotalCnt     = new int;
	m_wsImportCatalogsResult.posSuccessCnt   = new int;

	m_wsSearchDeviceResult.deviceCount = new int;

	return TRUE;
}

void CWSParams::UnInitParameter()
{
	if (NULL != m_wsImportCatalogsResult.groupTotalCnt)
	{
		delete m_wsImportCatalogsResult.groupTotalCnt;
		m_wsImportCatalogsResult.groupTotalCnt = NULL;
	}
	if (NULL != m_wsImportCatalogsResult.groupSuccessCnt)
	{
		delete m_wsImportCatalogsResult.groupSuccessCnt;
		m_wsImportCatalogsResult.groupSuccessCnt = NULL;
	}
	if (NULL != m_wsImportCatalogsResult.posTotalCnt)
	{
		delete m_wsImportCatalogsResult.posTotalCnt;
		m_wsImportCatalogsResult.posTotalCnt = NULL;
	}
	if (NULL != m_wsImportCatalogsResult.posSuccessCnt)
	{
		delete m_wsImportCatalogsResult.posSuccessCnt;
		m_wsImportCatalogsResult.posSuccessCnt = NULL;
	}

	if (NULL != m_yhwsRespInfo.code)
	{
		delete m_yhwsRespInfo.code;
		m_yhwsRespInfo.code = NULL;
	}
	if (NULL != m_yhwsRespInfo.description)
	{
		delete m_yhwsRespInfo.description;
		m_yhwsRespInfo.description = NULL;
	}

	if (NULL != m_wsSearchDeviceResult.deviceCount )
	{
		delete m_wsSearchDeviceResult.deviceCount;
		m_wsSearchDeviceResult.deviceCount = NULL;
	}

	ReleaseServiceStatusVec();
	ReleaseSearchDevResultVec();
}

void CWSParams::ReleaseSearchDevResultVec()
{
	if (NULL != m_wsSearchDeviceResult.deviceCount )
	{
		*m_wsSearchDeviceResult.deviceCount = 0;
	}

	std::vector<class yhws3__Device * >::iterator it = m_wsSearchDeviceResult.deviceList.begin();
	for (; it != m_wsSearchDeviceResult.deviceList.end(); it++)
	{
		yhws3__Device* pDevice = *it;

		delete pDevice->devNO;
		delete pDevice->devURL;
		delete pDevice->devIP;
		delete pDevice->devPort;
		delete pDevice->reserved2;

		delete pDevice;
	}
	m_wsSearchDeviceResult.deviceList.clear();
}

void CWSParams::ReleaseServiceStatusVec()
{
	std::vector<class yhws3__ServiceStatus * >::iterator it = m_wsServiceStatusResult.serviceList.begin();
	for (; it != m_wsServiceStatusResult.serviceList.end(); it++)
	{
		yhws3__ServiceStatus* lpDelService = *it;
		delete lpDelService->result;
		delete lpDelService->serverNo;
		delete lpDelService->serviceType;
		delete lpDelService->version;
		delete lpDelService->status;

		delete lpDelService;
	}
	m_wsServiceStatusResult.serviceList.clear();
}
