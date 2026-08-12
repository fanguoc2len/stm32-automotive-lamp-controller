#!/usr/bin/env python3
"""Source-level regression checks for the two physical lamp GPIO channels."""

from pathlib import Path
import unittest


ROOT = Path(__file__).resolve().parents[1]
IOC = (ROOT / "AutomotiveLampController.ioc").read_text(encoding="utf-8")
MAIN_H = (ROOT / "Core/Inc/main.h").read_text(encoding="utf-8")
MAIN_C = (ROOT / "Core/Src/main.c").read_text(encoding="utf-8")


class LampGpioConfigurationTests(unittest.TestCase):
    def test_cubemx_configures_both_outputs(self):
        self.assertIn("PA5.Signal=GPIO_Output", IOC)
        self.assertIn("PA6.Signal=GPIO_Output", IOC)
        self.assertIn("Mcu.PinsNb=4", IOC)

    def test_header_maps_left_and_right_to_distinct_pins(self):
        self.assertIn("#define LAMP_LEFT_Pin GPIO_PIN_5", MAIN_H)
        self.assertIn("#define LAMP_RIGHT_Pin GPIO_PIN_6", MAIN_H)

    def test_gpio_initialization_covers_both_channels(self):
        both_pins = "LAMP_LEFT_Pin | LAMP_RIGHT_Pin"
        self.assertGreaterEqual(MAIN_C.count(both_pins), 2)
        self.assertIn("GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP", MAIN_C)

    def test_hardware_writer_uses_each_logical_state(self):
        self.assertIn("lamps[LAMP_LEFT].output_on", MAIN_C)
        self.assertIn("lamps[LAMP_RIGHT].output_on", MAIN_C)
        self.assertIn("LAMP_LEFT_GPIO_Port", MAIN_C)
        self.assertIn("LAMP_RIGHT_GPIO_Port", MAIN_C)


if __name__ == "__main__":
    unittest.main()
