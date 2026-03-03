#include "StdAfx.h"
#include "WServiceManager.h"
#include "NetProtocol.h"

#define WSDL_FILE_NAME	"GeneralWS.wsdl"
CWServiceManager::CWServiceManager(bool bRelease)
{
	if(bRelease)
	{
		this->fget = http_get;
	}
	soap_set_mode(this, SOAP_C_UTFSTRING);
	this->mode |= SOAP_C_UTFSTRING;

	InitParameter();
}

CWServiceManager::~CWServiceManager()
{
	UnInitParameter();
}

//for release the wsdl file with http
int CWServiceManager::http_get(struct soap * soap)
{ 
	FILE *fd = NULL;
	char *s = strchr(soap->path, '?');
	if (!s || strcmp(s, "?wsdl"))
		return SOAP_GET_METHOD;

	char szFileName[MAX_PATH] = {0};
	sprintf_s(szFileName, MAX_PATH, "%s%s", g_pGlobalIns->m_strModulePath.GetBuffer(g_pGlobalIns->m_strModulePath.GetLength()), WSDL_FILE_NAME);
	g_pGlobalIns->m_strModulePath.ReleaseBuffer();
	errno_t e = ::fopen_s(&fd, szFileName, "rb");
	if (e)
		return 404;
	soap->http_content = "text/xml";
	soap_response(soap, SOAP_FILE);
	for (;;)
	{ 
		size_t r = ::fread(soap->tmpbuf, 1, sizeof(soap->tmpbuf), fd);
		if (!r)
			break;
		if (soap_send_raw(soap, soap->tmpbuf, r))
			break; 
	}
	::fclose(fd);
	soap_end_send(soap);
	return SOAP_OK;
}

GeneralWSPortBindingService* CWServiceManager::copy()
{
	CWServiceManager *dup = SOAP_NEW_COPY(CWServiceManager(*/*(struct soap*)*/this));
	return (GeneralWSPortBindingService*)dup;
}

int CWServiceManager::run(int port)
{
	if (soap_valid_socket(bind(NULL, port, 100)))
	{	
		for (;;)
		{	
			if (!soap_valid_socket(accept()))
			{
				GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_ERROR, "------------------WebService accept exception-------------------");
				return this->error;
			}
			try
			{
				serve();
				//const char* pszTmp = WS_NOERROR_INFO;
				//if ((0 != strcmp(pszTmp, m_yhwsRespInfo.description->c_str())) && (m_yhwsRespInfo.description->size() > 0))
				//{
				//GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "WebService Error Info:%s", m_yhwsRespInfo.description->c_str());
				//}
			}
			catch(...)
			{
				GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_ERROR, "serve exception errid:%d", this->error);
			}

			//release resource?
			soap_destroy(this);
			soap_end(this);
		}
	}
	else
		return this->error;
	return SOAP_OK;
}


int CWServiceManager::msQueryServiceStatus(yhws1__msQueryServiceStatus *yhws1__msQueryServiceStatus, yhws1__msQueryServiceStatusResponse *yhws1__msQueryServiceStatusResponse)
{
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s In", __FUNCTION__);
	m_nWSResult = WS_ERROR_NOERROR;
	ReleaseServiceStatusVec();
	if ( NULL != yhws1__msQueryServiceStatus )
	{
		*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
		*m_yhwsRespInfo.description = WS_NOERROR_INFO;
		CString strFailed = "";
		if (FALSE == g_pNetProtocol->GetServiceStatus(yhws1__msQueryServiceStatus->services, m_wsServiceStatusResult.serviceList, strFailed))
		{
			m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_QUERYSERVICESTATUS_FAIL;
			*m_yhwsRespInfo.description = "msQueryServiceStatus failed";
		}
	}
	else
	{
		m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_QUERYSERVICESTATUS_FAIL;
		*m_yhwsRespInfo.description = "msQueryServiceStatus Input is NULL";
	}
	yhws1__msQueryServiceStatusResponse->return_ = &m_wsServiceStatusResult;
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: Description:%s", __FUNCTION__, m_yhwsRespInfo.description->c_str());
	return SOAP_OK;
}

int CWServiceManager::msControlService(yhws1__msControlService *yhws1__msControlService, yhws1__msControlServiceResponse *yhws1__msControlServiceResponse)
{
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s In", __FUNCTION__);
	if (NULL != yhws1__msControlService)
	{
		*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
		*m_yhwsRespInfo.description = WS_NOERROR_INFO;
		int nControlType = 0;
		if (yhws1__msControlService->operType)
		{
			nControlType = *yhws1__msControlService->operType;
		}
		if (nControlType > 0 && nControlType <= 5)
		{
			string strSvrNo = "";
			if (yhws1__msControlService->serverNo)
			{
				strSvrNo = yhws1__msControlService->serverNo->c_str();
			}
			int nServiceType = 0;
			if (yhws1__msControlService->serviceType)
			{
				nServiceType = *yhws1__msControlService->serviceType;
			}

			GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: ControlType: %d, strSvrNo:%s, nServiceType:%d", __FUNCTION__, nControlType, strSvrNo.c_str(), nServiceType );

			if (0 != g_pNetProtocol->ControlService(nControlType, strSvrNo, nServiceType))
			{
				*m_yhwsRespInfo.code = WS_ERROR_CONTROL_SERVICE_FAIL;
				*m_yhwsRespInfo.description = "msControlService Failed when ControlService";
			}
		}
		else
		{
			*m_yhwsRespInfo.code = WS_ERROR_CONTROL_SERVICE_FAIL;
			*m_yhwsRespInfo.description = "msControlService OptType is Invalid";
		}
	}
	else
	{
		*m_yhwsRespInfo.code = WS_ERROR_CONTROL_SERVICE_FAIL;
		*m_yhwsRespInfo.description = "msControlService Input is NULL";
	}
	yhws1__msControlServiceResponse->return_ = &m_yhwsRespInfo;
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: Description:%s", __FUNCTION__, m_yhwsRespInfo.description->c_str());
	return SOAP_OK;
}

