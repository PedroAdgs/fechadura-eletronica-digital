# Validação da revisão 3.0

Os resultados a seguir foram reproduzidos a partir do commit `608bc12`, da [pré-release v3.0.0-rc.1](https://github.com/PedroAdgs/fechadura-eletronica-digital/releases/tag/v3.0.0-rc.1). Use o [guia de desenvolvimento](desenvolvimento.md) para repetir as verificações e localizar as saídas do Make.

## Resultados de engenharia

| Verificação | Resultado observado |
| --- | --- |
| GHDL 6.0.0 | 33.554.432 combinações de ID, CONF, THRESH, paridade, validade e contatos. Teste de ciclo e síntese concluídos. |
| Logisim Evolution 5.0.0 | 266.752 vetores no propagador do circuito entregue. Cobertura dos IDs com ambas as paridades, mais cruzamentos de CONF, THRESH e controles em pontos de fronteira. |
| UART e GPIO simulados | 4.095 IDs, 65.536 valores de pontuação e 100 cruzamentos. Inclui latch do 74HC595, expiração, capacidade e ACKs inválidos. |
| Arduino Nano | Compilação AVR com 4.008 B de programa e 156 B de RAM estática. |
| KiCad 10.0.8 | ERC e DRC sem violações, conexões pendentes ou divergências PCB–esquema. O teste de pinagem conferiu 423 ligações e 21 valores. |
| CAM e BOM | 91 referências elétricas e 439 pares referência/pino coincidem com a placa e a netlist. Nove Gerbers, contorno de 130 × 130 mm e furação separada com 470 PTH e quatro NPTH de 3,20 mm. |
| ngspice 47 | Janela RC de 0,978 s no caso nominal e 5,418 s no canto conservador. Modelo completo com pulso de 1,122 s, corrente de 0,498 A, pico de 12,53 V no dreno e cancelamento do gate em 0,37 ms nos cenários de porta e tamper. |

## Aceitação de bancada

As etapas abaixo estão pendentes. Registre cada resultado junto à revisão da placa, ao chicote, à fonte, ao modelo do leitor e à unidade do atuador testados.

| Etapa | Evidência a registrar |
| --- | --- |
| Placa desenergizada | Continuidade, ausência de curto, orientação dos CIs, polaridades e C19 com positivo em +5 V. |
| Partida e reset com carga resistiva | Alimentação de 5 V sob carga, níveis iniciais da lógica e traços de UNLOCK, COIL_WINDOW e acionamento em J7 durante partida, reset e queda de tensão. |
| Leitor e lógica | Mapa do chicote, amplitudes da UART, sequência de VALID_SCAN, comparação de ID0–ID11 com a resposta do leitor e vetos de porta e tamper. |
| Acionamento | Corrente, transiente do dreno, corte e rearme de J7, temperatura e retorno mecânico da lingueta. |
| Capacidade biométrica máxima | Busca com 4.095 templates carregados, verificações nas fronteiras da faixa e latência por comando. O firmware exige ACK completo em até 2,5 s. |

[Roteiro de montagem e ensaios](montagem.md) · [Plano do piloto](proposta-piloto.md)
