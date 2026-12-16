SHELL := /bin/bash
.DEFAULT_GOAL := verificar

GHDL ?= ghdl
LOGISIM_JAR ?= $(HOME)/.local/share/trabalho-led-tools/logisim.jar
KICAD ?= kicad-cli
NGSPICE ?= ngspice
ARDUINO ?= arduino-cli
FQBN := arduino:avr:nano:cpu=atmega328

.PHONY: verificar vhdl logisim firmware kicad pcb spice pdf fabricacao
verificar: vhdl logisim firmware kicad pcb spice

vhdl:
	mkdir -p build/vhdl
	cd build/vhdl && $(GHDL) -a --std=08 ../../vhdl/fechadura.vhd ../../vhdl/tb_fechadura.vhd ../../vhdl/tb_ciclo.vhd
	cd build/vhdl && $(GHDL) -r --std=08 tb_fechadura --assert-level=error
	cd build/vhdl && $(GHDL) -r --std=08 tb_ciclo --assert-level=error
	cd build/vhdl && $(GHDL) synth --std=08 fechadura > fechadura-synth.vhd

logisim:
	mkdir -p build
	python3 testes/vetores_logisim.py > build/logisim-vetores.txt
	java -Xmx1g -cp "$(LOGISIM_JAR)" testes/SimulaLogisim.java logisim/fechadura.circ build/logisim-vetores.txt

firmware:
	mkdir -p build
	$(CXX) -std=c++17 -Wall -Wextra -Werror -Itestes/arduino testes/ponte.cpp -o build/teste-ponte
	build/teste-ponte
	$(ARDUINO) compile --fqbn $(FQBN) --warnings default --build-path "$(CURDIR)/build/nano" firmware/ponte

kicad:
	mkdir -p build
	$(KICAD) sch erc --severity-all --exit-code-violations -o build/erc.rpt kicad/fechadura.kicad_sch
	$(KICAD) sch export netlist --format kicadxml -o build/rede.xml kicad/fechadura.kicad_sch
	python3 testes/pinagem.py build/rede.xml
	python3 testes/interconexoes.py build/rede.xml > build/interconexoes.csv
	diff -u docs/interconexoes.csv build/interconexoes.csv

pcb:
	mkdir -p build
	$(KICAD) pcb drc --schematic-parity --severity-all --exit-code-violations -o build/drc.rpt kicad/fechadura.kicad_pcb

spice:
	mkdir -p build
	cd build && $(NGSPICE) -b ../testes/janela.cir > janela.log
	cd build && $(NGSPICE) -b ../testes/estagio-pcb.cir > estagio-pcb.log

pdf:
	mkdir -p build
	$(KICAD) sch export pdf -o build/fechadura.pdf kicad/fechadura.kicad_sch

fabricacao: pcb
	mkdir -p build/fabricacao-rev3.0
	$(KICAD) pcb export gerbers --output build/fabricacao-rev3.0/ --subtract-soldermask --layers F.Cu,In1.Cu,In2.Cu,B.Cu,F.Mask,B.Mask,F.Silkscreen,B.Silkscreen,Edge.Cuts kicad/fechadura.kicad_pcb
	$(KICAD) pcb export drill --output build/fabricacao-rev3.0/ --format excellon --excellon-separate-th --generate-report --report-path build/furacao-rev3.0.rpt kicad/fechadura.kicad_pcb