int CWServiceManager::msSetServer(yhws1__msSetServer *yhws1__msSetServer, yhws1__msSetServerResponse *yhws1__msSetServerResponse)
{
	//本地CMS信息需要写入配置文件
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s In", __FUNCTION__);
	m_nWSResult = WS_ERROR_NOERROR;
	if (NULL != yhws1__msSetServer)
	{
		*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
		*m_yhwsRespInfo.description = WS_NOERROR_INFO;

		int nServerType = 0;
		string strServerNo = "";
		if (yhws1__msSetServer->serverType && yhws1__msSetServer->serverNo)
		{
			nServerType = *yhws1__msSetServer->serverType;
			strServerNo = yhws1__msSetServer->serverNo->c_str();
			CDBInteract::m_csData.Eter();
			CServerInfo* pSvrInfo = g_pDBInteract->GetServerInfoBySvrNo(strServerNo);
			BOOL bAddNew = FALSE;
			if ( NULL == pSvrInfo )
			{
				GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "add new server, SvrNo:%s", strServerNo.c_str() );

				switch ( nServerType )
				{
					case SVRT_MCMS:
					case SVRT_SCMS:
					{
						pSvrInfo = new CCMSInfo(nServerType);
					}
					break;

					case SVRT_RTS:
					{
						pSvrInfo = new CRTSInfo(nServerType);
					}
					break;

					case SVRT_MMS:
					{
						pSvrInfo = new CMMSInfo(nServerType);
					}
					break;

					default:
						GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_ERROR, "Unknown Server Type:%d", nServerType );
						break;
				}

				bAddNew = TRUE;
			}

			BOOL bNetParaChange = FALSE;
			pSvrInfo->m_nServerType = nServerType;
			strcpy_s( pSvrInfo->m_szServerNo, LEN_SVRNO, strServerNo.c_str());
			if (yhws1__msSetServer->bindIP)
			{
				if ( 0 != strcmp( pSvrInfo->m_szBindIP1, yhws1__msSetServer->bindIP->c_str() ) )
				{
					bNetParaChange = TRUE;
				}

				strcpy_s( pSvrInfo->m_szBindIP1, LEN_IP, yhws1__msSetServer->bindIP->c_str());
				GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, bindIP:%s", pSvrInfo->m_szServerNo, pSvrInfo->m_szBindIP1 );
			}

			if ( yhws1__msSetServer->bindIP2 )
			{
				if ( 0 != strcmp( pSvrInfo->m_szBindIP2, yhws1__msSetServer->bindIP2->c_str() ) )
				{
					bNetParaChange = TRUE;
				}

				strcpy_s( pSvrInfo->m_szBindIP2, LEN_IP, yhws1__msSetServer->bindIP2->c_str());
				GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, bindIP2:%s", pSvrInfo->m_szServerNo, pSvrInfo->m_szBindIP2 );
			}

			if ( yhws1__msSetServer->listenPort )
			{
				if ( pSvrInfo->m_nBindPort1 != *yhws1__msSetServer->listenPort )
				{
					bNetParaChange = TRUE;
				}

				pSvrInfo->m_nBindPort1 = *yhws1__msSetServer->listenPort;
				GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, bindPort:%d", pSvrInfo->m_szServerNo, pSvrInfo->m_nBindPort1 );
			}

			if ( yhws1__msSetServer->listenPort2 )
			{
				if ( pSvrInfo->m_nBindPort2 != *yhws1__msSetServer->listenPort2 )
				{
					bNetParaChange = TRUE;
				}

				pSvrInfo->m_nBindPort2 = *yhws1__msSetServer->listenPort2;
				GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, bindPort2:%d", pSvrInfo->m_szServerNo, pSvrInfo->m_nBindPort2 );
			}

			if ((SVRT_MCMS == nServerType || SVRT_SCMS == nServerType) && (NULL != yhws1__msSetServer->cmServer))
			{
				CCMSInfo *pCMSInfo = (CCMSInfo *)pSvrInfo;
				yhws1__cmServer* pCMS = yhws1__msSetServer->cmServer;
				
				if ( pCMS->mcmServerIp )
				{
					strcpy_s(pCMSInfo->m_szMCMSIP, LEN_IP, pCMS->mcmServerIp->c_str());
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, MCMSIP:%s", pCMSInfo->m_szServerNo, pCMSInfo->m_szMCMSIP );
				}
				if (pCMS->mcmServerPort)
				{
					pCMSInfo->m_nMCMSPort = *pCMS->mcmServerPort;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, MCMS_PORT:%d", pCMSInfo->m_szServerNo, pCMSInfo->m_nMCMSPort );
				}

				if (pCMS->actLog)
				{
					pCMSInfo->m_nActLogOnOff = *pCMS->actLog;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, actLog:%d", pCMSInfo->m_szServerNo, pCMSInfo->m_nActLogOnOff );
				}

				if (pCMS->debugLog)
				{
					pCMSInfo->m_nDebugLogLevel = *pCMS->debugLog;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, debugLog:%d", pCMSInfo->m_szServerNo, pCMSInfo->m_nDebugLogLevel );
				}

				if (pCMS->wsPort)
				{
					pCMSInfo->m_nWSPort = *pCMS->wsPort;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, WebServicePort:%d", pCMSInfo->m_szServerNo, pCMSInfo->m_nWSPort );
				}

				if( TRUE == bAddNew )
				{
					VEC_CMSERVERINFO* pVecCMSInfo = g_pDBInteract->GetCMServerInfo();
					pVecCMSInfo->push_back(pCMSInfo);
				}
				else
				{
					if (bNetParaChange && g_pGlobalIns->m_bServiceStarted )
					{
                       g_pNetProtocol->RestartListeners();
					}
				}
				
				CDBInteract::m_csData.Leave();
			}
			else if(SVRT_RTS == nServerType && NULL != yhws1__msSetServer->rtServer)
			{
				CRTSInfo* pRTSInfo = (CRTSInfo*)pSvrInfo;
				yhws1__rtServer * pRTS = yhws1__msSetServer->rtServer;
				
				if (pRTS->mcmServerIp)
				{
					strcpy_s(pRTSInfo->m_szMCMSIP, LEN_IP, pRTS->mcmServerIp->c_str());
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, MCMSIP:%s", pSvrInfo->m_szServerNo, pRTSInfo->m_szMCMSIP );
				}

				if (pRTS->scmServerIp )
				{
					strcpy_s(pRTSInfo->m_szSCMSIP, LEN_IP, pRTS->scmServerIp->c_str());
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, SCMSIP:%s", pSvrInfo->m_szServerNo, pRTSInfo->m_szSCMSIP );
				}

				if (pRTS->natIP)
				{
					strcpy_s(pRTSInfo->m_szNAT_IP1, LEN_IP, pRTS->natIP->c_str());
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, reportIP1:%s", pSvrInfo->m_szServerNo, pRTSInfo->m_szNAT_IP1 );
				}

				if (pRTS->natIP2)
				{
					strcpy_s(pRTSInfo->m_szNAT_IP2, LEN_IP, pRTS->natIP2->c_str());
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, reportIP2:%s", pSvrInfo->m_szServerNo, pRTSInfo->m_szNAT_IP2 );
				}

				if (pRTS->recordPath)
				{
					strcpy_s(pRTSInfo->m_szRecordPath, LEN_PATH, pRTS->recordPath->c_str());
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, recordPath:%s", pSvrInfo->m_szServerNo, pRTSInfo->m_szRecordPath );
				}
				if (pRTS->mcmServerPort)
				{
					pRTSInfo->m_nMCMSPort = *pRTS->mcmServerPort;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, MCMSPort:%d", pSvrInfo->m_szServerNo, pRTSInfo->m_nMCMSPort );
				}
				if (pRTS->scmServerPort)
				{
					pRTSInfo->m_nSCMSPort = *pRTS->scmServerPort;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, SCMSPort:%d", pSvrInfo->m_szServerNo, pRTSInfo->m_nSCMSPort );
				}
				if (pRTS->actLog)
				{
					pRTSInfo->m_nActLogOnOff = *pRTS->actLog;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, actLog:%d", pSvrInfo->m_szServerNo, pRTSInfo->m_nActLogOnOff );
				}
				if (pRTS->debugLog)
				{
					pRTSInfo->m_nDebugLogLevel = *pRTS->debugLog;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, debugLog:%d", pSvrInfo->m_szServerNo, pRTSInfo->m_nDebugLogLevel );
				}
				if (pRTS->realtimeMax)
				{
					pRTSInfo->m_nRealTimeMax = *pRTS->realtimeMax;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, RealTimeMax:%d", pSvrInfo->m_szServerNo, pRTSInfo->m_nRealTimeMax );
				}
				if (pRTS->playbackMax)
				{
					pRTSInfo->m_nPlayBackMax = *pRTS->playbackMax;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, PlayBackMax:%d", pSvrInfo->m_szServerNo, pRTSInfo->m_nPlayBackMax );
				}
				if (pRTS->spaceReserved)
				{
					pRTSInfo->m_nSpaceResered = *pRTS->spaceReserved;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, SpaceResered:%d", pSvrInfo->m_szServerNo, pRTSInfo->m_nSpaceResered );
				}

				if( TRUE == bAddNew )
				{
					MAP_RTSERVERINFO* mapRTServerInfo = g_pDBInteract->GetRTServerInfo();
					mapRTServerInfo->insert(make_pair(strServerNo, pRTSInfo));
				}

				CDBInteract::m_csData.Leave();
				if(!bAddNew)
				{
					//远程设置RTS
					if(0 != g_pNetProtocol->SetRTSParam(pRTSInfo))
					{
						m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_SETSERVER_FAIL;
						*m_yhwsRespInfo.description = "Set RTS param to remote failed!";
					}
				}
			}
			else if(SVRT_MMS == nServerType && NULL != yhws1__msSetServer->mmServer)
			{
				CMMSInfo* pMMSInfo = (CMMSInfo*)pSvrInfo;
				yhws1__mmServer* pMMS = yhws1__msSetServer->mmServer;
				
				if (pMMS->mcmServerIp)
				{
					strcpy_s(pMMSInfo->m_szMCMSIP, LEN_IP, pMMS->mcmServerIp->c_str());
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, MCMSIP:%s", pSvrInfo->m_szServerNo, pMMSInfo->m_szMCMSIP );
				}

				if (pMMS->scmServerIp )
				{
					strcpy_s(pMMSInfo->m_szSCMSIP, LEN_IP, pMMS->scmServerIp->c_str());
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, SCMSIP:%s", pSvrInfo->m_szServerNo, pMMSInfo->m_szSCMSIP );
				}

				if (pMMS->natIP)
				{
					strcpy_s(pMMSInfo->m_szNAT_IP1, LEN_IP, pMMS->natIP->c_str());
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, reportIP1:%s", pSvrInfo->m_szServerNo, pMMSInfo->m_szNAT_IP1 );
				}

				if (pMMS->natIP2)
				{
					strcpy_s(pMMSInfo->m_szNAT_IP2, LEN_IP, pMMS->natIP2->c_str());
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, reportIP2:%s", pSvrInfo->m_szServerNo, pMMSInfo->m_szNAT_IP2 );
				}

				if (pMMS->mcmServerPort)
				{
					pMMSInfo->m_nMCMSPort = *pMMS->mcmServerPort;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, MCMSPort:%d", pMMSInfo->m_szServerNo, pMMSInfo->m_nMCMSPort );
				}
				if (pMMS->scmServerPort)
				{
					pMMSInfo->m_nSCMSPort = *pMMS->scmServerPort;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, SCMSPort:%d", pMMSInfo->m_szServerNo, pMMSInfo->m_nSCMSPort );
				}
				if (pMMS->actLog)
				{
					pMMSInfo->m_nActLogOnOff = *pMMS->actLog;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, actLog:%d", pMMSInfo->m_szServerNo, pMMSInfo->m_nActLogOnOff );
				}
				if (pMMS->debugLog)
				{
					pMMSInfo->m_nDebugLogLevel = *pMMS->debugLog;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, debugLog:%d", pMMSInfo->m_szServerNo, pMMSInfo->m_nDebugLogLevel);
				}
				if (pMMS->streamTransferMax)
				{
					pMMSInfo->m_nStreamTransferMax = *pMMS->streamTransferMax;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, streamTransferMax:%d", pMMSInfo->m_szServerNo, pMMSInfo->m_nStreamTransferMax);
				}
				if (pMMS->transcodeMax)
				{
					pMMSInfo->m_nTranscodeMax = *pMMS->transcodeMax;
					GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, transcodeMax:%d", pMMSInfo->m_szServerNo, pMMSInfo->m_nTranscodeMax);
				}
				if (pMMS->rtspDirect)
				{
					pMMSInfo->m_bSupportRTSP = *pMMS->rtspDirect;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, SupportRTSP:%d", pMMSInfo->m_szServerNo, pMMSInfo->m_bSupportRTSP );
				}
				if (pMMS->castType)
				{
					pMMSInfo->m_nCastType = *pMMS->castType;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, CastType:%d", pMMSInfo->m_szServerNo, pMMSInfo->m_nCastType );
				}
				if (pMMS->startCode)
				{
					pMMSInfo->m_bOutStartCode = *pMMS->startCode;
					GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s, OutStartCode:%d", pMMSInfo->m_szServerNo, pMMSInfo->m_bOutStartCode );
				}

				if( TRUE == bAddNew )
				{
					MAP_MMSERVERINFO* mapMMServerInfo = g_pDBInteract->GetMMServerInfo();
					mapMMServerInfo->insert(make_pair( strServerNo, pMMSInfo ) );
				}

				CDBInteract::m_csData.Leave();

				if(!bAddNew)
				{
					//远程设置MMS
					if(0 != g_pNetProtocol->SetMMSParam(pMMSInfo))
					{
						m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_SETSERVER_FAIL;
						*m_yhwsRespInfo.description = "Set MMS param to remote failed!";
					}
				}
			}
			else
			{
				CDBInteract::m_csData.Leave();
				m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_SETSERVER_FAIL;
				*m_yhwsRespInfo.description = "msSetServer ServerType is not exist!";
			}
		}
		else
		{
			m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_SETSERVER_FAIL;
			*m_yhwsRespInfo.description = "msSetServer ServerNo or ServerType input is NULL";
		}
	}
	else
	{
		m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_DELETESERVER_FAIL;
		*m_yhwsRespInfo.description = "msSetServer Input is NULL";
	}

	yhws1__msSetServerResponse->return_ = &m_yhwsRespInfo;
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: Description:%s", __FUNCTION__, m_yhwsRespInfo.description->c_str());
	return SOAP_OK;
}

