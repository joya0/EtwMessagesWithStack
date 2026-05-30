# How to view call stack info for ETW Messages

This repository contains a small Visual Studio solution that shows how to generate ETW messages with call stack info using the `JoyaEtwMessage.h` mini library.

`JoyaEtwMessage.h` is a single header wrapper around TraceLogging. It writes simple named ETW events that can be captured with call stacks enabled. The included `StackDemo` project registers the provider, writes several events, writes formatted messages, and unregisters the provider before exit.

To view the messages and stack frames, Download WPPViewer Studio from Joya Systems:

https://joyasystems.com/wppviewer-studio

<a href="WppViewer-EtwStacks.png">
  <img src="WppViewer-EtwStacks.png" alt="WPPViewer Studio showing ETW messages with stack traces" width="100%">
</a>

## Files

- `include/JoyaEtwMessage/JoyaEtwMessage.h`: the reusable header
- `StackDemo/DemoEtwMain.cpp`: example producer code
- `StackDemo/StackDemo.vcxproj`: standalone Visual Studio C++ project
- `EtwMessagesWithStack.sln`: Visual Studio solution

## Build The Demo

1. Open `EtwMessagesWithStack.sln` in Visual Studio 2022.
2. Select `Debug|x64` or `Release|x64`.
3. Build the `StackDemo` project.
4. Run `StackDemo.exe` while an ETW capture session is collecting the provider.

The demo writes events named `DemoStart`, `Checkpoint_A`, `Checkpoint_B`, `WorkItem_1`, and `FinalEvent`. It also writes formatted messages using `JOYA_ETW_MESSAGE_WRITE_MESSAGE`.

## Use The Header In Your Code

1. Copy `include/JoyaEtwMessage/JoyaEtwMessage.h` into your source tree.
2. Add the folder that contains `JoyaEtwMessage.h` to your C++ include path.
3. Include the header from the files that need to write messages:

   ```cpp
   #include "JoyaEtwMessage/JoyaEtwMessage.h"
   ```

4. In exactly one `.cpp` file, define the provider:

   ```cpp
   JOYA_ETW_MESSAGE_DEFINE_PROVIDER();
   ```

5. During application startup, register the provider:

   ```cpp
   JOYA_ETW_MESSAGE_REGISTER();
   ```

6. Write named events when important work happens:

   ```cpp
   JOYA_ETW_MESSAGE_WRITE_EVENT("LoadStarted");
   JOYA_ETW_MESSAGE_WRITE_EVENT("CacheMiss");
   ```

7. Write formatted messages when a value matters:

   ```cpp
   JOYA_ETW_MESSAGE_WRITE_MESSAGE("Loaded %u items in %u ms", itemCount, elapsedMs);
   ```

8. During shutdown, unregister the provider:

   ```cpp
   JOYA_ETW_MESSAGE_UNREGISTER();
   ```

9. Link with `advapi32.lib`. Visual Studio projects can add this under `Linker > Input > Additional Dependencies`.

## Capture And View Stack Traces

The messages are written through ETW. To make the call stacks useful, collect the provider with stack walking enabled.

Download WPPViewer Studio from Joya Systems:

https://joyasystems.com/wppviewer-studio

Use WPPViewer Studio to open the captured ETL file and extract the stack traces emitted by these messages.

## Notes

- Define `JOYA_ETW_MESSAGE_DEFINE_PROVIDER()` only once in the process.
- Call `JOYA_ETW_MESSAGE_REGISTER()` before writing events.
- Call `JOYA_ETW_MESSAGE_UNREGISTER()` before the process exits.
- `JOYA_ETW_MESSAGE_WRITE_MESSAGE` formats into a fixed 512 byte buffer.
- The provider name is `JoyaEtwMessage`.
- The provider GUID is `AC3B553B-3A61-4426-8D5A-6C897026EED7`.

## License

This project is licensed under the MIT License. See `LICENSE`.
