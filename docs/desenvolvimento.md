# Desenvolvimento e reprodução

Clone o repositório e abra os arquivos do projeto a partir da sua raiz. Para reproduzir uma entrega, selecione a tag correspondente. Os comandos abaixo foram verificados com a revisão de 12 bits.

```sh
git clone https://github.com/PedroAdgs/fechadura-eletronica-digital.git
cd fechadura-eletronica-digital
# Para reproduzir a pré-release publicada:
# git switch --detach v3.0.0-rc.1
```

## Diretórios do repositório

| Caminho | Fonte |
| --- | --- |
| [`kicad/`](../kicad/) | Projeto, PCB, esquemático, regras, bibliotecas e modelos locais. Abra `fechadura.kicad_pro`. |
| [`logisim/`](../logisim/) | Circuito combinacional e indicação. Abra `fechadura.circ` no Logisim Evolution. |
| [`vhdl/`](../vhdl/) | Entidade do núcleo e bancos de teste. |
| [`firmware/ponte/`](../firmware/ponte/) | Sketch para Arduino Nano com ATmega328P. |
| [`testes/`](../testes/) | Vetores, modelos ngspice, simulador da UART/GPIO e verificações da netlist. |
| [`docs/`](README.md) | Especificação, instruções e histórico acadêmico. |
| `build/` | Saídas locais geradas pelo Make. |

## Ferramentas

| Dependência | Versão usada | Uso |
| --- | --- | --- |
| GHDL | 6.0.0 | Análise VHDL-2008, simulação e síntese do núcleo. |
| Logisim Evolution e JDK | 5.0.0 e 25 | Execução sem interface gráfica do circuito com o propagador do Logisim. |
| Arduino CLI e Arduino AVR Boards | 1.4.1 e 1.8.7 | Compilação para o Arduino Nano. |
| KiCad | 10.0.8 | ERC, netlist, DRC, Gerbers, furação e PDF. |
| ngspice | 47 | Modelos da janela RC e do estágio de potência. |
| GNU Make, g++ e Python 3 | g++ com C++17 | Automação, teste da ponte e verificações da netlist. |

Com o Arduino CLI instalado, configure o núcleo AVR.

```sh
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.7
```

Para instalações fora do `PATH`, passe `GHDL`, `KICAD`, `ARDUINO` ou `NGSPICE` como variáveis do Make. Aponte `LOGISIM_JAR` para o JAR completo do Logisim Evolution. A execução direta de `testes/SimulaLogisim.java` requer um JDK.

## Alvos do Make

```sh
make -j4 verificar LOGISIM_JAR=/caminho/logisim-evolution-5.0.0-all.jar
make fabricacao pdf
```

| Alvo | Verificação ou saída |
| --- | --- |
| `vhdl` | Testes exaustivo e de ciclo, mais saída de síntese em `build/vhdl/`. |
| `logisim` | Vetores em `build/logisim-vetores.txt` e comparação no propagador. |
| `firmware` | Teste C++ da ponte e binário AVR em `build/nano/`. |
| `kicad` | ERC, netlist e conferência de ligações e valores contra `docs/interconexoes.csv`. |
| `pcb` | DRC e paridade PCB–esquema em `build/drc.rpt`. |
| `spice` | Resultados da janela e do estágio completo em `build/janela.log` e `build/estagio-pcb.log`. |
| `fabricacao` | DRC, Gerbers e furação Excellon em `build/fabricacao-rev3.0/`. |
| `pcb-smd` | ERC, conferência de pinagem e DRC da variante SMD. |
| `fabricacao-smd` | CAM, BOM, posições SMD e PDF em `build/smd/`. |
| `pdf` | Esquemático em `build/fechadura.pdf`. |

Consulte a [validação](validacao.md) para comparar as saídas com os resultados da pré-release. A compilação para o Nano gera o binário localmente. A gravação e o funcionamento da placa são etapas de [bancada](montagem.md).

## Demonstração no Logisim

Abra `logisim/fechadura.circ` e selecione **Fechadura**. Ajuste `CONF=9`, `THRESH=9`, `DOOR_CLOSED=1`, `BTN_EXIT=0` e `TAMPER=0`. Configure ID e PAR com `VALID_SCAN=0`, depois suba `VALID_SCAN`.

| ID | PAR | AUTH e UNLOCK | Indicação |
| ---: | ---: | ---: | --- |
| 5 | 0 | 1 | Display 5 e saída do usuário 5 ativa em nível baixo. |
| 2048 | 1 | 1 | Display apagado. |
| 4095 | 0 | 1 | Display apagado. |
| 4095 | 1 | 0 | Erro de paridade. |
| 0 | 0 | 0 | Display 0. |

Com ID 4095 e paridade correta, altere `DOOR_CLOSED` para 0 ou `TAMPER` para 1. Observe a queda de `UNLOCK` com `AUTH` ainda alto. Para os estados em bancada, consulte a [matriz de ensaios](montagem.md#casos-de-demonstração).