int CWServiceManager::msDeleteServer(yhws1__msDeleteServer *yhws1__msDeleteServer, yhws1__msDeleteServerResponse *yhws1__msDeleteServerResponse)
{
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s In", __FUNCTION__);
	m_nWSResult = WS_ERROR_NOERROR;
	if (NULL != yhws1__msDeleteServer)
	{
		*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
		*m_yhwsRespInfo.description = WS_NOERROR_INFO;
		BOOL bRet = FALSE;
		CString strError;
		string strSvrNo = "";
		if (yhws1__msDeleteServer->serverNo )
		{
			strSvrNo = yhws1__msDeleteServer->serverNo->c_str();

			GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "SvrNo:%s", strSvrNo.c_str() );

			Mutex lock(CDBInteract::m_csData);
			int nRet = g_pDBInteract->DeleteServer(strSvrNo);
			if (0 == nRet)
			{
				g_pNetProtocol->LoadLocCMSInfo();
			}
		}
		else
		{
			m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_DELETESERVER_FAIL;
			*m_yhwsRespInfo.description = "msDeleteServer Input ServerNo is NULL";
		}
	}
	else
	{
		m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_DELETESERVER_FAIL;
		*m_yhwsRespInfo.description = "msDeleteServer Input is NULL";
	}
	yhws1__msDeleteServerResponse->return_ = &m_yhwsRespInfo;
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: Description:%s", __FUNCTION__, m_yhwsRespInfo.description->c_str());
	return SOAP_OK;
}

