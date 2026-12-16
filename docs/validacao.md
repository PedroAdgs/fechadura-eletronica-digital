# Validação da revisão 3.0

A verificação de engenharia cobre a lógica, a ponte UART, o projeto da placa e os modelos do estágio de potência. Use `make verificar`, `make fabricacao` e `make pdf` a partir do repositório. Os relatórios gerados ficam em `build/`.

| Verificação | Resultado |
|---|---|
| GHDL 6.0.0 | 33.554.432 vetores de ID, CONF, THRESH, paridade, validade e contatos. Teste de ciclo e síntese concluídos. |
| Logisim Evolution 5.0.0 | 266.752 vetores no propagador do circuito entregue. Cobertura de todos os IDs com ambas as paridades, limiar e contatos. Cruzamentos adicionais de CONF e THRESH em IDs de fronteira. |
| UART e GPIO simulados | 4.095 IDs, 65.536 scores e 100 cruzamentos. Inclui latch do 74HC595, expiração do quadro, capacidade e ACKs inválidos. |
| Arduino Nano | Compilação AVR com 4.008 B de programa e 156 B de RAM estática. |
| KiCad 10.0.8 | ERC e DRC sem violações. Sem conexões pendentes ou divergências PCB/esquemático. 423 ligações e 21 valores verificados no teste de pinagem. |
| CAM e BOM | 91 referências da BOM e 439 pares referência/pino da netlist coincidem com a placa. Gerbers de nove camadas de saída, contorno de 130 × 130 mm e furação Excellon de 470 PTH e 4 NPTH de 3,20 mm. |
| ngspice 47 | Pulso de 0,978 s no modelo de janela, com 5,418 s no canto conservador. No estágio completo, pulso de 1,122 s, corrente de 0,498 A, pico de 12,53 V no dreno e cancelamento em 0,37 ms nos modelos de porta e tamper. |

As medições de fabricação e bancada estão pendentes. A aceitação do lote inclui continuidade, polaridade de C19, 5 V sob carga, reset com carga de teste, comparação de ID0–ID11 com o quadro UART, sequência de validade, corte de J7 e resposta mecânica do fecho. Para validar 4.095 cadastros, selecione um leitor compatível e meça o desempenho de busca em base cheia. O firmware exige ACK completo em até 2,5 s por comando. [Roteiro de montagem](montagem.md)
