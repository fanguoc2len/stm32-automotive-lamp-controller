#!/usr/bin/env python3
"""Regression checks for CubeMX, firmware integration, and CI configuration."""

from pathlib import Path
import unittest


ROOT = Path(__file__).resolve().parents[1]
IOC = (ROOT / "AutomotiveLampController.ioc").read_text(encoding="utf-8")
MAIN_H = (ROOT / "Core/Inc/main.h").read_text(encoding="utf-8")
MAIN_C = (ROOT / "Core/Src/main.c").read_text(encoding="utf-8")
MSP_C = (ROOT / "Core/Src/stm32f1xx_hal_msp.c").read_text(encoding="utf-8")
IT_C = (ROOT / "Core/Src/stm32f1xx_it.c").read_text(encoding="utf-8")
HAL_CONF = (ROOT / "Core/Inc/stm32f1xx_hal_conf.h").read_text(encoding="utf-8")


class ProjectConfigurationTests(unittest.TestCase):
    def test_both_lamp_outputs_are_distinct_and_boot_low(self):
        self.assertIn("#define LAMP_LEFT_Pin GPIO_PIN_5", MAIN_H)
        self.assertIn("#define LAMP_RIGHT_Pin GPIO_PIN_6", MAIN_H)
        self.assertIn("LAMP_LEFT_Pin | LAMP_RIGHT_Pin", MAIN_C)
        self.assertIn("GPIO_PIN_RESET", MAIN_C)
        self.assertIn("PA5.Signal=GPIO_Output", IOC)
        self.assertIn("PA6.Signal=GPIO_Output", IOC)

    def test_can_bitrate_and_pins_are_declared(self):
        self.assertIn("CAN.CalculateBaudRate=500000", IOC)
        self.assertIn("CAN.BS1=CAN_BS1_13TQ", IOC)
        self.assertIn("CAN.BS2=CAN_BS2_2TQ", IOC)
        self.assertIn("PA11.Signal=CAN_RX", IOC)
        self.assertIn("PA12.Signal=CAN_TX", IOC)

    def test_can_hal_and_interrupt_path_are_present(self):
        self.assertIn("#define HAL_CAN_MODULE_ENABLED", HAL_CONF)
        self.assertIn("HAL_CAN_RxFifo0MsgPendingCallback", MAIN_C)
        self.assertIn("USB_LP_CAN1_RX0_IRQHandler", IT_C)
        self.assertIn("HAL_CAN_IRQHandler(&hcan)", IT_C)
        self.assertIn("__HAL_RCC_CAN1_CLK_ENABLE", MSP_C)

    def test_filter_accepts_only_vehicle_status_data_frames(self):
        self.assertIn("APP_VEHICLE_STATUS_CAN_ID << 5U", MAIN_C)
        self.assertIn("FilterMaskIdHigh", MAIN_C)
        self.assertIn("FilterMaskIdLow = 0x0006U", MAIN_C)
        self.assertIn("header.IDE == CAN_ID_STD", MAIN_C)
        self.assertIn("header.RTR == CAN_RTR_DATA", MAIN_C)

    def test_swd_is_preserved(self):
        self.assertIn("PA13.Mode=Serial_Wire", IOC)
        self.assertIn("PA14.Mode=Serial_Wire", IOC)
        self.assertIn("__HAL_AFIO_REMAP_SWJ_NOJTAG", MSP_C)
        self.assertNotIn("__HAL_AFIO_REMAP_SWJ_DISABLE", MSP_C)

    def test_demo_frame_is_not_in_production_startup(self):
        self.assertNotIn("example_can", MAIN_C.lower())
        self.assertNotIn("Mô phỏng", MAIN_C)


if __name__ == "__main__":
    unittest.main()