int CWServiceManager::msSetRecord(yhws1__msSetRecord *yhws1__msSetRecord, yhws1__msSetRecordResponse *yhws1__msSetRecordResponse)
{
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_DEBUG, "%s: In", __FUNCTION__);
	m_nWSResult = WS_ERROR_NOERROR;
	if (NULL != yhws1__msSetRecord)
	{
		*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
		*m_yhwsRespInfo.description = WS_NOERROR_INFO;

		int nFailed = 0;
		int nSetType = 0;
		CString strError;
		m_strFailed = "";
		if (yhws1__msSetRecord->setType)
		{
			nSetType = *yhws1__msSetRecord->setType;
			string strSvrNo = "";
			if (yhws1__msSetRecord->serverNo)
			{
				strSvrNo = *yhws1__msSetRecord->serverNo;
			}
			vector<yhws1__pos * >::iterator itPos = yhws1__msSetRecord->posList.begin();
			CStringArray strPosArray;
			CDBInteract::m_csData.Eter();
			MAP_RTSERVERINFO* pMapRTSInfo = g_pDBInteract->GetRTServerInfo();
			MAP_RTSERVERINFO::iterator itRTS = pMapRTSInfo->find(strSvrNo);
			if (itRTS != pMapRTSInfo->end())
			{
				CRTSInfo* pRTSInfo = itRTS->second;
				switch (nSetType)
				{
				case 1://add
					{
						for(; itPos != yhws1__msSetRecord->posList.end(); itPos++)
						{
							yhws1__pos* pWsPosInfo = *itPos;
							CString strPos;
							if (pWsPosInfo->posID)
							{
								strPos = pWsPosInfo->posID->c_str();
								strPosArray.Add(strPos);

								// 先删除
								MAP_RECORDPOSINFO::iterator itRecord = pRTSInfo->m_mapRecordPosInfo.find(*pWsPosInfo->posID);
								if (itRecord != pRTSInfo->m_mapRecordPosInfo.end())
								{
									LPRECORD_POS_INFO_S lpDelRecordInfo = itRecord->second;
									delete lpDelRecordInfo;
									pRTSInfo->m_mapRecordPosInfo.erase(itRecord);
								}

								LPRECORD_POS_INFO_S lpRecordPosInfo = new RECORD_POS_INFO_S;
								memset(lpRecordPosInfo, 0, sizeof(RECORD_POS_INFO_S));
								lpRecordPosInfo->nRecordStatus = 1;
								strcpy_s(lpRecordPosInfo->szPosID, LEN_POSID, pWsPosInfo->posID->c_str());
								strcpy_s(lpRecordPosInfo->szServerNo, LEN_SVRNO, strSvrNo.c_str());
								if (pWsPosInfo->startDate)
								{
									strcpy_s(lpRecordPosInfo->szStartTime, 16, pWsPosInfo->startDate->c_str());
									GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "PosID:%s, StartTime:%s", lpRecordPosInfo->szPosID, lpRecordPosInfo->szStartTime );
								}
								if (pWsPosInfo->endDate)
								{
									strcpy_s(lpRecordPosInfo->szEndTime, 16, pWsPosInfo->endDate->c_str());
									GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "PosID:%s, EndTime:%s", lpRecordPosInfo->szPosID, lpRecordPosInfo->szEndTime );
								}
								if (pWsPosInfo->protectRecord)
								{
									lpRecordPosInfo->nProtectRecord = *pWsPosInfo->protectRecord;
									GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "PosID:%s, ProtectRecord:%d", lpRecordPosInfo->szPosID, lpRecordPosInfo->nProtectRecord );
								}
								if (pWsPosInfo->streamType)
								{
									lpRecordPosInfo->nStreamType = *pWsPosInfo->streamType;
									GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "PosID:%s, StreamType:%d", lpRecordPosInfo->szPosID, lpRecordPosInfo->nStreamType );
								}
								pRTSInfo->m_mapRecordPosInfo.insert(make_pair(*pWsPosInfo->posID, lpRecordPosInfo));
							}
							else
							{
								nFailed++;
							}
						}
					}
					break;

				case 2://delete
					{
						for (; itPos != yhws1__msSetRecord->posList.end(); itPos++)
						{
							yhws1__pos* pWsPosInfo = *itPos;
							if (pWsPosInfo->posID)
							{
								GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "DELETE PosID:%s", pWsPosInfo->posID->c_str() );

								MAP_RECORDPOSINFO::iterator itRecord = pRTSInfo->m_mapRecordPosInfo.find(*pWsPosInfo->posID);
								if (itRecord != pRTSInfo->m_mapRecordPosInfo.end())
								{
									CString strPos = pWsPosInfo->posID->c_str();
									strPosArray.Add(strPos);

									LPRECORD_POS_INFO_S lpDelRecordInfo = itRecord->second;
									delete lpDelRecordInfo;
									pRTSInfo->m_mapRecordPosInfo.erase(itRecord);
								}
							}
							else
							{
								nFailed++;
							}
						}
					}
					break;

				case 3://modify
					{
						int nCount = 0;
						for (; itPos != yhws1__msSetRecord->posList.end(); itPos++)
						{
							yhws1__pos* pWsPosInfo = *itPos;

							if (pWsPosInfo->posID)
							{
								MAP_RECORDPOSINFO::iterator itRecord = pRTSInfo->m_mapRecordPosInfo.find(*pWsPosInfo->posID);
								if (itRecord != pRTSInfo->m_mapRecordPosInfo.end())
								{
									CString strPos = pWsPosInfo->posID->c_str();
									strPosArray.Add(strPos);

									LPRECORD_POS_INFO_S lpRecordPosInfo = itRecord->second;
									memset(lpRecordPosInfo->szPosID, 0, LEN_POSID);
									strcpy_s(lpRecordPosInfo->szPosID, LEN_POSID, pWsPosInfo->posID->c_str());
									if (pWsPosInfo->startDate)
									{
										memset(lpRecordPosInfo->szStartTime, 0, 16);
										strcpy_s(lpRecordPosInfo->szStartTime, 16, pWsPosInfo->startDate->c_str());
										GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "Modify PosID:%s, StartTime:%s", lpRecordPosInfo->szPosID, lpRecordPosInfo->szStartTime );
									}
									if (pWsPosInfo->endDate)
									{
										memset(lpRecordPosInfo->szEndTime, 0, 16);
										strcpy_s(lpRecordPosInfo->szEndTime, 16, pWsPosInfo->endDate->c_str());
										GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "Modify PosID:%s, EndTime:%s", lpRecordPosInfo->szPosID, lpRecordPosInfo->szEndTime );
									}
									if (pWsPosInfo->protectRecord)
									{
										lpRecordPosInfo->nProtectRecord = *pWsPosInfo->protectRecord;
										GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "Modify PosID:%s, ProtectRecord:%d", lpRecordPosInfo->szPosID, lpRecordPosInfo->nProtectRecord );
									}
									if (pWsPosInfo->streamType)
									{
										lpRecordPosInfo->nStreamType = *pWsPosInfo->streamType;
										GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "Modify PosID:%s, StreamType:%d", lpRecordPosInfo->szPosID, lpRecordPosInfo->nStreamType );
									}
								}
								else
								{
									GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "Modify fail, not find PosID:%s", pWsPosInfo->posID->c_str() );

									string strPosNO = *pWsPosInfo->posID;
									if(0 == nCount)
									{
										strError = strPosNO.c_str();
									}
									else
									{
										CString strTemp;
										strTemp.Format("%s,%s", strError, strPosNO.c_str());
										strError = strTemp;
									}
									nCount++;
								}
							}
							else
							{
								nFailed++;
							}
						}
					}
					break;

				default:
					{
						nFailed = yhws1__msSetRecord->posList.size();
					}
					break;
				}

				if ( nFailed < (int)yhws1__msSetRecord->posList.size())
				{
					CDBInteract::m_csData.Leave();

					if ( 0 != strPosArray.GetSize() )
					{
						if (0 != g_pNetProtocol->SetRTSRecordPos((BYTE)nSetType, strPosArray, strSvrNo))
						{
							*m_yhwsRespInfo.code = WS_ERROR_SETRECORD_FAIL;
							*m_yhwsRespInfo.description = "msSetRecord failed when SetRTSRecordPos";
						}
					}	

					m_strFailed = strError.GetBuffer(strError.GetLength());
					strError.ReleaseBuffer();
			    	m_wsSetRecordResult.failPosID = &m_strFailed;
				}
				else
				{
					CDBInteract::m_csData.Leave();
					m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_SETRECORD_FAIL;
					*m_yhwsRespInfo.description = "msSetRecord all pos failed!";
				}
			}
			else
			{
				CDBInteract::m_csData.Leave();
				m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_SETRECORD_FAIL;
				*m_yhwsRespInfo.description = "msSetRecord Input ServerNo is not exist";
			}
		}
		else
		{
			m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_SETRECORD_FAIL;
			*m_yhwsRespInfo.description = "msSetRecord Input SetType  is NULL";
		}
	}
	else
	{
		m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_SETRECORD_FAIL;
		*m_yhwsRespInfo.description = "msSetRecord Input is NULL";
	}
	yhws1__msSetRecordResponse->return_ = &m_wsSetRecordResult;
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: Description:%s", __FUNCTION__, m_yhwsRespInfo.description->c_str());
	return SOAP_OK;
}

