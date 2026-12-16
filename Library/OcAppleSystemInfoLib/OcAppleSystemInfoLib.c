/** @file
  Apple System Info protocol implementation.

  Copyright (c) 2026, ilikesn0w. All rights reserved.
  SPDX-License-Identifier: BSD-3-Clause
**/

#include <Uefi.h>

#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include <Library/OcMiscLib.h>

#include <Protocol/AppleSystemInfo.h>

//
// TODO: Make this customizable somehow.
//
STATIC BOOLEAN  mIsGibraltar = FALSE;

STATIC
BOOLEAN
EFIAPI
OcAppleSystemInfoIsGibraltar (
  VOID
  )
{
  return mIsGibraltar;
}

STATIC APPLE_SYSTEM_INFO_PROTOCOL  mAppleSystemInfo = {
  APPLE_SYSTEM_INFO_PROTOCOL_REVISION,
  OcAppleSystemInfoIsGibraltar
};

APPLE_SYSTEM_INFO_PROTOCOL *
OcAppleSystemInfoInstallProtocol (
  IN BOOLEAN  Reinstall
  )
{
  EFI_STATUS                  Status;
  APPLE_SYSTEM_INFO_PROTOCOL  *SysInfo;
  EFI_HANDLE                  NewHandle;

  if (Reinstall) {
    Status = OcUninstallAllProtocolInstances (&gAppleSystemInfoProtocolGuid);
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "OCASI: Uninstall failed - %r\n", Status));
      return NULL;
    }
  } else {
    Status = gBS->LocateProtocol (&gAppleSystemInfoProtocolGuid, NULL, (VOID **)&SysInfo);
    if (!EFI_ERROR (Status)) {
      return SysInfo;
    }
  }

  NewHandle = NULL;
  Status    = gBS->InstallMultipleProtocolInterfaces (
                     &NewHandle,
                     &gAppleSystemInfoProtocolGuid,
                     &mAppleSystemInfo,
                     NULL
                     );
  if (EFI_ERROR (Status)) {
    return NULL;
  }

  return &mAppleSystemInfo;
}
