"""Confere ligações críticas por número de pino, a partir da netlist exportada.

As referências abaixo vêm das funções dos pinos dos datasheets e do contrato de
placa. Este ensaio não lê nem regenera a tabela CSV de montagem.
"""

import sys
import xml.etree.ElementTree as ET


def main(path):
    tree = ET.parse(path)
    nets = {
        (node.attrib["ref"], int(node.attrib["pin"])): net.attrib["name"].removeprefix("/")
        for net in tree.findall("nets/net")
        for node in net.findall("node")
    }
    checked = 0

    def pins(ref, expected):
        nonlocal checked
        for pad, signal in expected.items():
            actual = nets.get((ref, pad), "")
            if actual.startswith("unconnected-("):
                actual = "NC"
            if actual != signal:
                raise SystemExit(f"{ref}.{pad}: esperado {signal}, ligado a {actual or 'nenhuma rede'}")
            checked += 1

    # Alimentação dos DIP. Os DIP-16 têm terra no pino 8.
    for ref in ("U1", "U2", "U6", "U7", "U8", "U9"):
        pins(ref, {7: "GND", 14: "+5V"})
    for ref in ("U4", "U5", "U10", "U11"):
        pins(ref, {8: "GND", 16: "+5V"})

    pins("A1", {4: "GND", 5: "UART_RX", 6: "UART_TX", 7: "PAR", 8: "VALID_SCAN",
                27: "+5V", 29: "GND", 30: "NC"})
    for bit in range(4):
        pins("A1", {11 + bit: f"ID{bit}", 19 + bit: f"CONF{bit}"})
        pins("SW1", {1 + bit: "GND", 8 - bit: f"NT{bit}"})
        pins("RN1", {2 + bit: f"ID{bit}", 6 + bit: f"CONF{bit}"})
        pins("RN2", {5 + bit: f"NT{bit}"})
    pins("RN1", {1: "GND"})
    pins("RN2", {1: "+5V", 9: "NC"})
    pins("R38", {1: "PAR", 2: "GND"})
    pins("R39", {1: "VALID_SCAN", 2: "GND"})
    pins("J1", {1: "GND", 2: "SENSOR_RD", 3: "SENSOR_TD", 4: "+5V"})
    pins("U1", {1: "BTN_RAW", 2: "BTN_EXIT", 3: "DOOR_RAW", 4: "DOOR_CLOSED", 5: "TAMP_RAW",
                6: "NT", 8: "COIL_WINDOW", 9: "COIL_SENSE", 10: "RX_INV", 11: "SENSOR_TD",
                12: "UART_RX", 13: "RX_INV"})
    pins("R1", {1: "UART_TX", 2: "SENSOR_RD"})
    pins("R17", {1: "SENSOR_RD", 2: "GND"})
    pins("R2", {1: "SENSOR_TD", 2: "GND"})
    for index, stem in enumerate(("BTN", "DOOR", "TAMP")):
        wire, raw = f"{stem}_WIRE", f"{stem}_RAW"
        pins(f"J{2 + index}", {1: "GND", 2: wire})
        pins(f"R{3 + index}", {1: wire, 2: raw})
        pins("RN2", {2 + index: raw})
        pins(f"C{1 + index}", {1: raw, 2: "GND"})

    pins("U4", {7: "+5V", 9: "CARRY"})
    pins("U5", {1: "GND", 9: "GND", 11: "GND", 14: "GND",
                2: "GND", 3: "+5V", 4: "GND", 5: "ID_NONZERO", 6: "NC", 7: "NC"})
    for bit, (a, b, s, cmp, bcd) in enumerate(zip(
        (5, 3, 14, 12), (6, 2, 15, 11), (4, 1, 13, 10), (10, 12, 13, 15), (7, 1, 2, 6)
    )):
        pins("U4", {a: f"CONF{bit}", b: f"NT{bit}", s: f"DIFF{bit}"})
        pins("U5", {cmp: f"ID{bit}"})
        pins("U11", {bcd: f"ID{bit}"})
    pins("U2", {1: "ID0", 2: "ID1", 3: "X01", 4: "ID2", 5: "ID3", 6: "X23",
                9: "X01", 10: "X23", 8: "X_ID", 12: "X_ID", 13: "PAR", 11: "E_PAR"})
    pins("U6", {1: "ID_NONZERO", 2: "NI3", 3: "ID_OK", 4: "VALID_SCAN", 5: "CARRY",
                6: "VQ", 9: "ID_OK", 10: "PAR_OK", 8: "BIO_OK", 12: "BIO_OK", 13: "VQ", 11: "AUTH"})
    pins("U7", {1: "DOOR_CLOSED", 2: "NT", 3: "LOCK_OK", 4: "LOCK_OK", 5: "REQ", 6: "UNLOCK",
                9: "E_PAR", 10: "VALID_SCAN", 8: "PAR_ERR",
                12: "UNLOCK", 13: "COIL_WINDOW", 11: "COIL_DRIVE"})
    pins("U8", {1: "AUTH", 2: "BTN_EXIT", 3: "REQ", 4: "TAMPER", 5: "FORCED", 6: "ALARM",
                9: "GND", 10: "GND", 8: "NC", 12: "GND", 13: "GND", 11: "NC"})
    pins("U9", {1: "FORCED", 2: "REQ", 3: "DOOR_CLOSED", 5: "ID3", 6: "ID3", 4: "NI3",
                8: "E_PAR", 9: "E_PAR", 10: "PAR_OK", 11: "NT", 12: "NT", 13: "TAMPER"})

    pins("U10", {1: "ID0", 2: "ID1", 3: "ID2", 4: "GND", 5: "GND", 6: "AUTH", 15: "NC"})
    for user, pad in enumerate((14, 13, 12, 11, 10, 9, 7), 1):
        pins("U10", {pad: f"USER_N{user}"})
        pins(f"D{user}", {1: f"USER_N{user}", 2: "LED_USER_A"})
    pins("R16", {1: "+5V", 2: "LED_USER_A"})
    pins("R23", {1: "PAR_ERR", 2: "LED_A8"})
    pins("D8", {1: "GND", 2: "LED_A8"})
    pins("U11", {3: "+5V", 4: "VALID_SCAN", 5: "GND"})
    for index, (segment, output, display) in enumerate(zip("ABCDEFG",
        (13, 12, 11, 10, 9, 15, 14), (7, 6, 4, 2, 1, 9, 10))):
        pins("U11", {output: f"SEG_{segment}"})
        pins(f"R{9 + index}", {1: f"SEG_{segment}", 2: f"LED_{segment}"})
        pins("DS1", {display: f"LED_{segment}"})
    pins("DS1", {3: "GND", 8: "GND", 5: "NC"})

    pins("J6", {1: "12V_IN", 2: "GND"})
    pins("F1", {1: "12V_IN", 2: "+12V"})
    pins("U12", {1: "+12V", 2: "GND", 3: "+5V", 4: "GND"})
    pins("C5", {1: "+5V", 2: "GND"})
    pins("C6", {1: "+12V", 2: "GND"})
    pins("C19", {1: "+5V", 2: "COIL_TIME"})
    pins("R24", {1: "UNLOCK", 2: "COIL_TIME"})
    pins("R25", {1: "COIL_TIME", 2: "COIL_SENSE"})
    pins("R26", {1: "COIL_DRIVE", 2: "G_LOCK"})
    pins("R28", {1: "G_LOCK", 2: "GND"})
    pins("Q1", {1: "G_LOCK", 2: "D_LOCK", 3: "GND"})
    pins("R27", {1: "ALARM", 2: "B_BUZZ"})
    pins("R29", {1: "B_BUZZ", 2: "GND"})
    pins("Q2", {1: "D_BUZZ", 2: "B_BUZZ", 3: "GND"})
    pins("D9", {1: "+12V", 2: "D_LOCK"})  # 1 = cátodo do 1N5819
    pins("J7", {1: "+12V", 2: "D_LOCK"})
    pins("D10", {1: "+5V", 2: "D_BUZZ"})
    pins("BZ1", {1: "+5V", 2: "D_BUZZ"})

    for capacitor in (8, 9, 11, 12, 13, 14, 15, 16, 17, 18):
        pins(f"C{capacitor}", {1: "+5V", 2: "GND"})
    values = {c.attrib["ref"]: c.findtext("value") for c in tree.findall("components/comp")}
    critical = {"R1": "330R", "R17": "560R", "R24": "27k / 1%", "R25": "10k",
                "C19": "100u / 10V", "R26": "1.5k", "R28": "330k",
                "R27": "1.2k", "R29": "47k", "D9": "1N5819", "Q2": "BC337-40"}
    for ref, value in critical.items():
        if values.get(ref) != value:
            raise SystemExit(f"{ref}: esperado {value}, encontrado {values.get(ref)}")

    print(f"Pinagem: {checked} ligações e {len(critical)} valores críticos verificados na netlist")


if __name__ == "__main__":
    main(sys.argv[1])
