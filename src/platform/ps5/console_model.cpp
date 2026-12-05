// SPDX-License-Identifier: GPL-3.0-or-later
#include "platform/ps5/console_model.hpp"

#include <cstdint>
#include <cstdio>
#include <sys/types.h>

#include <sys/sysctl.h> // needs the types above

#include "platform/ps5/ps5_api.hpp"

namespace bluev
{

std::string consoleModelName()
{
    char model[1000] = "";

    if (sceKernelGetHwModelName(model) != 0)
    {
        model[0] = 0;
    }
    return model;
}

std::string consoleFirmwareVersion()
{
    std::uint32_t version = 0;
    std::size_t size = sizeof version;

    if (sysctlbyname("kern.sdk_version", &version, &size, nullptr, 0) != 0 || version == 0)
    {
        return {};
    }
    // 0x04030000 is 4.03: the digits are the hex digits of the two upper bytes
    char text[16];
    std::snprintf(text, sizeof text, "%x.%02x", version >> 24, (version >> 16) & 0xff);
    return text;
}

} // namespace bluev
