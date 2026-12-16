# PCB compacta da fechadura de 12 bits

O projeto KiCad **3.0 SMD** reduz a placa de 130 × 130 mm para **80 × 80 mm**, uma redução de **62,1% de área**. Os 14 CIs lógicos, os resistores, os capacitores cerâmicos, os LEDs e os dois diodos Schottky usam encapsulamentos SMD. O ATmega328P-AU em TQFP-32 substitui o módulo Nano. A placa mantém quatro camadas e o contrato de sinais da revisão de 12 bits. [Projeto KiCad](../kicad/fechadura-smd.kicad_pro) · [Contrato de sinais](especificacao.md)

A ponte continua executando o sketch `firmware/ponte`. O ATmega valida os quadros UART e publica ID, CONF, PAR e VALID_SCAN. Os CIs lógicos implementam autorização, intertravamentos, alarme e a janela de energização do fecho.

![Vista 3D da placa SMD no KiCad](assets/pcb-smd.png)

## Construção

| Item | Especificação |
| --- | --- |
| Placa | FR-4, 1,60 mm nominal, quatro camadas, cobre de 35 µm nominal |
| Camadas | F.Cu e B.Cu para sinais, In1.Cu para GND, In2.Cu para +5 V |
| Regras | Trilha mínima de 0,22 mm, separação mínima de 0,20 mm, vias passantes de Ø0,60/0,30 mm e cobre a 0,40 mm da borda |
| Potência | Entrada e retorno chaveado de 1,20 mm, distribuição de +12 V a partir de 0,75 mm e retorno de Q1 a J6 em GND com 1,50 mm |
| Fixação | Quatro furos não metalizados de Ø3,20 mm para M3, com reserva de cobre de 3,50 mm de raio. Use espaçadores isolantes. |
| Montagem | SMD na face superior. Display, buzzer, fusível, MOSFET, conectores, DIP, redes SIP e eletrolíticos são montados em furos passantes. |