int CWServiceManager::msControlRecord(yhws1__msControlRecord *yhws1__msControlRecord, yhws1__msControlRecordResponse *yhws1__msControlRecordResponse)
{
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_DEBUG, "%s: In", __FUNCTION__);
	m_nWSResult = WS_ERROR_NOERROR;
	if (NULL != yhws1__msControlRecord)
	{
		*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
		*m_yhwsRespInfo.description = WS_NOERROR_INFO;
		BOOL bRet = FALSE;
		CString strError;
		m_strFailed = "";

		int nFailed = 0;
		int nControlType = 0;
		if (yhws1__msControlRecord->controlType)
		{
			nControlType = *yhws1__msControlRecord->controlType;
			string strSvrNo;
			if (yhws1__msControlRecord->serverNo)
			{
				strSvrNo = yhws1__msControlRecord->serverNo->c_str();
			}

			GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "ControlRecord SvrNO:%s", strSvrNo.c_str() );

			CStringArray strPosArray;
			CDBInteract::m_csData.Eter();
			MAP_RTSERVERINFO* pMapRTSInfo = g_pDBInteract->GetRTServerInfo();
			MAP_RTSERVERINFO::iterator itRTS = pMapRTSInfo->find(strSvrNo);
			if (itRTS != pMapRTSInfo->end())
			{
				int nCount = 0;
				CRTSInfo* pRTSInfo = itRTS->second;
				vector<yhws1__pos * >::iterator itPos = yhws1__msControlRecord->posList.begin();
				for (; itPos != yhws1__msControlRecord->posList.end(); itPos++)
				{
					yhws1__pos* pWsPosInfo = *itPos;
					if (pWsPosInfo->posID)
					{
						GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "ControlRecord posID:%s", pWsPosInfo->posID->c_str() );

						MAP_RECORDPOSINFO::iterator itRecord = pRTSInfo->m_mapRecordPosInfo.find(*pWsPosInfo->posID);
						if (itRecord != pRTSInfo->m_mapRecordPosInfo.end())
						{
							LPRECORD_POS_INFO_S lpRecordPosInfo = itRecord->second;
							CString strPos = pWsPosInfo->posID->c_str();
							strPosArray.Add(strPos);
							lpRecordPosInfo->nRecordStatus = (1 == nControlType) ? 1 : 0;
						}
						else
						{
							string strPosNO = *pWsPosInfo->posID;
							if(0 == nCount)
							{
								strError = strPosNO.c_str();
							}
							else
							{
								CString strTemp;
								strTemp.Format("%s,%s", strError, strPosNO.c_str());
								strError = strTemp;
							}
							nCount++;
						}
					}
					else
					{
						nFailed++;
					}
				}

				if (nFailed < (int)yhws1__msControlRecord->posList.size())
				{
					CDBInteract::m_csData.Leave();
					if (0 != g_pNetProtocol->ControlRTSPosRecord((BYTE)nControlType, strPosArray, strSvrNo))
					{
						*m_yhwsRespInfo.code = WS_ERROR_CONTROLRECORD_FAIL;
						*m_yhwsRespInfo.description = "msControlRecord failed when ControlRTSPosRecord";
					}
					else
					{
						m_strFailed = strError.GetBuffer(strError.GetLength());
						strError.ReleaseBuffer();
						m_wsControlRecordResult.failPosID = &m_strFailed;
					}
				}
				else
				{
					CDBInteract::m_csData.Leave();
					m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_CONTROLRECORD_FAIL;
					*m_yhwsRespInfo.description = "msControlRecord all pos failed";
				}
			}
			else
			{
				CDBInteract::m_csData.Leave();
				m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_CONTROLRECORD_FAIL;
				*m_yhwsRespInfo.description = "msControlRecord ServerNo is not exist";
			}
		}
		else
		{
			m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_CONTROLRECORD_FAIL;
			*m_yhwsRespInfo.description = "msControlRecord ControlType Input is NULL";
		}

	}
	else
	{
		m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_CONTROLRECORD_FAIL;
		*m_yhwsRespInfo.description = "msControlRecord Input is NULL";
	}
	yhws1__msControlRecordResponse->return_ = &m_wsControlRecordResult;
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: Description:%s", __FUNCTION__, m_yhwsRespInfo.description->c_str());
	return SOAP_OK;
}

