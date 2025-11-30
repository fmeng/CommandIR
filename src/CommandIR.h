#pragma once

#include <Arduino.h>
#include <IRremote.h>

#include "CommandIdEnum.h"
#include "TypeArrayUtils.h"
#include "rtos/RTOSTaskWrapper.h"
#include "rtos/RTOSSupplyUtils.h"

class CommandIR : public RTOSTaskWrapper {
public:
    explicit CommandIR(const int irPin)
        : RTOSTaskWrapper("CommandIRTask", [this]() { this->setup(); }, [this]() { this->loop(); }),
          m_irPin(irPin) {
    }

private:
    int m_irPin;

    void setup() {
        IrReceiver.begin(m_irPin, DISABLE_LED_FEEDBACK);
        vTaskDelay(pdMS_TO_TICKS(100));
    }

    void loop() {
        if (IrReceiver.decode()) {
            uint64_t rawData = IrReceiver.decodedIRData.decodedRawData;
            if (rawData != 0) {
                RTOSSupplyUtils::sendMessageBufferTask(COMMAND_IR_RECV, reinterpret_cast<uint8_t *>(&rawData),
                                                       sizeof(rawData));
            }
            // 准备接收下一个信号
            IrReceiver.resume();
        }
    }
};
