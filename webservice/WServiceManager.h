/************************************************************************/
/*
web service server class.
*/
/************************************************************************/
#pragma once
#include "soapGeneralWSPortBindingService.h"
#include "WSParams.h"

class CWServiceManager : public GeneralWSPortBindingService, public CWSParams
{
public:
	CWServiceManager(bool bRelease);
	virtual ~CWServiceManager();

public:
	virtual	int run(int port);

//protected:
public:
	//override GeneralWSSoapBindingService
	static int http_get(struct soap * soap);

	GeneralWSPortBindingService *copy();
	//int main(_yhws1__main *yhws1__main, _yhws1__mainResponse *yhws1__mainResponse) { return SOAP_OK;}

    /// Web service operation 'msQueryServiceStatus' (returns error code or SOAP_OK)
	virtual	int msQueryServiceStatus(yhws1__msQueryServiceStatus *yhws1__msQueryServiceStatus, yhws1__msQueryServiceStatusResponse *yhws1__msQueryServiceStatusResponse);

	/// Web service operation 'msControlService' (returns error code or SOAP_OK)
	virtual	int msControlService(yhws1__msControlService *yhws1__msControlService, yhws1__msControlServiceResponse *yhws1__msControlServiceResponse);

	/// Web service operation 'msSetServer' (returns error code or SOAP_OK)
	virtual	int msSetServer(yhws1__msSetServer *yhws1__msSetServer, yhws1__msSetServerResponse *yhws1__msSetServerResponse);

	/// Web service operation 'msDeleteServer' (returns error code or SOAP_OK)
	virtual	int msDeleteServer(yhws1__msDeleteServer *yhws1__msDeleteServer, yhws1__msDeleteServerResponse *yhws1__msDeleteServerResponse);

	/// Web service operation 'msSetRecord' (returns error code or SOAP_OK)
	virtual	int msSetRecord(yhws1__msSetRecord *yhws1__msSetRecord, yhws1__msSetRecordResponse *yhws1__msSetRecordResponse);

	/// Web service operation 'msControlRecord' (returns error code or SOAP_OK)
	virtual	int msControlRecord(yhws1__msControlRecord *yhws1__msControlRecord, yhws1__msControlRecordResponse *yhws1__msControlRecordResponse);

	/// Web service operation 'msSetStreamTranscode' (returns error code or SOAP_OK)
	virtual	int msSetStreamTranscode(yhws1__msSetStreamTranscode *yhws1__msSetStreamTranscode_, yhws1__msSetStreamTranscodeResponse *yhws1__msSetStreamTranscodeResponse_);

	/// Web service operation 'msControlTranscode' (returns error code or SOAP_OK)
	virtual	int msControlTranscode(yhws1__msControlTranscode *yhws1__msControlTranscode_, yhws1__msControlTranscodeResponse *yhws1__msControlTranscodeResponse_);

	/// Web service operation 'msDataUpdateNotify' (returns error code or SOAP_OK)
	virtual	int msDataUpdateNotify(yhws1__msDataUpdateNotify *yhws1__msDataUpdateNotify_, yhws1__msDataUpdateNotifyResponse *yhws1__msDataUpdateNotifyResponse_);

	/// Web service operation 'msPTZLock' (returns error code or SOAP_OK)
	virtual	int msPTZLock(yhws1__msPTZLock *yhws1__msPTZLock, yhws1__msPTZLockResponse *yhws1__msPTZLockResponse);

	/// Web service operation 'msRebootHardware' (returns error code or SOAP_OK)
	virtual	int msRebootHardware(yhws1__msRebootHardware *yhws1__msRebootHardware, yhws1__msRebootHardwareResponse *yhws1__msRebootHardwareResponse);

	/// Web service operation 'msImportCatalogs' (returns error code or SOAP_OK)
	virtual	int msImportCatalogs(yhws1__msImportCatalogs *yhws1__msImportCatalogs_, yhws1__msImportCatalogsResponse *yhws1__msImportCatalogsResponse_);

	/// Web service operation 'msSearchDevice' (returns error code or SOAP_OK)
	virtual	int msSearchDevice(yhws1__msSearchDevice *yhws1__msSearchDevice_, yhws1__msSearchDeviceResponse *yhws1__msSearchDeviceResponse_);

	/// Web service operation 'msKeepAlive' (returns error code or SOAP_OK)
	virtual	int msKeepAlive(yhws1__msKeepAlive *yhws1__msKeepAlive, yhws1__msKeepAliveResponse *yhws1__msKeepAliveResponse);
};
