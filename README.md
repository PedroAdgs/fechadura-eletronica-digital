# Fechadura por impressão digital

Projeto de Eletrônica Digital, revisão 2.0. A placa de 130 × 100 mm tem quatro
camadas e componentes de montagem através de furos (THT). Ela reúne uma ponte
serial para o leitor de digitais, o circuito combinacional de autorização e um
estágio de acionamento para a trava de 12 V.

![Vista superior da placa de circuito impresso da fechadura](montagem/fechadura-3d.png)

## Como funciona

O AS608 busca a impressão digital e responde pela UART. O Arduino Nano confere
o quadro e apresenta identificador, pontuação, paridade e validade à lógica de
5 V. Os circuitos dedicados verificam faixa do ID, paridade e limiar do DIP.
O carry da subtração de quatro bits aprova a pontuação quando ela é igual ou
superior ao limiar.

A autorização biométrica ou a botoeira gera um pedido. A placa libera a trava
se a porta estiver alinhada e o gabinete fechado. A janela RC com entrada
Schmitt limita o tempo de corrente na bobina. A indicação no display acompanha
o ID recebido durante a leitura.

| Para consultar | Arquivo |
| --- | --- |
| Contrato de sinais e funções lógicas | [Especificação](docs/especificacao.md) |
| Lista de materiais para uma unidade em PCB | [BOM em PDF](bom/fechadura-rev2.0-bom.pdf) · [planilha editável](bom/fechadura-rev2.0-bom.xlsx) · [CSV da PCB](docs/bom-pcb.csv) |
| Projeto editável no KiCad 10 | [Projeto KiCad](kicad/fechadura.kicad_pro) · [esquemático vetorial](montagem/fechadura-esquematico.pdf) |
| Fabricação e montagem | [Gerbers e Excellon](fabricacao/) · [guia da PCB](docs/pcb.md) · [desenho de montagem](montagem/fechadura-montagem.pdf) · [mapa pino a pino](docs/interconexoes.csv) |
| Implementação | [Logisim](logisim/fechadura.circ) · [VHDL](vhdl/) · [firmware do Nano](firmware/ponte/ponte.ino) |
| Verificação | [Testes e arquivos SPICE](testes/) · [resultados arquivados](verificacao/) |

## Clonar a revisão 2.0

~~~sh
git clone --branch v2.0 https://github.com/PedroAdgs/fechadura-eletronica-digital.git
cd fechadura-eletronica-digital
~~~

### Simular a bobina no ngspice

Com GNU Make e ngspice instalados, execute o alvo de simulação na raiz do clone.

~~~sh
make spice
~~~

| Modelo | Ensaio | Saída |
| --- | --- | --- |
| [janela.cir](testes/janela.cir) | Partida, pedido mantido, corte antecipado e canto conservador da janela RC | build/janela.log |
| [estagio-pcb.cir](testes/estagio-pcb.cir) | Gate de Q1, carga RL, roda livre e cancelamento pelos contatos | build/estagio-pcb.log e build/estagio-pcb.dat |

O primeiro modelo apresentou janela nominal de 0,978 s. No segundo,
com alimentação estabilizada e carga de 50 mH, o pulso foi de 1,122 s
e a corrente de regime, de 0,498 A. O gráfico reúne o pulso e o decaimento
para 10, 50 e 150 mH. [Gráfico da simulação](verificacao/simulacao-j7.pdf)

### Abrir a lógica no Logisim

Use o Logisim Evolution 5.0.0 com Java 25 e abra
[fechadura.circ](logisim/fechadura.circ) no circuito **Fechadura**. Para testar
o caso de aprovação no limiar, configure ID = 5, PAR = 0, CONF = 9,
THRESH = 9 e DOOR_CLOSED = 1. Mantenha BTN_EXIT e TAMPER em 0 e eleve
VALID_SCAN. O display deve mostrar 5, CARRY e UNLOCK devem subir e a saída
de usuário Y5 deve ir a 0. Com PAR = 1, PAR_ERR sobe e UNLOCK cai.

### Executar todas as verificações

O ambiente de referência usa GNU Make, g++ com C++17, Python 3, Java 25,
Logisim Evolution 5.0.0, GHDL 6.0.0, KiCad 10.0.8, Arduino CLI 1.4.1
com Arduino AVR Boards 1.8.7 e ngspice 47. Instale as bibliotecas padrão
do KiCad junto da aplicação. Aponte o Make para o JAR do Logisim e
instale o core AVR.

~~~sh
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.7
make -j4 verificar LOGISIM_JAR="/caminho/para/logisim-evolution-5.0.0-all.jar"
~~~

Os alvos individuais são **vhdl**, **logisim**, **firmware**, **kicad**,
**pcb** e **spice**. Use GHDL, NGSPICE, KICAD e ARDUINO como variáveis
do Make para indicar os executáveis quando estiverem fora do PATH.
O firmware é compilado para Arduino Nano ATmega328P, e os resultados ficam
em **build/**.

## O que foi verificado

| Parte | Resultado |
| --- | --- |
| Núcleo digital | 131.072 vetores em Logisim e 131.072 em VHDL, com teste de ciclo e síntese |
| Firmware | Teste C++ da ponte com 65.536 scores, 1.000 IDs, 100 cruzamentos e falhas simuladas de UART. Compilação AVR concluída |
| KiCad | ERC e DRC sem violações, sem conexões em aberto e com conferência entre esquema e PCB. Netlist com 326 ligações e 11 valores críticos conferidos |
| Potência | Dois ensaios transitórios da janela, dos contatos, do gate e da bobina em modelo RL |

A validação física depende da unidade AS608 adquirida, da alimentação LM2596,
das rampas reais e da resposta térmica e mecânica da FEC-91. Os critérios de
montagem e ensaio estão no [guia da PCB](docs/pcb.md) e no
[procedimento de bancada](docs/montagem.md).