int CWServiceManager::msSetStreamTranscode(yhws1__msSetStreamTranscode *yhws1__msSetStreamTranscode, yhws1__msSetStreamTranscodeResponse *yhws1__msSetStreamTranscodeResponse)
{
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_DEBUG, "%s: In", __FUNCTION__);
	m_nWSResult = WS_ERROR_NOERROR;
	if (NULL != yhws1__msSetStreamTranscode)
	{
		*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
		*m_yhwsRespInfo.description = WS_NOERROR_INFO;
		BOOL bRet = FALSE;
		CString strError;
		m_strFailed = "";
		int nFailCnts = 0;
		int nSetType = 0;
		if (yhws1__msSetStreamTranscode->setType)
		{
			nSetType = *yhws1__msSetStreamTranscode->setType;
            TRANSCODE_SET_E eType = TRANSCODE_SET_INIT;
		    if ( 1 == nSetType)
		    {
				eType = TRANSCODE_SET_ADD;
		    } 
		    else if ( 2 == nSetType)
		    {
				eType = TRANSCODE_SET_DEL;
		    }
			else
			{
				eType = TRANSCODE_SET_MDY;
			}

			vector<yhws1__pos * >::iterator itPos = yhws1__msSetStreamTranscode->posList.begin();
			switch (nSetType)
			{
				case 1:
				case 3:
				{
					for (; itPos != yhws1__msSetStreamTranscode->posList.end(); itPos++)
					{
						yhws1__pos* pEncodePos = *itPos;
						if ( pEncodePos->posID && pEncodePos->encodeType )
						{
							TRANSCODE_POS_INFO_S sEncPos;
							memset( &sEncPos, 0, sizeof(TRANSCODE_POS_INFO_S));
							strcpy_s(sEncPos.szPosID, LEN_POSID, pEncodePos->posID->c_str());
							if (pEncodePos->encodeType)
							{
								sEncPos.nEncodeType = *pEncodePos->encodeType;
								GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "posID:%s, EndoeType:%d", sEncPos.szPosID, sEncPos.nEncodeType );

							}
							if (pEncodePos->sourceStream)
							{
								sEncPos.bySourceStream = *pEncodePos->sourceStream;
								GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "posID:%s, SourceStream:%d", sEncPos.szPosID, sEncPos.bySourceStream );

							}
							if (pEncodePos->iframeInterval)
							{
								sEncPos.nIDRInterval = *pEncodePos->iframeInterval;
								GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "posID:%s, IDRInterval:%d", sEncPos.szPosID, sEncPos.nIDRInterval );
							}
							if (pEncodePos->bitrateControl)
							{
								sEncPos.nBitrateControl = *pEncodePos->bitrateControl;
								GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "posID:%s, nBitrateControl:%d", sEncPos.szPosID, sEncPos.nBitrateControl);
							}
							if (pEncodePos->quality)
							{
								sEncPos.nQuality = *pEncodePos->quality;
								GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "posID:%s, Quality:%d", sEncPos.szPosID, sEncPos.nQuality );
							}
							if (pEncodePos->resolution)
							{
								sEncPos.nResolution = *pEncodePos->resolution;
								GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "posID:%s, Resolution:%d", sEncPos.szPosID, sEncPos.nResolution );
							}
							if (pEncodePos->bitrate)
							{
								sEncPos.nBitRate = *pEncodePos->bitrate;
								GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "posID:%s, BitRate:%d", sEncPos.szPosID, sEncPos.nBitRate );
							}
							if (pEncodePos->encodeOption )
							{
								sEncPos.byTranscodeOption = (BYTE)*pEncodePos->encodeOption;
								GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "posID:%s, TranscodeOption:%d", sEncPos.szPosID, sEncPos.byTranscodeOption );
							}

							BOOL bModified = FALSE;
							BOOL bRet = g_pDBInteract->ControlTranscode( eType, sEncPos.szPosID, sEncPos.nEncodeType, &sEncPos, bModified);
							if ( FALSE == bRet )
							{
								nFailCnts++;
							}

							if (bRet && bModified)
							{
								// 修改转码
								string strPosNO(sEncPos.szPosID);
								g_pNetProtocol->SetMMSTranscoding(0x01, strPosNO, sEncPos.nEncodeType, &sEncPos);
							}
						}
						else
						{
							nFailCnts++;
						}
					}
				}
				break;

				case 2://delete
				{
					int nCount = 0;
					for (; itPos != yhws1__msSetStreamTranscode->posList.end(); itPos++)
					{
						yhws1__pos* pWsPosInfo = *itPos;
						if ( pWsPosInfo->posID && pWsPosInfo->encodeType )
						{
							int nEncodeType = *pWsPosInfo->encodeType;
							GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "Transcode delete posID:%s encodeType:%d", pWsPosInfo->posID->c_str(), nEncodeType);
							BOOL bModified = FALSE;
							BOOL bRet = g_pDBInteract->ControlTranscode( eType, (char*)pWsPosInfo->posID->c_str(), nEncodeType, NULL, bModified);
						    if(bRet)
							{
								g_pNetProtocol->SetMMSTranscoding(0x02, *pWsPosInfo->posID, nEncodeType, NULL);// 删除转码
							}
							else
							{
								if (0 == nCount)
								{
									strError = pWsPosInfo->posID->c_str();
								}
								else
								{
									strError += ",";
									strError += pWsPosInfo->posID->c_str();
								}
								nFailCnts++;
								nCount++;
							}
						}
						else
						{
							GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_ERROR, "TransCode posID or Encodetype is not set" );
							nFailCnts++;
						}
					}
				}
				break;
			default:
				{
					nFailCnts = yhws1__msSetStreamTranscode->posList.size();
				}
				break;
			}

			if ( nFailCnts < (int)yhws1__msSetStreamTranscode->posList.size())
			{
				m_strFailed = strError.GetBuffer(strError.GetLength());
				strError.ReleaseBuffer();
				m_wsSetStreamConvertResult.failPosID = &m_strFailed;
			}
			else
			{
				m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_SETENCODE_FAIL;
				*m_yhwsRespInfo.description = "msSetStreamConvert all pos failed";
			}
		}
		else
		{
			m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_SETENCODE_FAIL;
			*m_yhwsRespInfo.description = "msSetStreamConvert SetType is NULL";
		}
	}
	else
	{
		m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_SETENCODE_FAIL;
		*m_yhwsRespInfo.description = "msSetStreamConvert Input is NULL";
	}

	yhws1__msSetStreamTranscodeResponse->return_ = &m_wsSetStreamConvertResult;
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: Description:%s", __FUNCTION__, m_yhwsRespInfo.description->c_str());
	return SOAP_OK;
}

int CWServiceManager::msControlTranscode(yhws1__msControlTranscode *yhws1__msControlTranscode, yhws1__msControlTranscodeResponse *yhws1__msControlTranscodeResponse)
{
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_DEBUG, "%s: In", __FUNCTION__);
	m_nWSResult = WS_ERROR_NOERROR;
	if (NULL != yhws1__msControlTranscode)
	{
		*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
		*m_yhwsRespInfo.description = WS_NOERROR_INFO;
		BOOL bRet = FALSE;
		CString strError = "";
		m_strFailed = "";
		strError = "";
		int nFailCnts = 0;
		int nControlType = 0;
		if (yhws1__msControlTranscode->controlType)
		{
			nControlType = *yhws1__msControlTranscode->controlType;
			vector<class yhws1__pos * >::iterator itPos = yhws1__msControlTranscode->posList.begin();
			switch (nControlType)
			{
				case 1://启用
				{
					int nCount = 0;
					for (; itPos != yhws1__msControlTranscode->posList.end(); itPos++)
					{
						yhws1__pos* pWsPosInfo = *itPos;
						if (pWsPosInfo->posID)
						{
							GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "posID:%s, controlType:%d", pWsPosInfo->posID->c_str(), nControlType );

							Mutex lock(CDBInteract::m_csData);
							MAP_TRANSCODE_POSINFO* pMapEncodeInfo = g_pDBInteract->GetEncodePosInfo();
							MAP_TRANSCODE_POSINFO::iterator itPos = pMapEncodeInfo->find(*pWsPosInfo->posID);
							if (itPos != pMapEncodeInfo->end())
							{
								LPTRANSCODE_POS_INFO_S lpEncodePos = itPos->second;
								lpEncodePos->nEncodeStatus = 0;
							}
							else
							{
								if (0 == nCount)
								{
									strError = pWsPosInfo->posID->c_str();
								}
								else
								{
									strError += ",";
									strError += pWsPosInfo->posID->c_str();
								}
								nFailCnts++;
								nCount++;
							}
						}
						else
						{
							nFailCnts++;
						}
					}
				}
				break;

				case 2://禁用
				{
					int nCount = 0;
					for (; itPos != yhws1__msControlTranscode->posList.end(); itPos++)
					{
						yhws1__pos* pWsPosInfo = *itPos;
						if (pWsPosInfo->posID)
						{
							GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: posID:%s streamType:%ld controlType:%d", __FUNCTION__, pWsPosInfo->posID->c_str(), *pWsPosInfo->streamType, nControlType);
							
							CDBInteract::m_csData.Eter();
							MAP_TRANSCODE_POSINFO* pMapEncodeInfo = g_pDBInteract->GetEncodePosInfo();
							MAP_TRANSCODE_POSINFO::iterator itPos = pMapEncodeInfo->find(*pWsPosInfo->posID);
							if (itPos != pMapEncodeInfo->end())
							{
								LPTRANSCODE_POS_INFO_S lpEncodePos = itPos->second;
								lpEncodePos->nEncodeStatus = 2;
								CDBInteract::m_csData.Leave();
								g_pNetProtocol->ControlMMSTranscoding(0x01, *pWsPosInfo->posID, *pWsPosInfo->streamType);
							}
							else
							{
								CDBInteract::m_csData.Leave();
								if (0 == nCount)
								{
									strError = pWsPosInfo->posID->c_str();
								}
								else
								{
									strError += ",";
									strError += pWsPosInfo->posID->c_str();
								}
								nFailCnts++;
								nCount++;
							}
						}
						else
						{
							nFailCnts++;
						}
					}
				}
				break;

				case 3://停止
				{
					int nCount = 0;
					for (; itPos != yhws1__msControlTranscode->posList.end(); itPos++)
					{
						yhws1__pos* pWsPosInfo = *itPos;
						if (pWsPosInfo->posID)
						{
							GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: posID:%s streamType:%ld controlType:%d", __FUNCTION__, pWsPosInfo->posID->c_str(), *pWsPosInfo->streamType, nControlType );
							char szKey[128] = { 0 };
							sprintf_s(szKey, 128, "%s#%d", pWsPosInfo->posID->c_str(), *pWsPosInfo->streamType);
							string strKey(szKey);
							CDBInteract::m_csData.Eter();
							MAP_TRANSCODE_POSINFO* pMapEncodeInfo = g_pDBInteract->GetEncodePosInfo();
							MAP_TRANSCODE_POSINFO::iterator itPos = pMapEncodeInfo->find(strKey);
							if (itPos != pMapEncodeInfo->end())
							{
								LPTRANSCODE_POS_INFO_S lpEncodePos = itPos->second;
								lpEncodePos->nEncodeStatus = 0;
								CDBInteract::m_csData.Leave();
								g_pNetProtocol->ControlMMSTranscoding(0x01, *pWsPosInfo->posID, *pWsPosInfo->streamType);
							}
							else
							{
								CDBInteract::m_csData.Leave();
								if (0 == nCount)
								{
									strError = pWsPosInfo->posID->c_str();
								}
								else
								{
									strError += ",";
									strError += pWsPosInfo->posID->c_str();
								}
								nFailCnts++;
								nCount++;
							}
						}
						else
						{
							nFailCnts++;
						}
					}
				}
				break;

				default:
				{
					nFailCnts = yhws1__msControlTranscode->posList.size();
				}
				break;
			}
			if(nFailCnts < (int)yhws1__msControlTranscode->posList.size())
			{
				m_strFailed = strError.GetBuffer(strError.GetLength());
				strError.ReleaseBuffer();
				m_wsControlConvertResult.failPosID = &m_strFailed;
			}
			else
			{
				m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_CONTROLENCODE_FAIL;
				*m_yhwsRespInfo.description = "msControlTranscode all pos failed";
			}
		}
		else
		{
			m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_CONTROLENCODE_FAIL;
			*m_yhwsRespInfo.description = "msControlTranscode Input ControlType is NULL";
		}
	}
	else
	{
		m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_CONTROLENCODE_FAIL;
		*m_yhwsRespInfo.description = "msControlConvert Input is NULL";
	}
	yhws1__msControlTranscodeResponse->return_ = &m_wsControlConvertResult;
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: Description:%s", __FUNCTION__, m_yhwsRespInfo.description->c_str());
	return SOAP_OK;
}

