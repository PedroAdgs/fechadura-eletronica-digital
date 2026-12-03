"""Extrai a tabela de montagem da netlist XML produzida pelo KiCad."""

import csv
import re
import sys
import xml.etree.ElementTree as ET


def ref_key(ref):
    prefix, number = re.fullmatch(r"([A-Z]+)(\d+)", ref).groups()
    return prefix, int(number)


def main(path):
    xml = ET.parse(path)
    pins = {}
    for net in xml.findall("nets/net"):
        name = net.attrib["name"].removeprefix("/")
        if name.startswith("unconnected-("):
            name = "NC"
        for node in net.findall("node"):
            ref, pin = node.get("ref"), node.get("pin")
            pins[(ref, pin)] = (node.get("pinfunction", ""), name)

    writer = csv.writer(sys.stdout, delimiter=";", lineterminator="\n")
    writer.writerow(("Referência", "Componente", "Pino", "Função", "Rede"))
    components = xml.findall("components/comp")
    for comp in sorted(components, key=lambda el: ref_key(el.get("ref"))):
        ref = comp.attrib["ref"]
        value = comp.findtext("value")
        number = {pin.get("num") for pin in comp.findall("units/unit/pins/pin")}
        for pin in sorted(number, key=int):
            function, net = pins[(ref, pin)]
            writer.writerow((ref, value, pin, function, net))


if __name__ == "__main__":
    main(sys.argv[1])
