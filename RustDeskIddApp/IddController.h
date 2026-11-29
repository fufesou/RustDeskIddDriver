#pragma once
#include <Windows.h>
#include <tchar.h>
#include <swdevice.h>
#include <setupapi.h>
#include <cfgmgr32.h>
#include "../RustDeskIddDriver/DisplayProfile.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const GUID GUID_DEVINTERFACE_IDD_DRIVER_DEVICE;
DWORD OpenDisplayInterface(HDEVINFO devices, SP_DEVICE_INTERFACE_DATA* entry, HANDLE* handle);
int RunDisplayCommand(int argc, wchar_t** argv, const wchar_t* adapter);
typedef struct {
    CtlMonitorIdentity Display;
    GUID AttachmentId;
    WCHAR AdapterId[MAX_DEVICE_ID_LEN];
} SessionMonitor;
BOOL PlugInProfile(UINT connector, const wchar_t* adapter, SessionMonitor* added);
DWORD DisconnectProfile(const SessionMonitor* monitor);

/**
 * @brief Install or Update RustDeskIddDriver.
 *
 * @param fullInfPath [in] Full path of the driver inf file.
 * @param rebootRequired [out] Indicates whether a restart is required.
 *
 * @return TRUE/FALSE. If FALSE returned, error message can be retrieved by GetLastMsg()
 * 
 * @see GetLastMsg#GetLastMsg
 */
BOOL InstallUpdate(LPCTSTR fullInfPath, PBOOL rebootRequired);

/**
 * @brief Uninstall RustDeskIddDriver.
 *
 * @param fullInfPath [in] Full path of the driver inf file.
 * @param rebootRequired [out] Indicates whether a restart is required.
 *
 * @return TRUE/FALSE. If FALSE returned, error message can be retrieved by GetLastMsg()
 *
 * @see GetLastMsg#GetLastMsg
 */
BOOL Uninstall(LPCTSTR fullInfPath, PBOOL rebootRequired);

typedef struct {
    HSWDEVICE handle;
    WCHAR instanceId[MAX_DEVICE_ID_LEN];
} SoftwareDevice;

BOOL DeviceCreateWithLifetime(const SW_DEVICE_LIFETIME* lifetime, SoftwareDevice* device);
// After a successful close, instanceId identifies the removed device or is empty if none was present.
BOOL DeviceClose(SoftwareDevice* device);

typedef struct _MonitorMode {
    DWORD width;
    DWORD height;
    // Sync affects frequency.
    DWORD sync;
} MonitorMode;
BOOL UpdateProfileModes(const SessionMonitor* monitor, UINT count, const MonitorMode* modes);

/**
 * @brief Get last error message.
 *
 * @return Message string. The string is at most 1024 bytes.
 *
 */
const char* GetLastMsg(void);

#ifdef __cplusplus
}
#endif
