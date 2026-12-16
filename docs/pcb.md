# Fechadura por impressão digital · PCB rev. 3.0

Placa de **130 × 130 mm**, quatro camadas, componentes THT na face superior. O Nano A000005 valida a comunicação com o AS608 e apresenta ID, pontuação, paridade e validade. U13 publica ID4–ID11, U14/U15 completam a paridade e U16 detecta se o byte alto é zero. A autorização, o alarme e a janela da bobina são implementados na placa. [Contrato de sinais](especificacao.md)

## Fabricação

| Característica | Especificação |
|---|---|
| Material | FR-4, espessura nominal de 1,60 mm, quatro camadas, cobre nominal de 35 µm por camada |
| Ordem do cobre | F.Cu (componentes e sinais), In1.Cu (GND), In2.Cu (+5 V), B.Cu (sinais e retorno de potência) |
| Acabamento | HASL sem chumbo, máscara verde e serigrafia branca em ambas as faces |
| Regras de desenho | Trilha e separação mínimas de 0,25 mm, cobre a pelo menos 0,40 mm da borda e vias passantes Ø0,60/0,30 mm |
| Fixação | Quatro furos não metalizados Ø3,20 mm para M3, com raio de 3,50 mm reservado sem cobre. Com origem no canto superior esquerdo, os centros em mm são (5;5), (124,5;19), (125;125) e (5;125). |
| Dados CAM | Quatro Gerbers de cobre, máscara e serigrafia das duas faces, contorno, arquivo de camadas e furação Excellon PTH/NPTH separada, com 470 furos metalizados e quatro furos mecânicos. |

Pode-se usar a construção padrão de quatro camadas do fabricante para 1,60 mm, com a ordem e o cobre especificados. A placa dispensa controle de impedância e estêncil. O caminho principal entre J6, F1, J7 e dreno de Q1 usa trilhas de 1,20 mm. O source de Q1 retorna a J6 por 1,50 mm na face inferior. D9 fica junto de J7. Os quatorze CIs DIP têm ligação direta entre VCC e o capacitor de 100 nF correspondente.

## Montagem

1. Use a lista da PCB e o desenho de montagem do pacote de entrega. Solde primeiro resistores, diodos, soquetes, capacitores e demais peças, por ordem de altura. Monte o Nano nos dois soquetes de 15 vias com o USB voltado para a borda superior. Deixe espaço no gabinete para o plugue. Use as quatro fixações M3 com espaçadores isolantes. [BOM da PCB](bom-pcb.csv)
2. Confira os chanfros dos DIPs, o pino comum de RN1/RN2/RN3 e as polaridades. **C19.1 é positivo em +5 V**. C5 e C6 têm o negativo em GND. Para D9 a faixa vai ao +12 V protegido, e para D10 a faixa vai ao +5 V. A aba metálica de Q1 é o dreno. Q2 usa a pinagem C-B-E do BC337-40 da Diotec, com terminais formados para o passo de 2,54 mm. BZ1.1 é positivo. [Interconexões pino a pino](interconexoes.csv)
3. Monte os dois clipes de F1 com os batentes nas extremidades do cartucho de 5 × 20 mm. Use fusível retardado de 1,25 A. Ajuste o módulo LM2596 a **5,00 V** numa bancada, com o chicote desligado da PCB e a bobina desconectada. Monte o conversor em suporte junto da placa e prenda o chicote. Na primeira energização da PCB, mantenha A1 e o leitor removidos e J7 vazio. Confirme GND comum, ausência de curto, polaridade de J6 e 4,90–5,10 V com carga.
4. Insira os CIs alinhando o pino 1. Com o Nano fora confirme ID_OE_N alto e todos os bits de ID, CONF, PAR e VALID_SCAN baixos. Verifique R40–R42 em zero. Mantenha os contatos de porta e tamper fechados para a condição normal. Coloque o DIP em repouso. ON aterra NT e representa 1, com pesos 1, 2, 4 e 8 nas posições 1 a 4.
5. Grave o Nano fora da PCB. Remova o cabo USB para conectar o Nano à placa alimentada externamente. Identifique o chicote do AS608 por função, confirme a alimentação e os níveis da UART antes de ligá-lo. O pino RX do leitor recebe o divisor de nível. O TX do leitor passa pelo Schmitt HCT14.
6. Faça o primeiro ensaio de J7 com carga resistiva de teste em 12 V. Observe 5 V em U12.3, UNLOCK em R24.1, COIL_WINDOW em U1.8, gate em Q1.1 e dreno em Q1.2. Em repouso, em reset e durante ligar/desligar, verifique a ausência de pulso indevido. Com a porta fechada, mantenha o botão e confirme o corte automático. Repita abrindo o reed ou o tamper antes do fim do pulso. Confira o rearme após UNLOCK cair.
7. Instale a FEC-91 com a alimentação desligada. Meça corrente, transiente do dreno, aquecimento, recuo e retorno da lingueta em pulso único. Confirme o intervalo entre pulsos com a unidade usada. Os casos de demonstração, cadastro biométrico e medições complementares estão no procedimento de bancada. [Montagem e ensaios](montagem.md)

