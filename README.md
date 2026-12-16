# Fechadura por impressão digital

Projeto de pesquisa aplicada em eletrônica digital. A **revisão 3.0** amplia o ID a **12 bits**, com **4.095 identificadores de usuário** e o zero reservado. A ponte Arduino Nano valida o protocolo do leitor. A placa de 5 V decide a autorização e controla o fecho, o alarme e a janela de corrente da bobina.

A capacidade biométrica útil é limitada pelo leitor. Um AS608 de 162 posições atende ao piloto com 162 digitais. O uso de todos os IDs exige um leitor qualificado para busca de pelo menos 4.095 referências, com uma digital por pessoa. A eletrônica e os modelos foram verificados em software. O protótipo físico e o leitor para capacidade máxima estão pendentes. [Referência do AS608/FPM10A](https://doc.grablo.co/en/docs/user-manuals/i-o-device/as608-fpm10a-fingerprint-sensor/)

## Projeto

| Entrega | Arquivos |
|---|---|
| Contrato e proposta | [Especificação](docs/especificacao.md) · [Plano de piloto](docs/proposta-piloto.md) · [Validação](docs/validacao.md) |
| Hardware | [Projeto KiCad](kicad/fechadura.kicad_pro) · [PCB](kicad/fechadura.kicad_pcb) · [Guia da placa](docs/pcb.md) |
| Montagem | [BOM](docs/bom-pcb.csv) · [Pinos](docs/interconexoes.csv) · [Dimensionamento](docs/dimensionamento.md) |
| Lógica | [Logisim](logisim/fechadura.circ) · [VHDL](vhdl/fechadura.vhd) |
| Ponte UART | [Firmware Nano](firmware/ponte/ponte.ino) |

O marco acadêmico continua disponível na [tag v2.0 do GitHub](https://github.com/PedroAdgs/fechadura-eletronica-digital/tree/v2.0). A planilha, os PDFs e os dados de fabricação daquela revisão correspondem à placa de 4 bits.

## Reproduzir

Ambiente verificado com GHDL 6.0.0, Logisim Evolution 5.0.0, JDK 25, KiCad 10.0.8, Arduino CLI 1.4.1, Arduino AVR Boards 1.8.7 e ngspice 47. Os testes também usam `make`, `g++` e Python 3. O teste Logisim abre o circuito e roda o propagador sem interface gráfica. A execução do arquivo Java fonte requer um JDK.

```sh
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.7
make -j4 verificar LOGISIM_JAR=/caminho/logisim-evolution-5.0.0-all.jar
make fabricacao pdf
```

Use `GHDL`, `LOGISIM_JAR`, `KICAD`, `ARDUINO` e `NGSPICE` no Make para selecionar instalações. Os relatórios, vetores, executáveis de teste e binário AVR ficam em `build/`. Os Gerbers e arquivos de furação da revisão 3.0 ficam em `build/fabricacao-rev3.0/`.

## Demonstração no Logisim

Abra `logisim/fechadura.circ` na interface gráfica e selecione **Fechadura**. Ajuste CONF e THRESH para 9, DOOR_CLOSED para 1 e BTN_EXIT e TAMPER para 0. Configure o ID e PAR antes de subir VALID_SCAN.

| ID | PAR | AUTH e UNLOCK | Indicação |
|---:|---:|---|---|
| 5 | 0 | 1 | Display 5 e saída de usuário 5 ativa |
| 2048 | 1 | 1 | Autorização ativa e display apagado |
| 4095 | 0 | 1 | Autorização ativa e display apagado |
| 4095 | 1 | 0 | Erro de paridade |
| 0 | 0 | 0 | Display 0 e autorização baixa |

Com ID 4095 e paridade correta, abra o reed ou acione o tamper para observar o veto em UNLOCK.

## Verificação da revisão 3.0

| Parte | Evidência |
|---|---|
| VHDL | 33.554.432 combinações exaustivas, teste de ciclo e síntese. |
| Logisim | 266.752 vetores. Todos os IDs, ambas as paridades, controles, limiares e indicações. |
| Firmware | 4.095 IDs, 65.536 scores, 100 cruzamentos, modelo do 74HC595 e falhas UART. Compilação AVR com 4.008 B de flash e 156 B de RAM estática. |
| KiCad | 423 ligações e 21 valores conferidos pela netlist. ERC e DRC com zero violações, zero itens desconectados e zero divergências entre placa e esquema. |
| ngspice | Modelos da janela de acionamento e do estágio de potência refeitos em lote. Pulso de 1,122 s e corrente de 0,498 A no caso nominal do modelo completo. |
| Bancada | Piloto, compatibilidade do leitor, níveis da UART, alimentação, reset e resposta eletromecânica a medir. |