int CWServiceManager::msDataUpdateNotify(yhws1__msDataUpdateNotify *yhws1__msDataUpdateNotify, yhws1__msDataUpdateNotifyResponse *yhws1__msDataUpdateNotifyResponse)
{
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_DEBUG, "%s: In", __FUNCTION__);
	m_nWSResult = WS_ERROR_NOERROR;
	if (NULL != yhws1__msDataUpdateNotify)
	{
		*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
		*m_yhwsRespInfo.description = WS_NOERROR_INFO;
		BOOL bRet = FALSE;

		bRet = TRUE;
		bRet = g_pNetProtocol->ReLoadDBData();
		if (FALSE == bRet)
		{
			m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_UPDATENOTIFYPROC_FAIL;
			*m_yhwsRespInfo.description = "CMS LoadAllDBToMEM Failed";
		}
	}
	else
	{
		m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_UPDATENOTIFYPROC_FAIL;
		*m_yhwsRespInfo.description = "msUpdateNotify Input is NULL";
	}
	yhws1__msDataUpdateNotifyResponse->return_ = &m_yhwsRespInfo;
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: Description:%s", __FUNCTION__, m_yhwsRespInfo.description->c_str());
	return SOAP_OK;
}

int CWServiceManager::msPTZLock(yhws1__msPTZLock *yhws1__msPTZLock, yhws1__msPTZLockResponse *yhws1__msPTZLockResponse)
{
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_DEBUG, "%s: In", __FUNCTION__);
	m_nWSResult = WS_ERROR_NOERROR;
	if (NULL != yhws1__msPTZLock)
	{
		*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
		*m_yhwsRespInfo.description = WS_NOERROR_INFO;
		BOOL bRet = FALSE;
		int nType = 0;
		if (yhws1__msPTZLock->type)
		{
			nType = *yhws1__msPTZLock->type;
			string strPosNOs;
			if(yhws1__msPTZLock->posID)
			{
				GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "PTZLock, type:%d, posID:%s", nType, yhws1__msPTZLock->posID->c_str() );
				strPosNOs = yhws1__msPTZLock->posID->c_str();
			}

			{
				Mutex lock(CDBInteract::m_csData);
				g_pDBInteract->SetPTZLockInfo(nType, strPosNOs);
			}

			CStringArray strPosArray;
			CString strPosNOs1 = strPosNOs.c_str();
			int nPosCnts = SplitString(strPosNOs1, ',', strPosArray);
			if(0 != g_pNetProtocol->SetPosPTZLock(strPosArray, nType))
			{
				m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_PTZLOCK_FAIL;
				*m_yhwsRespInfo.description = "PTZ lock SetPosPTZLock failed";
			}

		}
		else
		{
			m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_PTZLOCK_FAIL;
			*m_yhwsRespInfo.description = "PTZ lock Input Type is NULL";
		}
	}
	else
	{
		m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_PTZLOCK_FAIL;
		*m_yhwsRespInfo.description = "PTZ lock input is NULL";
	}
	yhws1__msPTZLockResponse->return_ = &m_yhwsRespInfo;
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: Description:%s", __FUNCTION__, m_yhwsRespInfo.description->c_str());
	return SOAP_OK;
}

int CWServiceManager::msRebootHardware(yhws1__msRebootHardware *yhws1__msRebootHardware, yhws1__msRebootHardwareResponse *yhws1__msRebootHardwareResponse)
{
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_DEBUG, "%s: In", __FUNCTION__);
	m_nWSResult = WS_ERROR_NOERROR;
	if (NULL != yhws1__msRebootHardware)
	{
		*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
		*m_yhwsRespInfo.description = WS_NOERROR_INFO;
		int nType = 0;
		if (yhws1__msRebootHardware->type)
		{
			nType = *yhws1__msRebootHardware->type;
			string strNo = "";
			if (yhws1__msRebootHardware->id)
			{
				strNo = yhws1__msRebootHardware->id->c_str();
				if (0 != g_pNetProtocol->RebootHardware(nType, strNo))
				{
					m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_REBOOTHARDWARE_FAIL;
					*m_yhwsRespInfo.description = "msRebootHardware Failed";
				}
			}
			else
			{
				m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_REBOOTHARDWARE_FAIL;
				*m_yhwsRespInfo.description = "msRebootHardware Input Device or ServerNo is NULL";
			}
		}
		else
		{
			m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_REBOOTHARDWARE_FAIL;
			*m_yhwsRespInfo.description = "msRebootHardware Input RebootType is NULL";
		}
	}
	else
	{
		m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_REBOOTHARDWARE_FAIL;
		*m_yhwsRespInfo.description = "Reboot Hardware input is NULL";
	}
	yhws1__msRebootHardwareResponse->return_ = &m_yhwsRespInfo;
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: Description:%s", __FUNCTION__, m_yhwsRespInfo.description->c_str());
	return SOAP_OK;
}

int CWServiceManager::msKeepAlive(yhws1__msKeepAlive *yhws1__msKeepAlive, yhws1__msKeepAliveResponse *yhws1__msKeepAliveResponse)
{
	*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
	*m_yhwsRespInfo.description = "Alive";
	yhws1__msKeepAliveResponse->return_ = &m_yhwsRespInfo;
	return SOAP_OK;
}