| Conector | Pinos conforme numeração da PCB |
|---|---|
| J1 · AS608 | 1 GND · 2 RX do leitor · 3 TX do leitor · 4 +5 V |
| J2 · botão NA | 1 GND · 2 contato |
| J3 · reed | 1 GND · 2 contato |
| J4 · tamper | 1 GND · 2 contato |
| J5 · diagnóstico | 1 GND · 2 DIFF0 · 3 DIFF1 · 4 DIFF2 · 5 DIFF3 · 6 CARRY |
| J6 · fonte | 1 +12 V de entrada · 2 GND |
| J7 · fecho | 1 +12 V protegido por F1 · 2 D_LOCK, retorno chaveado |
| U12 · módulo externo | 1 IN+ (12 V após F1) · 2 IN− · 3 OUT+ (5 V) · 4 OUT− |

## Validação

| Ensaio | Resultado |
|---|---|
| Logisim Evolution 5.0.0 | 266.752 vetores comparados ao contrato |
| GHDL 6.0.0 | 33.554.432 combinações, teste de ciclo e síntese |
| Firmware | Teste C++ com 65.536 scores, 4.095 IDs, 100 cruzamentos, temporização e casos de falha. Compilação AVR para Arduino Nano |
| KiCad 10.0.8 | ERC e DRC sem violações, nenhuma conexão pendente e nenhuma divergência entre PCB e esquemático. Conferência de 423 ligações críticas e 21 valores contra o mapa canônico. A BOM cobre 91 referências e a placa coincide com os 439 pares referência/pino da netlist. |
| ngspice 47 · partida e janela RC | Gate bloqueado no cenário de rampa de 20 ms com pedido presente. Pulso de 0,978 s no caso nominal do ensaio e 5,418 s no canto conservador. |
| ngspice 47 · estágio completo de J7 | Com alimentação estabilizada, pulso de 1,122 s, gate de 4,38 V, corrente de 0,498 A e dreno limitado a 12,53 V no modelo. Porta e tamper cancelaram o gate em 0,37 ms no modelo de contatos. |
| Bancada | A fabricar e medir. A validação física inclui o chicote e a UART do lote AS608, a partida e carga do LM2596, a temperatura e o acionamento mecânico da FEC-91. |

Os dois ensaios SPICE têm condições iniciais diferentes para C19. O ensaio de partida inclui uma rampa de 5 V e rearme finito. O ensaio do estágio parte com alimentação assentada e C19 em equilíbrio. O modelo de carga usa 24 Ω inferidos de 12 V/0,5 A e varre indutâncias de 10, 50 e 150 mH. A corrente simulada cai abaixo de 10 mA em aproximadamente 1,3, 6,2 e 18,7 ms após o corte, respectivamente. A dinâmica mecânica e a indutância real dependem do fecho montado. [Ficha da FEC-91](https://www.usinainfo.com.br/mini-fechadura-eletrica-solenoide/fechadura-eletrica-solenoide-12v-nf-compacta-fec-91-lingueta-superior-8073.html)

Execute `make pcb spice` para repetir DRC e simulações. O desenho 3D usa envelopes de referência para o buzzer, o fusível e o Nano. Os arquivos CAM são gerados em `build/fabricacao-rev3.0/`.

## Componentes de referência

- BZ1 usa o Same Sky CPI-2316-5-85T, com corpo Ø23,5 mm, dois terminais a 15 mm e corrente máxima de 15 mA a 5 V. [Datasheet Same Sky](https://www.sameskydevices.com/product/resource/cpi-2316-5-85t.pdf)
- C19 usa o Panasonic EEUFR1A101 de 100 µF / 10 V, fuga máxima de 10 µA, corpo Ø5 mm e passo de 2 mm. [Dados Panasonic](https://industrial.panasonic.com/ww/products/pt/aluminum-cap-lead/models/EEUFR1A101)
- O porta-fusível na placa usa dois clipes Littelfuse 01110501Z, com 18,80 mm entre os centros dos clipes, 5,00 mm entre os terminais de cada clipe e furação de 1,17 mm. [Datasheet Littelfuse](https://www.littelfuse.com/assetdocs/littelfuse_fuse_clip_111_datasheet?assetguid=b1ca8750-5406-48d2-b921-b86728e90adf)
- Consulte os mapas mecânicos e de pinos do Nano, do display e do DIP. [Arduino A000005](https://docs.arduino.cc/resources/datasheets/A000005-datasheet.pdf) · [Kingbright SC56-11SRWA](https://kingbrightusa.com/images/catalog/SPEC/SC56-11SRWA.pdf) · [CTS 194](https://www.ctscorp.com/Files/DataSheets/Switches/DIP-Switches/CTS-Switches-DIP-194-Series-Datasheet.pdf)

- U13 é SN74HC595N PDIP-16. U14/U15 são SN74HC86N PDIP-14. U16 é SN74HC688N PDIP-20. Confira encapsulamento e pinagem antes de aceitar equivalentes. [SN74HC595](https://www.ti.com/lit/ds/symlink/sn74hc595.pdf) · [SN74HC86](https://www.ti.com/lit/ds/symlink/sn74hc86.pdf) · [SN74HC688](https://www.ti.com/lit/ds/symlink/sn74hc688.pdf)
