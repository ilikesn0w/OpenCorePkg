/** @file
  Apple System Info protocol implementation.

  Copyright (c) 2026, ilikesn0w. All rights reserved.
  SPDX-License-Identifier: BSD-3-Clause
**/

#ifndef OC_APPLE_SYSTEM_INFO_LIB_H
#define OC_APPLE_SYSTEM_INFO_LIB_H

#include <Protocol/AppleSystemInfo.h>

APPLE_SYSTEM_INFO_PROTOCOL *
OcAppleSystemInfoInstallProtocol (
  IN BOOLEAN  Reinstall
  );

#endif // OC_APPLE_SYSTEM_INFO_LIB_H