O conversor LM2596 continua externo, ligado por U12. Portanto, **80 × 80 mm é a medida da PCB**, e o gabinete deve acomodar também o conversor, o sentido de encaixe, os cabos e a altura do display, da chave e do fusível. A faixa de D9 aponta para +12 V protegido, e a de D10 para +5 V. O positivo de C19 fica em +5 V. [Guia da placa de 12 bits](pcb.md) · [Datasheet do SS14](https://www.vishay.com/docs/88746/ss12.pdf)

| Conector | Funções em ordem de pino |
| --- | --- |
| J1 · AS608 | GND, RX do leitor, TX do leitor, +5 V |
| J2–J4 · JST XH | GND, contato. J2 é botão, J3 é reed e J4 é tamper. Use passo de 2,50 mm. |
| J5 · diagnóstico | GND, DIFF0, DIFF1, DIFF2, DIFF3, CARRY |
| J6 · fonte | +12 V de entrada, GND |
| J7 · fecho | +12 V protegido, D_LOCK |
| J8 · ISP AVR | MISO, +5 V, SCK, MOSI, RESET, GND |
| U12 · conversor externo | IN+, IN−, OUT+, OUT− |

D1–D7 indicam os usuários 1–7, D8 indica erro de paridade, D11 indica autorização biométrica e D12 indica falha da ponte.

O DIP continua configurando THRESH com pesos 1, 2, 4 e 8. Cada posição em ON aterra a entrada NT correspondente.

Os resistores são 0805. Use tolerância de 1% em R1 e R17, que formam o divisor da UART, e em R24, que define a janela RC. Os capacitores de 100 nF são X7R de pelo menos 16 V. Use LEDs 0805 visíveis com a corrente da revisão de referência, na faixa de 1–2 mA. D11 é verde, e D1–D8 são vermelhos. Confira o cátodo em pad 1 nos LEDs e diodos. Monte F1 em dois clipes Littelfuse 01110501Z e use o cartucho retardado de 1,25 A prescrito para a placa. [Dimensionamento de referência](dimensionamento.md)

## ATmega328P-AU e gravação

| Função | Pinos físicos de U17 |
| --- | --- |
| UART do leitor e quadro | 32 RX, 1 TX, 2 PAR, 9 VALID_SCAN |
| Registro de deslocamento | 10 ID_SER, 11 ID_CLOCK, 16 ID_LATCH, 27 ID_OE_N |
| ID e CONF | 12–15 ID0–ID3, 23–26 CONF0–CONF3 |
| ISP | 15 MOSI, 16 MISO, 17 SCK, 29 RESET |
| Alimentação | 4 e 6 VCC, 18 AVCC, 3/5/21 GND, 20 AREF desacoplado |
| Oscilador | 7 XTAL1 e 8 XTAL2 |

C24–C26 desacoplam os três pinos de alimentação e C27 desacopla AREF. X1 é o Epson Q22FA23800133 de 16 MHz com carga nominal de 12 pF. C28 e C29 são de 18 pF C0G, dimensionados para cerca de 3 pF de capacitância parasita equivalente. R45 mantém RESET em nível alto. R47–R49 dão nível definido aos GPIOs livres, e R50 mantém SCK baixo durante reset. D12 sinaliza falha da ponte e acompanha o SCK durante a gravação. [Pinagem e capítulos de oscilador e programação AVR](https://docs.arduino.cc/resources/datasheets/Atmel-42735-8-bit-AVR-Microcontroller-ATmega328-328P_Datasheet.pdf) · [Projeto de hardware AVR](https://www.microchip.com/en-us/application-notes/an2519) · [Datasheet de X1](https://download.epsondevice.com/td/pdf/td_xtal_mhz/FA-238_Q22FA23800133_en.pdf)

A compilação usa o perfil Nano de 16 MHz para conservar a atribuição dos GPIOs. A gravação é por **J8 com ISP AVR de 5 V**, usando `build/nano/ponte.ino.hex`. A aplicação inicia em `0x0000`. Para a primeira placa, use o fecho desconectado, uma única fonte de 5 V para o alvo e terra comum entre o programador e a PCB.

| Fuse | Valor | Efeito |
| --- | --- | --- |
| Low | `0xFF` | Cristal de 8–16 MHz em modo de baixa potência, sem divisão por 8, partida com espera de 16.384 ciclos e 65 ms. |
| High | `0xDF` | Aplicação em `0x0000`, reset externo e gravação ISP habilitados. |
| Extended | `0xFC` | Brown-out nominal de 4,3 V. Os três bits implementados valem `100`. |

Com a placa alimentada e o programador conectado, comece lendo a assinatura do ATmega328P (`1E 95 0F`) e os fuses. Confirme alimentação, variante e montagem do cristal antes de aplicar os valores da tabela. Exemplo para um USBasp compatível com ajuste do clock ISP, usando AVRDUDE:

```sh
make firmware
avrdude -p m328p -c usbasp -B 10 -U lfuse:r:-:h -U hfuse:r:-:h -U efuse:r:-:h
avrdude -p m328p -c usbasp -B 10 -U lfuse:w:0xff:m -U hfuse:w:0xdf:m -U efuse:w:0xfc:m
avrdude -p m328p -c usbasp -B 10 -U flash:w:build/nano/ponte.ino.hex:i
```

Durante reset, R39 segura VALID_SCAN em zero, R43 mantém o 74HC595 em alta impedância e as redes RN1/RN3 definem o estado dos IDs. A gravação compartilha ID3 e ID_LATCH com o ISP. O núcleo permanece com a validação biométrica inativa enquanto RESET está baixo. O botão interno continua sujeito aos contatos de porta e tamper. [Condições de inicialização](especificacao.md#interface-do-leitor-e-publicação)

O ATmega328P-AU preserva a compatibilidade com a revisão de referência e serve ao piloto. A Microchip classifica a família como *Not Recommended for new designs*. Disponibilidade do AVR e dos encapsulamentos de U11 e U16 deve ser conferida para cada lote. [Microchip ATmega328P](https://www.microchip.com/en-us/product/ATMEGA328P) · [TI CD4511BPWR](https://www.ti.com/product/CD4511B/part-details/CD4511BPWR) · [TI SN74HC688DWR](https://www.ti.com/product/SN74HC688/part-details/SN74HC688DWR)

## Reproduzir e ensaiar

```sh
make pcb-smd
make fabricacao-smd
```

O primeiro comando roda ERC, confere 409 pinos herdados e 68 pinos novos e verifica DRC com paridade entre esquema e placa. O KiCad 10.0.8 registrou zero violações de ERC ou DRC, zero conexões em aberto e zero divergências de paridade. O segundo exporta Gerbers, máscara, pasta e furação para `build/smd/fabricacao/`, além da lista de peças, posições SMD, netlist legível e PDFs do esquemático e da montagem em `build/smd/`.
Os ensaios de regressão executaram 33.554.432 vetores em GHDL e 266.752 no Logisim. O teste da ponte verificou 65.536 códigos de pontuação, 4.095 IDs e as falhas de UART. O modelo ngspice do circuito de referência simulou 1,12 s de pulso nominal no estágio da bobina. A simulação usa o modelo do circuito original e não inclui os parasitas da nova PCB.

A verificação em software cobre as conexões e o desenho. A montagem piloto deve confirmar a partida do cristal, o reset por queda de tensão, a gravação ISP, a variante e os níveis do AS608 e os pulsos da saída. Comece com J7 sem atuador, confirme os estados no reset e teste o corte com carga resistiva. Meça o transiente em Q1, a corrente, o aquecimento e o retorno da lingueta com o fecho escolhido. [Roteiro de bancada da revisão de 12 bits](montagem.md)
