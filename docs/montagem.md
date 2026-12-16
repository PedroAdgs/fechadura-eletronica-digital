# Montagem e ensaio de bancada · revisão 3.0

Este roteiro descreve os ensaios previstos para a rev. 3.0. Registre a identificação da placa, os modelos do leitor e do atuador, a fonte, os instrumentos e a configuração de cada ensaio. Comece pelo [guia da PCB](pcb.md#montagem).

## Protoboard e conexões

A expansão inclui U13–U16 e RN3. Reserve espaço adicional se usar protoboard.

A montagem acadêmica usava **duas protoboards de 830 pontos**. Em uma, coloque a interface de sinal e os CIs. Na outra, distribua indicação, alimentação de 5 V e o restante da lógica conforme couber. Apoie o módulo LM2596 fora da área de CIs. Faça o laço de corrente de 12 V da bobina, D9 e Q1 com borne, emenda firme ou solda de bancada curta, por fora da matriz. Continue usando GND comum. A maquete fecha mecanicamente sem energia. [Tabela pino a pino](interconexoes.csv) · [Dimensionamento](dimensionamento.md)

| Conector | Pino 1 | Pino 2 | Demais |
|---|---|---|---|
| J1 leitor | GND | RX do leitor | 3 TX do leitor, 4 +5 V |
| J2 botão | GND | BTN_WIRE | — |
| J3 reed | GND | DOOR_WIRE | — |
| J4 gabinete | GND | TAMP_WIRE | — |
| J5 sonda lógica | GND | DIFF0 | 3 DIFF1, 4 DIFF2, 5 DIFF3, 6 CARRY |
| J6 entrada | +12 V antes de F1 | GND | — |
| J7 fecho | +12 V depois de F1 | D_LOCK, retorno comutado | D9 com faixa em J7.1 |

J1 é um adaptador com ordem própria. Confirme GND, alimentação, TX e RX no chicote real. Os fios de toque de um leitor com seis linhas ficam isolados. O perfil esperado é EF01, 57600 8N1, endereço FFFFFFFF, ReadSysPara, GenImg, Img2Tz e Search. No Nano, D2 recebe do condicionamento HCT, D3 envia pelo divisor, D8–D11 são ID0–ID3, A0–A3 são CONF0–CONF3, D4 é PAR e D5 é VALID_SCAN. D6, D7, D12 e A4 comandam o registrador U13. [Contrato de sinais](especificacao.md)

## Sequência de bancada

1. Verifique continuidades, polaridades e orientação das cápsulas. Marque o pino 1 dos DIP, de RN1/RN2/RN3 e do Nano. Use array **8+1 com comum no pino 1**, nunca o tipo de resistores isolados. C5 e C6 vão com negativo em GND. **C19 tem positivo em +5 V e negativo em COIL_TIME.** Confira os barramentos de protoboard, que podem ter separação no meio.
2. Monte F1, fonte e U12. Ligue pelos nomes impressos no módulo. Ajuste OUT+ para 5,00 V antes de colocar o Nano ou qualquer CI. Confira ambos os terras e ausência de curto. Use fonte com limitação de corrente quando possível. Verifique 4,90–5,10 V sob carga e ausência de sobretensão na partida.
3. Instale U1, RN2 e os contatos. Feche J3 e J4. O botão solto dá B=0, o ímã alinhado dá P=1 e a tampa fechada dá Tamp=0. Abrir J4 aciona o tamper. Verifique que abrir o gabinete ou o reed derruba o comando da trava. Em SW1.1 a .4 aterre o lado comum. Cada ON produz **NT=0**. Posição 1 vale T0 e 4 vale T3. Para T=9, ligue 1 e 4.
4. Monte a lógica e as indicações. Com o Nano fora, os pull-downs fixam barramento zero. Em ensaio com injeção manual, retire o Nano e verifique ID_OE_N alto antes de aplicar 5 V aos bits de ID. Mantenha o terra em comum. Baixe VALID_SCAN antes de mudar os dados e suba por último. Ajuste SW1 com leitura e botão inativos. Confirme DIFF/CARRY em J5.
5. Monte a janela e o driver. Use um indicador de 12 V ou carga resistiva de teste no lugar da solenoide. Em repouso, G_LOCK deve ficar baixo. Espere COIL_WINDOW alto após ligar com B solto. Sob pedido, confirme que G_LOCK sobe acima de 4 V. Mantenha o botão com reed fechado por pelo menos 10 s e meça o corte bem antes dos 10 s. A previsão conservadora em 5 V estabilizados é de até cerca de 5,5 s. Confirme novo acionamento após soltar e aguardar COIL_WINDOW alto. Repita interrompendo logo com reed e tamper, sem esperar o fim da janela.
6. Com a carga de teste, observe `+5V`, `UNLOCK`, `COIL_WINDOW`, `G_LOCK` e `D_LOCK`, sobretudo ao ligar com B solto e pressionado, durante o reset do Nano e em queda e retorno de alimentação. O osciloscópio do laboratório permite detectar pulsos breves. Se houver pulso indevido em repouso, calibre a fonte, revise a montagem e diagnostique antes de instalar a solenoide. Trace o caminho do GND e da alimentação de 12 V.
7. Grave o Nano fora do soquete via USB. Remova o USB antes de recolocá-lo. Cadastre e confirme o leitor conforme abaixo. Meça níveis e bytes da UART e estabilidade de ID, CONF e PAR ao redor de VALID_SCAN. A janela do barramento é de cerca de 3 s, enquanto a janela de corrente da FEC-91 é independente e pode ser mais curta. O LED integrado do Nano, ligado a D13, aceso continuamente após a inicialização indica falha de transporte, configuração ou protocolo. Desligue e religue leitor e Nano após corrigir.
8. Com energia desligada, instale a FEC-91. Verifique orientação da lingueta. Fixe a carga e o contra-fecho em maquete de modo que a lingueta possa recuar e retornar sem atrito excessivo. Ligue D9 junto aos fios do fecho. Energize, comece com um único pulso e registre VGS, dreno, corrente, recolhimento e retorno. A unidade de referência admite 0,5 A e 10 s por pulso. Verifique a temperatura e o intervalo aceitável da unidade antes de ensaiar repetições. Não mantenha o enrolamento energizado para forçar um mecanismo desalinhado.

## Casos de demonstração

| Caso | Entradas | Saídas esperadas no núcleo |
|---|---|---|
| Repouso | P=1, Tamp=0, B=0, V=0 | UNLOCK=0, ALARM=0, display apagado |
| Igualdade | ID=5, PAR=0, CONF=9, T=9, P=1, Tamp=0, V=1 | DIFF=0, CARRY=1, Y5=0, display 5 e UNLOCK=1 |
| Empréstimo | Mesmo caso com CONF=8 | DIFF=15, CARRY=0 e UNLOCK=0 |
| Paridade | Igualdade com PAR=1 | PAR_ERR=1, UNLOCK=0 e display 5 |
| ID reservado | Condição de igualdade com ID=0, PAR=0 | AUTH=0, UNLOCK=0 e display 0 |
| ID alto | Condição de igualdade com ID=2048, PAR=1 ou ID=4095, PAR=0 | AUTH=1, UNLOCK=1, D11 ativo, display e LEDs individuais apagados |
| Botão | V=0, P=1, B=1, Tamp=0 | UNLOCK=1. Em J7 há pulso enquanto a janela estiver aberta |
| Tamper | Mantenha leitura aprovada ou B e abra J4 | UNLOCK=0 e ALARM=1 |
| Porta aberta | Abra J3 com pedido e aguarde cessar REQ | UNLOCK=0. ALARM sobe quando REQ cai |
| Leitor ausente | Desconecte antes da captura, B solto | VALID_SCAN permanece baixo e D13 sinaliza após falha |
| Dedo mantido | Mantenha o dedo além do pulso | Uma leitura até retirar e reapresentar |

## Cadastro

Use o exemplo **enroll** da Adafruit Fingerprint Sensor Library no Nano separado da etapa de potência e com a UART condicionada de J1/U1. O exemplo normalmente usa D2 e D3 no AVR. Capture duas amostras do mesmo dedo para cada cadastro e grave o template em uma página própria, dentro da capacidade do leitor. A página cadastrada recebe o ID igual à página mais um. A ordenação de IDs exibidos muda em relação à revisão 2.0. Os cadastros existentes permanecem nas páginas originais. O cadastro fica no leitor. Grave então o sketch `ponte` e ajuste o DIP com base nos scores observados. [Exemplo Adafruit](https://github.com/adafruit/Adafruit-Fingerprint-Sensor-Library/tree/master/examples/enroll)

Compatibilidade do lote AS608, comportamento na partida, efetividade do pulso na mecânica e dissipação ainda são verificações físicas. A matriz de casos descreve resultados esperados. [Validação de engenharia](validacao.md)

