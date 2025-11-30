#include "ProjectTemplateCommandIR.h"
#include "EspMapping.h"

#define PRINT_RECV_DTO_DATA

CommandIR commandIr(MP_D4);

void consumeCommandIr(CommandIdEnum commandId, uint64_t value) {
#ifdef PRINT_RECV_DTO_DATA
    Serial.print("consumeCommandIr: ");
    Serial.print(", commandId: ");
    Serial.print(commandIdToStr(commandId));
    Serial.print(", value: ");
    Serial.print(value);
    Serial.print(", HEX: ");
    Serial.print(value, HEX);
    Serial.println();
#endif
}

void setup() {
#ifdef LOG_DEBUG
    Serial.begin(115200);
#endif
    commandIr.start(0, 3, -1, true);
}

void loop() {
    RTOSLooperMessageBuffer::instance().loop();
}
