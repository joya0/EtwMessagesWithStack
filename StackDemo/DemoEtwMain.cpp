#include <cstdio>

#include "JoyaEtwMessage/JoyaEtwMessage.h"

//
// Define exactly once per process
//
JOYA_ETW_MESSAGE_DEFINE_PROVIDER();


int main() 
{
    JOYA_ETW_MESSAGE_REGISTER();

    //
    // Fire some messages for WppViewer to collect
    //
    JOYA_ETW_MESSAGE_WRITE_EVENT("DemoStart");
    JOYA_ETW_MESSAGE_WRITE_EVENT("Checkpoint_A");
    JOYA_ETW_MESSAGE_WRITE_EVENT("Checkpoint_B");
    JOYA_ETW_MESSAGE_WRITE_EVENT("WorkItem_1");
    JOYA_ETW_MESSAGE_WRITE_EVENT("FinalEvent");

    const int work_item_count = 3;
    const bool queue_drained = true;
    const unsigned int elapsed_ms = 17;

    JOYA_ETW_MESSAGE_WRITE_MESSAGE("Queued work items: %d", work_item_count);
    JOYA_ETW_MESSAGE_WRITE_MESSAGE("Queue drained: %s", queue_drained ? "true" : "false");
    JOYA_ETW_MESSAGE_WRITE_MESSAGE("Batch %u completed in %u ms", 42u, elapsed_ms);

    //
    // Done
    //
    printf("[Producer] Done firing events.\n");

    JOYA_ETW_MESSAGE_UNREGISTER();

    return 0;
}
