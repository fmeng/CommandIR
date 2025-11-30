#pragma once

#define COMMAND_ID_LIST \
X(COMMAND_IR_RECV)     /*ir*/

#include <Arduino.h>
#include "CommandIdEnum.h"
#include "CommandIR.h"

void consumeCommandIr(CommandIdEnum commandId, uint64_t value);

inline void internal_consumeCommandIr(const CommandIdEnum commandId, const uint8_t *p_commandValue, size_t valueSize) {
    const uint64_t value = TypeArrayUtils<uint64_t>::bytes2ObjCopy(p_commandValue, sizeof(uint64_t));
    consumeCommandIr(commandId, value);
}

REGISTER_COMMAND_HANDLER(CommandIdEnum::COMMAND_IR_RECV, internal_consumeCommandIr);
