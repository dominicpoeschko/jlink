// JLinkDLL.h where SEGGER's library was not found when the build was configured (CMakeLists.txt): there is no J-Link,
// and every call says so. JLink::builtIn tells a program beforehand.
#include "JLinkDLL.h"

#include <cstdint>
#include <stdexcept>

namespace {
[[noreturn]] void absent() {
    throw std::runtime_error{
      "this program is built without SEGGER's J-Link library (libjlinkarm was not found when it "
      "was "
      "configured): it cannot use a J-Link"};
}
}   // namespace

int JLINK_EMU_GetNumDevices() { absent(); }

int JLINK_EMU_GetList(int,
                      EmuConnectInfo*,
                      int) {
    absent();
}

int JLINK_EMU_SelectByUSBSN(std::uint32_t) { absent(); }

[[gnu::noreturn]] void JLINK_EMU_SelectIPBySN(std::uint32_t) { absent(); }

std::uint32_t JLINK_GetSN() { absent(); }

[[gnu::noreturn]] void JLINK_EMU_GetProductName(char*,
                                                std::uint32_t) {
    absent();
}

int JLINK_GetHardwareVersion() { absent(); }

[[gnu::noreturn]] void JLINK_GetFirmwareString(char*,
                                               int) {
    absent();
}

char const* JLINK_OpenEx(void (*)(char const*),
                         void (*)(char const*)) {
    absent();
}

char JLINK_IsOpen() { absent(); }

int JLINK_TIF_Select(int) { absent(); }

[[gnu::noreturn]] void JLINK_SetSpeed(std::uint32_t) { absent(); }

char JLINK_IsConnected() { absent(); }

int JLINK_Connect() { absent(); }

char JLINK_IsHalted() { absent(); }

int JLINK_ReadMem(std::uint32_t,
                  std::uint32_t,
                  void*) {
    absent();
}

int JLINK_ReadMemHW(std::uint32_t,
                    std::uint32_t,
                    void*) {
    absent();
}

int JLINK_WriteU32(std::uint32_t,
                   std::uint32_t) {
    absent();
}

int JLINK_WriteMem(std::uint32_t,
                   std::uint32_t,
                   void const*) {
    absent();
}

std::uint32_t JLINK_ReadReg(int) { absent(); }

[[gnu::noreturn]] void JLINK_Halt() { absent(); }

[[gnu::noreturn]] void JLINK_Go() { absent(); }

int JLINK_ClrBPEx(unsigned) { absent(); }

int JLINK_ExecCommand(char const*,
                      char*,
                      int) {
    absent();
}

int JLINK_HasError() { absent(); }

[[gnu::noreturn]] void JLINK_Close() { absent(); }

char JLINK_SelectUSB(int) { absent(); }

char JLINK_SelectIP(char const*,
                    int) {
    absent();
}

int JLINK_Reset() { absent(); }

int JLINK_SetResetType(std::uint8_t) { absent(); }

[[gnu::noreturn]] void JLINK_ClrRESET() { absent(); }

[[gnu::noreturn]] void JLINK_SetRESET() { absent(); }

int JLINK_DownloadFile(char const*,
                       std::uint32_t) {
    absent();
}

int JLINK_RTTERMINAL_Control(std::uint32_t,
                             void*) {
    absent();
}

int JLINK_RTTERMINAL_Read(std::uint32_t,
                          char*,
                          std::uint32_t) {
    absent();
}

int JLINK_RTTERMINAL_Write(std::uint32_t,
                           char const*,
                           std::uint32_t) {
    absent();
}

char JLINK_WriteReg(int,
                    std::uint32_t) {
    absent();
}