int CWServiceManager::msImportCatalogs(yhws1__msImportCatalogs *yhws1__msImportCatalogs_, yhws1__msImportCatalogsResponse *yhws1__msImportCatalogsResponse_)
{
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_DEBUG, "%s: In", __FUNCTION__);
	m_nWSResult = WS_ERROR_NOERROR;
	if (NULL != yhws1__msImportCatalogs_ )
	{
		*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
		*m_yhwsRespInfo.description = WS_NOERROR_INFO;

		IMPORT_CATALOG_PARAMERTER sCatalogPara;
		ResponseImportCatalog sResponseImportCatalog;

		if ( NULL != yhws1__msImportCatalogs_->parentID )
		{
			sCatalogPara.nParentID = *yhws1__msImportCatalogs_->parentID;	
		}
		if ( NULL != yhws1__msImportCatalogs_->baseIDIncrease )
		{
			sCatalogPara.nBaseIDIncrease = *yhws1__msImportCatalogs_->baseIDIncrease;	
		}
		if ( NULL != yhws1__msImportCatalogs_->deviceType )
		{
			sCatalogPara.nDeviceType = *yhws1__msImportCatalogs_->deviceType;	
		}
		if ( NULL != yhws1__msImportCatalogs_->port )
		{
			sCatalogPara.wDev_Port = *yhws1__msImportCatalogs_->port;	
		}
		if ( NULL != yhws1__msImportCatalogs_->port2 )
		{
			sCatalogPara.wDev_Port2 = *yhws1__msImportCatalogs_->port2;	
		}
		if ( NULL != yhws1__msImportCatalogs_->devID )
		{
			sCatalogPara.nDev_ID = *yhws1__msImportCatalogs_->devID;	
		}

		if ( NULL != yhws1__msImportCatalogs_->devIP )
		{
			strcpy_s( sCatalogPara.szDev_IP, LEN_IP, yhws1__msImportCatalogs_->devIP->c_str() );
		}
		if ( NULL != yhws1__msImportCatalogs_->devIP2 )
		{
			strcpy_s( sCatalogPara.szDev_IP2, LEN_IP, yhws1__msImportCatalogs_->devIP2->c_str() );
		}
		if ( NULL != yhws1__msImportCatalogs_->devUser )
		{
			strcpy_s( sCatalogPara.szDev_User, LEN_USER, yhws1__msImportCatalogs_->devUser->c_str() );
		}
		if ( NULL != yhws1__msImportCatalogs_->devPwd )
		{
			strcpy_s( sCatalogPara.szDev_Pwd, LEN_PWD, yhws1__msImportCatalogs_->devPwd->c_str() );
		}
		if ( NULL != yhws1__msImportCatalogs_->devNO )
		{
			strcpy_s( sCatalogPara.szDev_NO, LEN_DEVID, yhws1__msImportCatalogs_->devNO->c_str() );
		}
		if ( NULL != yhws1__msImportCatalogs_->groupGBIDPrefixString )
		{
			strcpy_s( sCatalogPara.szgroupGBIDPrefixString, LEN_PREFIX, yhws1__msImportCatalogs_->groupGBIDPrefixString->c_str() );
		}
		if ( NULL != yhws1__msImportCatalogs_->groupGBIDSuffixValue )
		{
			sCatalogPara.ngroupGBIDSuffixValue = *yhws1__msImportCatalogs_->groupGBIDSuffixValue;	
		}
		if ( NULL != yhws1__msImportCatalogs_->posGBIDPrefixString )
		{
			strcpy_s( sCatalogPara.szposGBIDPrefixString, LEN_PREFIX, yhws1__msImportCatalogs_->posGBIDPrefixString->c_str() );
		}
		if ( NULL != yhws1__msImportCatalogs_->posGBIDSuffixValue )
		{
			sCatalogPara.nposGBIDSuffixValue = *yhws1__msImportCatalogs_->posGBIDSuffixValue;	
		}

		GLOG_PrintLog( g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, 
			"ParentID: %d, BaseIDIncrease: %d, DeviceType: %d, Dev_Port: %d，\
			Dev_Port2: %d, Dev_ID: %d, groupGBIDSuffixValue: %d, posGBIDSuffixValue: %d,\
			Dev_IP: %s, Dev_IP2: %s, Dev_User: %s, Dev_Pwd: %s,\
			Dev_NO: %s, groupGBIDPrefixString: %s, posGBIDPrefixString: %s ",
			sCatalogPara.nParentID, sCatalogPara.nBaseIDIncrease, sCatalogPara.nDeviceType, sCatalogPara.wDev_Port,\
			sCatalogPara.wDev_Port2, sCatalogPara.nDev_ID, sCatalogPara.ngroupGBIDSuffixValue, sCatalogPara.nposGBIDSuffixValue,\
			sCatalogPara.szDev_IP, sCatalogPara.szDev_IP2, sCatalogPara.szDev_User,	sCatalogPara.szDev_Pwd,	\
			sCatalogPara.szDev_NO, sCatalogPara.szgroupGBIDPrefixString, sCatalogPara.szposGBIDPrefixString
			);

		if( FALSE == g_pNetProtocol->NotifyImportCatalog( sCatalogPara, sResponseImportCatalog ) )
		{
			m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_IMPORT_CATALOGS_FAIL;
			*m_yhwsRespInfo.description = "msImportCatalogs failed";
		}

		*m_wsImportCatalogsResult.groupTotalCnt   = sResponseImportCatalog.nGroupTotalCnt;
		*m_wsImportCatalogsResult.groupSuccessCnt = sResponseImportCatalog.nGroupSuccessCnt;
		*m_wsImportCatalogsResult.posTotalCnt     = sResponseImportCatalog.nPosTotalCnt;
		*m_wsImportCatalogsResult.posSuccessCnt   = sResponseImportCatalog.nPosSuccessCnt;
	}
	else
	{
		m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_IMPORT_CATALOGS_FAIL;
		*m_yhwsRespInfo.description = "msImportCatalogs input is NULL";
	}

	yhws1__msImportCatalogsResponse_->return_ = &m_wsImportCatalogsResult;
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: Description:%s", __FUNCTION__, m_yhwsRespInfo.description->c_str());
	return SOAP_OK;

}

int CWServiceManager::msSearchDevice(yhws1__msSearchDevice *yhws1__msSearchDevice_, yhws1__msSearchDeviceResponse *yhws1__msSearchDeviceResponse_ )
{
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s In", __FUNCTION__);
	m_nWSResult = WS_ERROR_NOERROR;
	ReleaseSearchDevResultVec();
	if (NULL != yhws1__msSearchDevice_ )
	{
		*m_yhwsRespInfo.code = WS_ERROR_NOERROR;
		*m_yhwsRespInfo.description = WS_NOERROR_INFO;
		int nDeviceType = 0;
		if ( NULL != yhws1__msSearchDevice_->deviceType )
		{
			nDeviceType = *yhws1__msSearchDevice_->deviceType;
		}

		if (FALSE == g_pNetProtocol->SearchDevices( nDeviceType, m_wsSearchDeviceResult.deviceList ))
		{
			m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_SEARCH_DEV_FAIL;
			*m_yhwsRespInfo.description = "msSearchDevice failed";
		}
		else
		{
			*m_wsSearchDeviceResult.deviceCount = m_wsSearchDeviceResult.deviceList.size();
		}
	}
	else
	{
		m_nWSResult = *m_yhwsRespInfo.code = WS_ERROR_SEARCH_DEV_FAIL;
		*m_yhwsRespInfo.description = "msSearchDevice Input is NULL";
	}
	yhws1__msSearchDeviceResponse_->return_ = &m_wsSearchDeviceResult;
	GLOG_PrintLog(g_pGlobalIns->m_lLogHandle, LOG_LEVEL_INFO, "%s: Description:%s", __FUNCTION__, m_yhwsRespInfo.description->c_str());
	return SOAP_OK;

}