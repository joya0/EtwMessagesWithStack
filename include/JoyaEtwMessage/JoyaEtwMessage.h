#pragma once

// Copyright (c) 2026 Joya Systems.
// Licensed under the MIT License. See LICENSE in the repository root.

// =============================================================================
// 
// API for client code. See DemoEtwMain.cpp for example usage.
// 
// =============================================================================


#ifdef _KERNEL_MODE
#include <ntddk.h>
#include <ntstrsafe.h>
#else
#include <windows.h>
#include <stdio.h>
#endif
#include <TraceLoggingProvider.h>

#include <stdarg.h>


//
// Invoke EXACTLY ONCE at namespace scope in a single translation unit of the
// client program. Defines storage for the TraceLogging provider handle.
// Call JOYA_ETW_MESSAGE_REGISTER during initialization and
// JOYA_ETW_MESSAGE_UNREGISTER during shutdown.
//
#define JOYA_ETW_MESSAGE_DEFINE_PROVIDER()                                   \
    TRACELOGGING_DEFINE_PROVIDER(                                            \
        g_joyaEtwMessageProvider,                                            \
        "JoyaEtwMessage",                                                    \
        (0xAC3B553B, 0x3A61, 0x4426,                                         \
         0x8D, 0x5A, 0x6C, 0x89, 0x70, 0x26, 0xEE, 0xD7))

#define JOYA_ETW_MESSAGE_REGISTER()                                          \
    TraceLoggingRegister(g_joyaEtwMessageProvider)

#define JOYA_ETW_MESSAGE_UNREGISTER()                                        \
    TraceLoggingUnregister(g_joyaEtwMessageProvider)

#define JOYA_ETW_MESSAGE_WRITE_EVENT(name)                                   \
    TraceLoggingWrite(                                                       \
        g_joyaEtwMessageProvider,                                            \
        "JoyaEtwMessageEvent",                                               \
        TraceLoggingString((name), "Name"));                                 \

#define JOYA_ETW_MESSAGE_WRITE_MESSAGE(...)                                  \
    do {                                                                     \
        char joyaEtwMessage[JOYA_ETW_MESSAGE_MAX_MESSAGE_BYTES];             \
        JoyaEtwMessageFormatMessage(                                         \
            joyaEtwMessage,                                                  \
            sizeof(joyaEtwMessage),                                          \
            __VA_ARGS__);                                                    \
        TraceLoggingWrite(                                                   \
            g_joyaEtwMessageProvider,                                        \
            "JoyaEtwMessageEvent",                                           \
            TraceLoggingString(joyaEtwMessage, "Name"));                     \
    } while (0)

// =============================================================================
// 
// Internal implementation details. Client code should not reference these directly.
// 
// =============================================================================

// {AC3B553B-3A61-4426-8D5A-6C897026EED7}
TRACELOGGING_DECLARE_PROVIDER( g_joyaEtwMessageProvider );

#define JOYA_ETW_MESSAGE_PROVIDER_GUID_INIT                                  \
    { 0xAC3B553B, 0x3A61, 0x4426,                                            \
      { 0x8D, 0x5A, 0x6C, 0x89, 0x70, 0x26, 0xEE, 0xD7 } }

#define JOYA_ETW_MESSAGE_MAX_MESSAGE_BYTES 512u

static __inline void JoyaEtwMessageVFormatMessage(
    char* buffer,
    size_t buffer_size,
    const char* format,
    va_list args)
{
    if (buffer == 0 || buffer_size == 0) {
        return;
    }

    buffer[0] = '\0';

    if (format == 0) {
        return;
    }

#ifdef _KERNEL_MODE
    (void)RtlStringCbVPrintfA(buffer, buffer_size, format, args);
#else
    (void)vsnprintf_s(buffer, buffer_size, _TRUNCATE, format, args);
#endif
}

static __inline void JoyaEtwMessageFormatMessage(
    char* buffer,
    size_t buffer_size,
    const char* format,
    ...)
{
    va_list args;
    va_start(args, format);
    JoyaEtwMessageVFormatMessage(buffer, buffer_size, format, args);
    va_end(args);
}

#ifdef __cplusplus
namespace JoyaEtwMessage 
{
    // {AC3B553B-3A61-4426-8D5A-6C897026EED7}
    constexpr GUID kProviderGuid = JOYA_ETW_MESSAGE_PROVIDER_GUID_INIT;

    constexpr unsigned int kMaxMessageBytes = JOYA_ETW_MESSAGE_MAX_MESSAGE_BYTES;

    inline void FormatMessage(char* buffer, size_t buffer_size, const char* format, ...) noexcept {
      va_list args;
      va_start(args, format);
      JoyaEtwMessageVFormatMessage(buffer, buffer_size, format, args);
      va_end(args);
    }

}  // namespace JoyaEtwMessage
#endif
