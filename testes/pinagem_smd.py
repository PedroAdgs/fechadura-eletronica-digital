"""Confere o ATmega TQFP, o ISP e as conexões herdadas da placa de 12 bits."""

import sys
import xml.etree.ElementTree as ET


def pinout(path):
    return {
        (pad.attrib["ref"], int(pad.attrib["pin"])): net.attrib["name"].removeprefix("/")
        for net in ET.parse(path).findall("nets/net")
        for pad in net.findall("node")
    }


def main(original_path, smd_path):
    original = pinout(original_path)
    smd = pinout(smd_path)
    added = {
        "U17": {
            1: "UART_TX", 2: "PAR", 3: "GND", 4: "+5V", 5: "GND", 6: "+5V",
            7: "XTAL1", 8: "XTAL2", 9: "VALID_SCAN", 10: "ID_SER", 11: "ID_CLOCK",
            12: "ID0", 13: "ID1", 14: "ID2", 15: "ID3", 16: "ID_LATCH", 17: "ISP_SCK",
            18: "+5V", 19: "GND", 20: "AREF_MCU", 21: "GND", 22: "GND", 23: "CONF0",
            24: "CONF1", 25: "CONF2", 26: "CONF3", 27: "ID_OE_N", 28: "MCU_PC5",
            29: "RESET_MCU", 30: "MCU_PD0", 31: "MCU_PD1", 32: "UART_RX",
        },
        "J8": {1: "ID_LATCH", 2: "+5V", 3: "ISP_SCK", 4: "ID3", 5: "RESET_MCU", 6: "GND"},
        "X1": {1: "XTAL1", 2: "GND", 3: "XTAL2", 4: "GND"},
        "C24": {1: "+5V", 2: "GND"},
        "C25": {1: "+5V", 2: "GND"},
        "C26": {1: "+5V", 2: "GND"},
        "C27": {1: "AREF_MCU", 2: "GND"},
        "C28": {1: "XTAL1", 2: "GND"},
        "C29": {1: "XTAL2", 2: "GND"},
        "R45": {1: "+5V", 2: "RESET_MCU"},
        "R46": {1: "ISP_SCK", 2: "MCU_FAULT_LED"},
        "R47": {1: "MCU_PC5", 2: "GND"},
        "R48": {1: "MCU_PD0", 2: "GND"},
        "R49": {1: "MCU_PD1", 2: "GND"},
        "R50": {1: "ISP_SCK", 2: "GND"},
        "D12": {1: "GND", 2: "MCU_FAULT_LED"},
    }
    inherited = {pad: net for pad, net in original.items() if pad[0] != "A1"}
    expected = {
        **inherited,
        **{(ref, pin): net for ref, pins in added.items() for pin, net in pins.items()},
    }
    for ref, pin in sorted(expected.keys() | smd.keys()):
        pad = (ref, pin)
        if expected.get(pad) != smd.get(pad):
            raise SystemExit(
                f"{ref}.{pin}: esperado {expected.get(pad)!r}, ligado a {smd.get(pad)!r}"
            )
    print(f"Pinagem SMD: {len(inherited)} pinos herdados e {len(smd) - len(inherited)} pinos novos conferidos")


if __name__ == "__main__":
    main(*sys.argv[1:])
