/************************************************************************/
/*
web service 集合所有参数类
*/
/************************************************************************/
#pragma once


typedef struct _WS_LOCTION_INFO_S
{
	string strRegionID;
	string strRegionName;
	_WS_LOCTION_INFO_S()
	{
		strRegionID   = "";
		strRegionName = "";
	}
}WS_LOCTION_INFO_S, *LPWS_LOCTION_INFO_S;

typedef struct _WS_SERVER_INFO_S
{
	string serverNo;
	string serverName;
	string serverIP;
	string mcmsIp;
	string scmsIp;
	string strGBGatewayIP;
	string wsUrl;
	string reportIP;
	string recordPath;
	string ftpInfo;
	string serverDesc;
	string subscribeType;
	string reserved;
	string strRegionID;
	int serverType;
	int serverPort;
	int mcmsPort;
	int scmsPort;
	int nGBGatewayPort;
	int wsPort;
	int actLog;
	int debugLog;
	int realtimeMax;
	int playbackMax;
	int nTranscodeMax;
	int streamTransferMax;
	int spaceReserved;
	int rtsp;
	int castType;
	int startCode;
	_WS_SERVER_INFO_S()
	{
		serverNo = "";
		serverName = "";
		serverIP = "";
		mcmsIp = "";
		scmsIp = "";
		wsUrl = "";
		reportIP = "";
		recordPath = "";
		ftpInfo = "";
		subscribeType = "";
		reserved = "";
		serverType = 0;
		serverPort = 0;
		mcmsPort = 0;
		scmsPort = 0;
		wsPort = 0;
		actLog = 0;
		debugLog = 0;
		realtimeMax = 0;
		playbackMax = 0;
		nTranscodeMax = 0;
		streamTransferMax = 0;
		spaceReserved = 0;
		rtsp = 0;
		castType = 0;
		startCode = 0;
		strRegionID = "";
	}
}WS_SERVER_INFO_S, *LPWS_SERVER_INFO_S;

typedef struct _WS_DICTIONARY_INFO_S
{
	string zmc;
	string mc;
	string sybj;
	int zbh;
	int bh;
	_WS_DICTIONARY_INFO_S()
	{
		zmc = "";
		mc = "";
		sybj = "";
		zbh = 0;
		bh = 0;
	}
}WS_DICTIONARY_INFO_S, *LPWS_DICTIONARY_INFO_S;

typedef struct _WS_PRIVILEGE_INFO_S
{
	string userName;
	string posID;
	int priValue;
	string strRegionID;
	_WS_PRIVILEGE_INFO_S()
	{
		userName = "";
		posID    = "";
		strRegionID = "";
		priValue = 0;
	}
}WS_PRIVILEGE_INFO_S, *LPWS_PRIVILEGE_INFO_S;

typedef struct _WS_DEVICE_INFO_S
{
	string deviceID;
	string deviceID2;
	string deviceIP;
	string deviceIP2;
	string username;
	string password;
	string reserved2;
	string strRegionID;
	int deviceType;
	int devicePort;
	int devicePort2;
	int reserved1;
	_WS_DEVICE_INFO_S()
	{
		deviceID = "";
		deviceID2 = "";
		deviceIP = "";
		deviceIP2 = "";
		username = "";
		password = "";
		reserved2 = "";
		strRegionID = "";
		deviceType = 0;
		devicePort = 0;
		devicePort2 = 0;
		reserved1 = 0;
	}
}WS_DEVICE_INFO_S, *LPWS_DEVICE_INFO_S;

typedef struct _WS_USER_INFO_S
{
	string userName;
	int level;
	string strRegionID;
	_WS_USER_INFO_S()
	{
		userName = "";
		strRegionID = "";
		level = 0;
	}
}WS_USER_INFO_S, *LPWS_USER_INFO_S;

typedef struct _WS_RECORD_POS_INFO_S
{
	string strPosNO;
	string strServerNo;
	int nStreamType;
	int nProtectRecord;
	string strStartDate;
	string strEndDate;
	string strReserved;
	_WS_RECORD_POS_INFO_S()
	{
		strPosNO = "";
		strServerNo = "";
		nStreamType = 0;
		nProtectRecord = 0;
		strStartDate = "";
		strEndDate = "";
		strReserved = "";
	}
} WS_RECORD_POS_INFO_S, *LPWS_RECORD_POS_INFO_S;

typedef struct _WS_ENCODE_POS_INFO_S
{
	string strPosNO;
	int nEncodeType;
	int nIFrameInterval;
	int nBitrateControl;
	int nBitrate;
	int nImageQuality;
	int nImageResolution;
	string strReserved;

	_WS_ENCODE_POS_INFO_S()
	{
		strPosNO = "";
		nEncodeType = 0;
		nIFrameInterval = 0;
		nBitrateControl = 0;
		nBitrate = 0;
		nImageQuality = 0;
		nImageResolution = 0;
		strReserved = "";
	}
} WS_ENCODE_POS_INFO_S, *LPWS_ENCODE_POS_INFO_S;

class CWSParams
{
public:
	CWSParams();
	virtual ~CWSParams();

	BOOL InitParameter();
	void UnInitParameter();

	//////////////////////////////////////////////////////////////////////////
	void ReleaseServiceStatusVec();
	void ReleaseSearchDevResultVec();

public:
	//////////////////////////////////////////////////////////////////////////
	//响应VSRMS查询、设置的参数定义
	int m_nWSResult;
	string m_strFailed;
	yhws3__RespInfo m_yhwsRespInfo;
	yhws3__ServiceStatusResult    m_wsServiceStatusResult;
	yhws3__SetRecordResult        m_wsSetRecordResult;
	yhws3__ControlRecordResult    m_wsControlRecordResult;
	yhws3__SetStreamConvertResult m_wsSetStreamConvertResult;
	yhws3__ControlConvertResult   m_wsControlConvertResult;
	yhws3__ImportCatalogsResult   m_wsImportCatalogsResult;
	yhws3__SearchDeviceResult     m_wsSearchDeviceResult;
	
};