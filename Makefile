SHELL := /bin/bash
.DEFAULT_GOAL := verificar

GHDL ?= ghdl
LOGISIM_JAR ?= $(HOME)/.local/share/trabalho-led-tools/logisim.jar
KICAD ?= kicad-cli
NGSPICE ?= ngspice
ARDUINO ?= arduino-cli
FQBN := arduino:avr:nano:cpu=atmega328

.PHONY: verificar vhdl logisim firmware kicad pcb spice pdf fabricacao
verificar: vhdl logisim firmware kicad pcb spice pcb-smd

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

SMD_PROJECT := kicad/fechadura-smd
SMD_OUT := build/smd
SMD_CAM := $(SMD_OUT)/fabricacao

.PHONY: pcb-smd fabricacao-smd
pcb-smd:
	mkdir -p $(SMD_OUT)
	$(KICAD) sch erc --severity-all --exit-code-violations -o $(SMD_OUT)/erc.rpt $(SMD_PROJECT).kicad_sch
	$(KICAD) sch export netlist --format kicadxml -o $(SMD_OUT)/rede-base.xml kicad/fechadura.kicad_sch
	$(KICAD) sch export netlist --format kicadxml -o $(SMD_OUT)/rede.xml $(SMD_PROJECT).kicad_sch
	python3 testes/pinagem_smd.py $(SMD_OUT)/rede-base.xml $(SMD_OUT)/rede.xml
	python3 testes/interconexoes.py $(SMD_OUT)/rede.xml > $(SMD_OUT)/interconexoes.csv
	$(KICAD) pcb drc --schematic-parity --severity-all --exit-code-violations -o $(SMD_OUT)/drc.rpt $(SMD_PROJECT).kicad_pcb

fabricacao-smd: pcb-smd
	mkdir -p $(SMD_CAM)
	$(KICAD) pcb export gerbers --output $(SMD_CAM)/ --subtract-soldermask --layers F.Cu,In1.Cu,In2.Cu,B.Cu,F.Mask,B.Mask,F.Paste,F.Silkscreen,B.Silkscreen,Edge.Cuts $(SMD_PROJECT).kicad_pcb
	$(KICAD) pcb export drill --output $(SMD_CAM)/ --format excellon --excellon-separate-th --generate-report --report-path $(SMD_OUT)/furacao.rpt $(SMD_PROJECT).kicad_pcb
	$(KICAD) pcb export pos --format csv --units mm --side front --smd-only --exclude-dnp -o $(SMD_OUT)/posicao-smd.csv $(SMD_PROJECT).kicad_pcb
	$(KICAD) pcb export pdf --mode-single --layers F.Fab,Edge.Cuts --sketch-pads-on-fab-layers -o $(SMD_OUT)/montagem.pdf $(SMD_PROJECT).kicad_pcb
	$(KICAD) sch export bom --fields Reference,Value,Footprint,Datasheet,QUANTITY --labels Ref,Valor,Encapsulamento,Datasheet,Qtd --exclude-dnp -o $(SMD_OUT)/bom.csv $(SMD_PROJECT).kicad_sch
	$(KICAD) sch export pdf -o $(SMD_OUT)/esquema.pdf $(SMD_PROJECT).kicad_sch
